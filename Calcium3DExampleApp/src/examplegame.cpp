#include <examplegame.h>

#include <gallium/platform/platform.h>
#include <gallium/platform/input.h>
#include <gallium/gpu/device.h>
#include <gallium/gpu/commandbuffer.h>

#include <c3d/gameobject.h>
#include <c3d/components/audio/audiosourcecomponent.h>
#include <c3d/components/audio/audiolistenercomponent.h>
#include <c3d/components/rendering/camera.h>
#include <c3d/components/rendering/light.h>
#include <c3d/components/rendering/mesh.h>
#include <c3d/components/rendering/environment.h>
#include <c3d/components/other/lookat.h>
#include <c3d/graphics/defaultrenderer.h> 
#include <c3d/graphics/splitscreenrenderer.h>

#include <print>
#include <cubecomponent.h>
#include <grid.h>
#include <sphere.h>
#include <bulletcomponent.h>

ExampleGame::ExampleGame()
{

}
void ExampleGame::Initialize(ga::platform::Platform& platform, ga::gpu::Device& gpu)
{
	Game::Initialize(platform, gpu);

	if (!pathfinder.LoadGrid("assets/Path.txt")) {
		std::print("Path.txt introuvable");
	}

	for (int i = 0; i < pathfinder.grid.size(); i++) {
		if (pathfinder.IsWall(*pathfinder.grid[i]) && !pathfinder.grid[i]->isEnemy) {
			auto wall = m_gameScene.CreateObject("Wall " + std::to_string(i));
			{
				auto wallComponent = wall->AddComponent<c3d::components::rendering::Mesh>();
				auto cube = wall->AddComponent<CubeComponent>();
				cube->CreateProceduralMesh(gpu, pathfinder.grid[i]->m_size.x, pathfinder.grid[i]->m_size.y, pathfinder.grid[i]->m_size.z);
				wallComponent->Asset = cube->GetMyMesh();
				wall->Transform->Position = pathfinder.grid[i]->m_pos;
			}
		}
	}

	ga::render::Material slowMat;
	slowMat.baseColor.value = glm::vec3(0, 0, 1);
	uint32_t slowMatIndex = ga::assets::AssetManager::Global().MaterialLibrary().Add("SlowMat", slowMat);

	for (auto* n : pathfinder.grid) {
		if (n->isWall || n->cost <= 1) continue;
		auto slow = m_gameScene.CreateObject("Slow " + std::to_string(n->y * pathfinder.gridWidth + n->x));
		auto mesh = slow->AddComponent<c3d::components::rendering::Mesh>();
		auto cube = slow->AddComponent<CubeComponent>();
		cube->CreateProceduralMesh(gpu, 1.0f, 0.1f, 1.0f);
		for (auto& p : cube->GetMyMesh().primitives) p.materialIndex = slowMatIndex;
		mesh->Asset = cube->GetMyMesh();
		slow->Transform->Position = { n->m_pos.x, -0.6f, n->m_pos.z };
	}
	 
	m_renderer = std::make_unique<c3d::graphics::DefaultRenderer>(gpu);


	auto player1 = m_gameScene.CreateObject("Player1");
	{
		auto playerMesh = player1->AddComponent<c3d::components::rendering::Mesh>();
		auto sphere = player1->AddComponent<SphereComponent>();
		sphere->CreateProceduralMesh(gpu, 0.4f);
		playerMesh->Asset = sphere->GetMyMesh();
		player1->Transform->Position = { 5.0f + sphere->GetRadius(), 0.0f, 4.0f + sphere->GetRadius() };
		pathfinder.At(5.0f, 4.0f)->player = player1;
	}

	auto player2 = m_gameScene.CreateObject("Player2");
	{
		auto playerMesh = player2->AddComponent<c3d::components::rendering::Mesh>();
		auto sphere = player2->AddComponent<SphereComponent>();
		sphere->CreateProceduralMesh(gpu, 0.4f);
		playerMesh->Asset = sphere->GetMyMesh();
		player2->Transform->Position = { 5.0f + sphere->GetRadius(), 0.0f, 15.0f + sphere->GetRadius() };
		pathfinder.At(5.0f, 15.0f)->player = player2;
	}

	ga::render::Material enemyMat;
	enemyMat.baseColor.value = glm::vec3(1, 0, 0);
	uint32_t enemyMatIndex = ga::assets::AssetManager::Global().MaterialLibrary().Add("EnemyMat", enemyMat);

	m_enemies.reserve(pathfinder.enemySpawns.size());
	int enemyId = 0;
	for (auto& s : pathfinder.enemySpawns) {
		m_enemies.emplace_back(s.x, s.y);
		m_enemies.back().Init(m_gameScene, gpu, enemyMatIndex, enemyId++);
		pathfinder.At(s.x, s.y)->enemyObject = m_enemies.back().Object();
	}

	auto ground = m_gameScene.CreateObject("Box");
	{
		auto groundComponent = ground->AddComponent<c3d::components::rendering::Mesh>();
		auto cube = ground->AddComponent<CubeComponent>();
		auto colliderBox = ground->AddComponent<c3d::components::physics::BoxCollider>();	
		cube->CreateProceduralMesh(gpu, pathfinder.gridWidth, 0.50f, pathfinder.gridHeight);
		colliderBox->IsDynamic = false;
		colliderBox->Size = { pathfinder.gridWidth, 0.50f, pathfinder.gridHeight };	

		groundComponent->Asset = cube->GetMyMesh();
		ground->Transform->Position = { pathfinder.gridWidth/2.0f, -1.0f, pathfinder.gridHeight/2.0f };
	}

	auto camera0 = m_gameScene.CreateObject("Camera 0");
	{
		auto cameraComponent = camera0->AddComponent<c3d::components::rendering::Camera>();
		cameraComponent->RendererIndex = 0u;

		camera0->Transform->Position = { 5.0f, 10.0f, 20.0f };
		camera0->Transform->Orientation = glm::quat({ -glm::pi<float>() / 5.0f, 0.0f, 0.0f });
	}


	/*auto camera1 = m_gameScene.CreateObject("Camera 1");
	{
		auto cameraComponent = camera1->AddComponent<c3d::components::rendering::Camera>();
		cameraComponent->RendererIndex = 1u;
		cameraComponent->StretchFactor = 0.5f;
		auto lookAtComponent = camera1->AddComponent<c3d::components::other::LookAt>();
		lookAtComponent->Target = mesh1;
		camera1->Transform->Position = { 3.0f, 3.0f, 3.0f };
	}*/

	auto envmap = m_gameScene.CreateObject("Envmap");
	{
		auto envComponent = camera0->AddComponent<c3d::components::rendering::Environment>();
		envComponent->Diffuse = ga::assets::AssetManager::Global().Load<ga::gpu::Image>("/assets/envmap/Tokyo_BigSight_Env.hdr");
		//envComponent->Specular = ga::assets::AssetManager::Global().Load<ga::gpu::Image>("/assets/envmap/Tokyo_BigSight_3k.hdr");
		envComponent->Intensity = 1.0f;
	}

	auto light1 = m_gameScene.CreateObject("Light1");
	{
		auto lightComp = light1->AddComponent<c3d::components::rendering::Light>();
		lightComp->Color = glm::vec3(1.0f, 0.6f, 0.4f);
		lightComp->Intensity = 20.0f;
		lightComp->Type = c3d::components::rendering::ELightType::Directional;
		lightComp->SpotAngles = { 12.0f, 15.0f };
		light1->Transform->Position = { -3.0f, 3.0f, -3.0f };

		auto lookAtComponent = light1->AddComponent<c3d::components::other::LookAt>();
		lookAtComponent->Target = envmap;
	}

	auto light2 = m_gameScene.CreateObject("Light2");
	{
		auto lightComp = light2->AddComponent<c3d::components::rendering::Light>();
		lightComp->Color = glm::vec3(0.4f, 0.6f, 1.0f);
		lightComp->Intensity = 20.0f;
		lightComp->Type = c3d::components::rendering::ELightType::Point;
		lightComp->SpotAngles = { 12.0f, 15.0f };
		light2->Transform->Position = { -3.0f, 3.0f, 3.0f };

		auto lookAtComponent = light2->AddComponent<c3d::components::other::LookAt>();
		lookAtComponent->Target = player1;
	}

	/*auto sound = m_gameScene.CreateObject("Audio");
	{
		auto audioComp = sound->AddComponent<c3d::components::audio::AudioSource>();
		audioComp->Sound = ga::assets::AssetManager::Global().Load<ga::audio::SoundHandle>("/assets/evoke26.mp3");
	}*/


}

void ExampleGame::Deinitialize()
{
	m_gameScene.Clear();

	m_renderer.reset();

	Game::Deinitialize();
}

void ExampleGame::Update(c3d::GameSubsystems& subsystems, float t, float dt)
{
	auto camera = m_gameScene.GetObject("Camera 0");

	glm::vec3 offset = dt * 10.0f * glm::vec3(
		subsystems.platform.Input().IsHeld(ga::platform::EKey::Left) ? -1.0f : (subsystems.platform.Input().IsHeld(ga::platform::EKey::Right) ? 1.0f : 0.0f),
		0.0f,
		subsystems.platform.Input().IsHeld(ga::platform::EKey::Up) ? -1.0f : (subsystems.platform.Input().IsHeld(ga::platform::EKey::Down) ? 1.0f : 0.0f)
	);

	camera->Transform->Position = camera->Transform->Position() + offset;

	m_gameScene.Update(subsystems);

	

	auto& input = subsystems.platform.Input();

	if (input.IsPressed(ga::platform::EMouseButton::Left))
	{
		if (auto click = pathfinder.GetCoor(camera, subsystems, m_gameScene))
		{
			Node* node = pathfinder.At(click->x, click->z);
			if (node && node->player != nullptr)
			{
				player = node->player;
				current = node;
				m_path.clear();     
				m_pathIndex = 0;
			}
			else if (node && player)
			{
				BulletComponent::Shoot(m_gameScene, subsystems.gpu, player, node, 5.0f);
			}
		}
	}

	if (player && input.IsPressed(ga::platform::EMouseButton::Right))
	{
		if (auto click = pathfinder.GetCoor(camera, subsystems, m_gameScene))
		{
			glm::vec3 pos = player->Transform->Position();
			Node* start = pathfinder.At(pos.x, pos.z);
			Node* end = pathfinder.At(click->x, click->z);

			if (start && end && start != end && !end->isWall)
			{
				auto newPath = astar.AStar(start, end, &pathfinder);
				if (!newPath.empty())
				{
					m_path = std::move(newPath);
					m_pathIndex = 0;
					current = start;
				}
			}
		}
	}

	if (player && m_pathIndex < m_path.size())
	{
		glm::vec3 pos = player->Transform->Position();
		Node* target = m_path[m_pathIndex];

		float cost = target->cost > 0.0f ? target->cost : 1.0f;
		float step = (m_speed / cost) * dt;

		glm::vec3 targetPos = target->m_pos;
		targetPos.y = pos.y;

		glm::vec3 toTarget = targetPos - pos;
		float dist = glm::length(toTarget);

		if (dist <= step)
		{
			player->Transform->Position = targetPos;

			if (current && current->player == player)
			{
				current->player = nullptr;
			}
			target->player = player;
			current = target;

			m_pathIndex++;
		}
		else
		{
			player->Transform->Position = pos + (toTarget / dist) * step;
		}
	}
	
}

std::vector<ga::gpu::SemaphoreId> ExampleGame::Render(c3d::GameSubsystems& subsystems, ga::gpu::Image& frameImage, const ga::gpu::CommandEncoder& encoder)
{
	m_gameScene.Render(*m_renderer);
	return m_renderer->Render(subsystems.gpu, encoder, frameImage);
}

void ExampleGame::RenderUi()
{
	m_gameScene.RenderUi();
}
