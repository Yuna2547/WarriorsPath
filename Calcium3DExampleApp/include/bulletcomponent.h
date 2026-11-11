#ifndef BULLETCOMPONENT_H
#define BULLETCOMPONENT_H
#pragma once
#include <c3d/component.h>
#include <cell.h>

class BulletComponent
	: public c3d::Component
{
	GA_CTTI_OBJECT(BulletComponent, c3d::Component);
	ga::render::Mesh myMesh;
	float radius = 0.0f;
	glm::vec3 directionVector;
	float speed_ = 0.0f;
	c3d::GameObject* bullet = nullptr;

public:

	explicit BulletComponent(c3d::GameObject* owner);
	explicit BulletComponent(ga::core::CttiDeserializer& deserializer);

	void CreateSphere(float r, int slices, int stacks, std::vector<glm::vec3>& positions, std::vector<glm::vec3>& normals, std::vector<uint32_t>& indices);
	void CreateProceduralMesh(ga::gpu::Device& gpu, float r, int slices = 32, int stacks = 16);

	void ShootBullet(c3d::GameObject* shooter, Node* direction, float speed);
	void Update(float t, float dt, c3d::GameSubsystems& subsystems) override;


};

#endif
