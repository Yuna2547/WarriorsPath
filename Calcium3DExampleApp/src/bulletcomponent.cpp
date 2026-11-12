#include "bulletcomponent.h"
#include <c3d/gameobject.h>
#include <c3d/components/rendering/mesh.h>
#include <sphere.h>

BulletComponent::BulletComponent(c3d::GameObject* owner)
	: c3d::Component(owner)
{
}

BulletComponent::BulletComponent(ga::core::CttiDeserializer& deserializer)
	: c3d::Component(deserializer)
{
}

void BulletComponent::Shoot(c3d::GameScene& scene, ga::gpu::Device& gpu, c3d::GameObject* shooter, Node* target, float speed)
{
	glm::vec3 origin = shooter->Transform->Position();
	glm::vec3 vec = target->m_pos - origin;
	vec.y = 0.0f;
	float dist = glm::length(vec);
	static SphereComponent* s_ref = nullptr;

	auto meshBullet = scene.CreateObject("BulletMeshSource");
	s_ref = meshBullet->AddComponent<SphereComponent>();
	s_ref->CreateProceduralMesh(gpu, 0.5f);

	auto bullet = scene.CreateObject("Bullet");
	bullet->AddComponent<c3d::components::rendering::Mesh>()->Asset = s_ref->GetMyMesh();
	bullet->Transform->Position = origin;
	bullet->Transform->Scale = { 0.3f, 0.3f, 0.3f };

	auto compBullet = bullet->AddComponent<BulletComponent>();
	compBullet->m_dir = vec / dist;
	compBullet->m_speed = speed;
	compBullet->m_remaining = dist;
	compBullet->m_target = target;
}

void BulletComponent::Update(float t, float dt, c3d::GameSubsystems& subsystems)
{
	if (m_done) return;
	
	float step = glm::min(m_speed * dt, m_remaining);
	m_remaining -= step;

	auto obj = GetGameObject();
	obj->Transform->Position = obj->Transform->Position() + m_dir * step;

	if (m_remaining > 0.0f)return;

	m_done = true;

	if (m_target && m_target->isEnemy)
	{
		m_target->hits++;
		if (m_target->hits >= 3)
		{
			m_target->isEnemy = false;   
			m_target->isWall = false;
			if (m_target->enemyObject)
			{
				m_target->enemyObject->Transform->Position = { 0.0f, -100.0f, 0.0f };
				m_target->enemyObject = nullptr;
			}
		}
	}

	if (m_remaining == 0)
	{
		obj->RemoveComponent<c3d::components::rendering::Mesh>();
		obj->Owner()->RemoveObject(obj);
	}
}
