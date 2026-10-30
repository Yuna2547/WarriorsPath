#ifndef PATHFINDER_H
#define PATHFINDER_H
#pragma once

#include <gallium/render/mesh.h>
#include <c3d/component.h>

struct Node {
	glm::vec3 m_pos;
	glm::vec3 m_size = { 4.0f, 0.50f, 4.0f };
	unsigned int cost;
};

class PathFinder {
public:

};




#endif
