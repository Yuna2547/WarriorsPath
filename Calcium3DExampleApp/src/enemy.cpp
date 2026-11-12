#include "enemy.h"
#include <c3d/gameobject.h>
#include <c3d/components/rendering/mesh.h>
#include <sphere.h>
#include <string>

Enemy::Enemy(int cellX, int cellY)
	: m_cellX(cellX), m_cellY(cellY)
{
}

void Enemy::Init(c3d::GameScene& scene, ga::gpu::Device& gpu, uint32_t bodyMat, int id)
{
	auto body = scene.CreateObject("Enemy " + std::to_string(id));
	m_object = body;

	auto bodyMesh = body->AddComponent<c3d::components::rendering::Mesh>();
	auto sphere = body->AddComponent<SphereComponent>();

	sphere->CreateProceduralMesh(gpu, 0.4f);
	for (auto& p : sphere->GetMyMesh().primitives) p.materialIndex = bodyMat;

	bodyMesh->Asset = sphere->GetMyMesh();
	body->Transform->Position = { m_cellX + 0.5f, 0.0f, m_cellY + 0.5f };
}