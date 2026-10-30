#ifndef PATHFINDER_H
#define PATHFINDER_H
#pragma once

#include <gallium/render/mesh.h>
#include <c3d/component.h>

struct Node {
	glm::vec3 m_pos;
	glm::vec3 m_size = { 1.0f, 1.0f, 1.0f };
	unsigned int cost;
	bool isWall = false;
};

class PathFinder {
public:
	unsigned int gridWidth;
	unsigned int gridHeight;
	std::vector<Node*> grid;

	PathFinder();

	void CreateGrid(unsigned int width, unsigned int height);
	void AddWalls(unsigned int x, unsigned int y);
	bool IsWall(Node node);


};




#endif
