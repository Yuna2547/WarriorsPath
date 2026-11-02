#pragma once

#include <gallium/render/mesh.h>
#include <c3d/component.h>
#include <c3d/gamescene.h>

struct Node {
	glm::vec3 m_pos;
	glm::vec3 m_size = { 1.0f, 1.0f, 1.0f };
	unsigned int cost;
	bool isWall = false;
};
