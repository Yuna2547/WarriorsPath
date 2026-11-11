#include "BulletComponent.h"
#include <c3d/gameobject.h>
#include <c3d/gamescene.h>
#include <cmath>
#include <iostream>

BulletComponent::BulletComponent(c3d::GameObject* owner)
	: c3d::Component(owner)
{
}

BulletComponent::BulletComponent(ga::core::CttiDeserializer& deserializer)
	: c3d::Component(deserializer)
{
}

void BulletComponent::CreateSphere(float r, int slices, int stacks, std::vector<glm::vec3>& positions, std::vector<glm::vec3>& normals, std::vector<uint32_t>& indices)
{
	radius = r;
	const float pi = glm::pi<float>();

	for (int i = 0; i <= stacks; i++)
	{
		float phi = pi * i / stacks;
		for (int j = 0; j <= slices; j++)
		{
			float theta = 2.0f * pi * j / slices;

			glm::vec3 n = {
				std::sin(phi) * std::cos(theta),
				std::cos(phi),
				std::sin(phi) * std::sin(theta)
			};

			normals.push_back(n);
			positions.push_back(n * r);
		}
	}

	for (int i = 0; i < stacks; i++)
	{
		for (int j = 0; j < slices; j++)
		{
			uint32_t a = i * (slices + 1) + j;
			uint32_t b = a + slices + 1;

			indices.push_back(a);
			indices.push_back(a + 1);
			indices.push_back(b);

			indices.push_back(a + 1);
			indices.push_back(b + 1);
			indices.push_back(b);
		}
	}
}

void BulletComponent::CreateProceduralMesh(ga::gpu::Device& gpu, float r, int slices, int stacks)
{
	std::vector<glm::vec3> positions, normals;
	std::vector<uint32_t> indices;
	CreateSphere(r, slices, stacks, positions, normals, indices);

	myMesh.UploadStream<ga::render::EVertexStream::Position>(gpu, positions);
	myMesh.UploadStream<ga::render::EVertexStream::Normal>(gpu, normals);
	myMesh.UploadIndices(gpu, indices);

	std::vector<glm::mat4> localMatrices = {
		glm::identity<glm::mat4>(),
		glm::identity<glm::mat4>()
	};

	myMesh.primitives.push_back(ga::render::Mesh::Primitive{
		.name = "Bullet mesh",
		.materialIndex = uint32_t(-1),
		.startIndex = 0,
		.indexCount = uint32_t(indices.size()),
		.localTransformBuffer = std::make_unique<ga::gpu::Buffer>(gpu, ga::gpu::BufferInfo {
			.usage = ga::gpu::EBufferUsage::UniformBuffer,
			.size = 2 * sizeof(glm::mat4),
			.initialData = localMatrices.data()
		}),
		.localTransform = glm::identity<glm::mat4>()
		});
}

void BulletComponent::ShootBullet(c3d::GameObject* shooter, Node* direction, float speed)
{
	speed_ = speed;
	directionVector = direction->m_pos - shooter->Transform->Position();
	bullet = GetGameObject()->Owner()->CreateObject("Bullet");
	{
		bullet->Transform->Position = shooter->Transform->Position();
		bullet->Transform->Scale = { 0.2f, 0.2f, 0.8f };
		auto bulletComponent = bullet->AddComponent<BulletComponent>();
		std::cout << "test";

	}
	
}

void BulletComponent::Update(float t, float dt, c3d::GameSubsystems& subsystems)
{
	if(bullet)
	{
		bullet->Transform->Position += directionVector * dt * speed_;
	}
}
