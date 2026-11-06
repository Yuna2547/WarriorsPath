#ifndef SPHERECOMPONENT_H
#define SPHERECOMPONENT_H
#pragma once

#include <gallium/render/mesh.h>
#include <c3d/component.h>

class SphereComponent
	: public c3d::Component
{
	GA_CTTI_OBJECT(SphereComponent, c3d::Component);

	ga::render::Mesh myMesh;
	float radius = 0.0f;

public:

	explicit SphereComponent(c3d::GameObject* owner);
	explicit SphereComponent(ga::core::CttiDeserializer& deserializer);

	void CreateSphere(float radius, int slices, int stacks, std::vector<glm::vec3>& positions, std::vector<glm::vec3>& normals, std::vector<uint32_t>& indices);
	void CreateProceduralMesh(ga::gpu::Device& gpu, float radius, int slices = 32, int stacks = 16);

	ga::render::Mesh& GetMyMesh();
	float GetRadius() const;
};
#endif