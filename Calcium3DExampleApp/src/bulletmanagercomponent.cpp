#include "bulletmanagercomponent.h"
#include <c3d/gameobject.h>
#include <c3d/components/rendering/mesh.h>
#include <sphere.h>

BulletManagerComponent::BulletManagerComponent(c3d::GameObject* owner)
	: c3d::Component(owner)
{
}

BulletManagerComponent::BulletManagerComponent(ga::core::CttiDeserializer& deserializer)
	: c3d::Component(deserializer)
{
}

void BulletManagerComponent::Shoot(c3d::GameScene& scene, ga::gpu::Device& gpu, Node* target, float speed, Grid* grid)
{
	glm::vec3 origin = GetGameObject()->Transform->Position();
	glm::vec3 vec = target->m_pos - origin;
	vec.y = 0.0f;
	float dist = glm::length(vec);


	auto bullet = scene.CreateObject("Bullet");
	auto s_ref = bullet->AddComponent<SphereComponent>();
	s_ref->CreateProceduralMesh(gpu, 0.5f);
	bullet->AddComponent<c3d::components::rendering::Mesh>()->Asset = s_ref->GetMyMesh();
	bullet->Transform->Position = origin;
	bullet->Transform->Scale = { 0.3f, 0.3f, 0.3f };

	auto compBullet = bullet->AddComponent<BulletComponent>();
	compBullet->m_dir = vec / dist;
	compBullet->m_speed = speed;
	compBullet->m_remaining = dist;
	compBullet->m_target = target;
	compBullet->m_grid = grid;

	vecbullet.push_back(bullet);
}

void BulletManagerComponent::Update(float t, float dt, c3d::GameSubsystems& subsystems)
{
	if (!vecbullet.empty())
	{
		for (auto& b : vecbullet)
		{
			auto comp = b->GetComponent<BulletComponent>();

			if (comp->m_done) continue;

			float step = glm::min(comp->m_speed * dt, comp->m_remaining);
			comp->m_remaining -= step;

			b->Transform->Position = b->Transform->Position() + comp->m_dir * step;

			if (comp->m_grid)
			{
				glm::vec3 p = b->Transform->Position();
				Node* cell = comp->m_grid->At(p.x, p.z);
				if (cell && cell->isWall && !cell->isEnemy)
				{
					comp->m_done = true;
					b->RemoveComponent<c3d::components::rendering::Mesh>();
					b->Owner()->RemoveObject(b);
					continue;
				}
			}

			if (comp->m_remaining > 0.0f)
			{
				continue;
			}

			comp->m_done = true;

			if (comp->m_target && comp->m_target->isEnemy)
			{
				comp->m_target->hits++;
				if (comp->m_target->hits >= 3)
				{
					comp->m_target->isEnemy = false;
					comp->m_target->isWall = false;
					if (comp->m_target->enemyObject)
					{
						comp->m_target->enemyObject->Transform->Position = { 0.0f, -100.0f, 0.0f };
						comp->m_target->enemyObject = nullptr;
					}
				}
			}

			b->RemoveComponent<c3d::components::rendering::Mesh>();
			b->Owner()->RemoveObject(b);
		}
	}
}