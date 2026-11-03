#include "pathfinder.h"

PathFinder::PathFinder()
{
}

std::vector<Node*> PathFinder::CheckNeighbors(Node* node, Grid* grid)
{
	std::vector<Node*> neighbors;

	int n1 = node->m_pos.x + 1 + node->m_pos.z * grid->gridWidth;
	int n2 = node->m_pos.x - 1 + node->m_pos.z * grid->gridWidth;
	int n3 = node->m_pos.x + node->m_pos.z + 1 * grid->gridWidth;
	int n4 = node->m_pos.x + node->m_pos.z - 1 * grid->gridWidth;

	if(!grid->grid[n1]->isWall || !grid->grid[n2]->isWall || !grid->grid[n3]->isWall || !grid->grid[n4]->isWall)
	{
		neighbors.push_back(grid->grid[n1]);
		neighbors.push_back(grid->grid[n2]);
		neighbors.push_back(grid->grid[n3]);
		neighbors.push_back(grid->grid[n4]);
	}

	return neighbors;
}

int PathFinder::Heuristic(Node* start, Node* end)
{
	return glm::abs(start->m_pos.x - end->m_pos.x) + glm::abs(start->m_pos.y - end->m_pos.y);
}

void PathFinder::AStar(Node* start, Node* end, Grid* grid)
{
	std::unordered_map<Node*, glm::uint32> open;
	open[start] = 0;
	std::unordered_map<Node*, Node*> parents;
	std::unordered_map<Node*, glm::uint32> g_costs;
	g_costs[start] = 0;

	while (!open.empty()) 
	{
		Node* visited = nullptr;
		for (auto& node : open) 
		{
			if(node.first->cost < visited->cost || visited == nullptr)
			{
				visited = node.first;
			}
		}
		open.erase(visited);
		for (auto& n : CheckNeighbors(visited, grid)) 
		{
			auto new_g_cost = g_costs[visited] + n->cost ;
			if(!g_costs.contains(n) || new_g_cost < g_costs[n])
			{
				auto new_f_cost = new_g_cost + Heuristic(n, end);
				g_costs[n] = new_g_cost;
				open[n] = new_f_cost;
				parents[n] = visited;
			}
		}
	}

}