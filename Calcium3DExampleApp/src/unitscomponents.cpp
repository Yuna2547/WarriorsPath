#include "unitscomponents.h"

void UnitsComponent::MovingUnits(c3d::GameObject& player, Node* click, Grid& pathfinder, Pathfinder& astar)
{
	glm::vec3 pos = player.Transform->Position();
	Node* start = pathfinder.At(pos.x, pos.z);
	Node* end = pathfinder.At(click->x, click->z);

	if (start && end && start != end && !end->isWall)
	{
		auto newPath = astar.AStar(start, end, &pathfinder);
		if (!newPath.empty())
		{
			m_path = std::move(newPath);
			m_pathIndex = 0;
			current = start;
		}
	}
}
