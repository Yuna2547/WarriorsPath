#include "pathfinder.h"

void PathFinder::CreateGrid(float x, float y)
{
	Node sizeNode;
	for (float i = 0; i < x; i++) {
		for (float f = 0; f < y; f++) {
			glm::vec3 m_pos = { sizeNode.m_size.x * i ,0.50f , sizeNode.m_size.z * f };
			Node* node = new Node();
			node->m_pos = m_pos;
			grid.push_back(node);
		}
	}
}
