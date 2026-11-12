#pragma once
#include <c3d/component.h>
#include <c3d/gamescene.h>
#include <gallium/gpu/device.h>
#include <cell.h>

class BulletComponent 
	: public c3d::Component
{
	GA_CTTI_OBJECT(BulletComponent, c3d::Component);

	glm::vec3 m_dir = { 0, 0, 0 };
	float m_speed = 0.0f;
	float m_remaining = 0.0f;
	
	Node* m_target = nullptr;
	bool m_done = false;

public:
	explicit BulletComponent(c3d::GameObject* owner);
	explicit BulletComponent(ga::core::CttiDeserializer& deserializer);

	static void Shoot(c3d::GameScene& scene, ga::gpu::Device& gpu, c3d::GameObject* shooter, Node* target, float speed);

	void Update(float t, float dt, c3d::GameSubsystems& subsystems) override;
};