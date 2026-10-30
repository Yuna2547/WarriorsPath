#include "pathfinder.h"
#include <cubecomponent.h>

PathFinder::PathFinder()
{
}

void PathFinder::CreateGrid(unsigned int width, unsigned int height)
{
	gridWidth = width;
	gridHeight = height;
	Node sizeNode;
	for (unsigned int y = 0; y < height; y++) {
		for (unsigned int x = 0; x < width; x++) {
			glm::vec3 m_pos = { sizeNode.m_size.x * x ,0.50f , sizeNode.m_size.z * y };
			Node* node = new Node();
			node->m_pos = m_pos;
			grid.push_back(node);
		}
	}

}

void PathFinder::AddWalls(unsigned int x, unsigned int y)
{
	grid[y * gridWidth + x]->isWall = true;
}

bool PathFinder::IsWall(Node node)
{
	return node.isWall;
}


