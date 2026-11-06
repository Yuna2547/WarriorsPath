#include "pathfinder.h"

PathFinder::PathFinder()
{
}

std::vector<Node*> PathFinder::CheckNeighbors(Node* node, Grid* grid)
{
	std::vector<Node*> neighbors;
	std::vector<int> dx = { 1, -1, 0, 0 };
	std::vector<int> dy = { 0, 0, 1, -1 };

	for (size_t i = 0; i < dx.size(); i++)
	{
		Node* n = grid->At(node->x + dx[i], node->y + dy[i]);
		if (n && !n->isWall)
		{
			neighbors.push_back(n);
		}
	}
	return neighbors;
}

int PathFinder::Heuristic(Node* start, Node* end)
{
	return glm::abs(start->x - end->x) + glm::abs(start->y - end->y);
}

std::vector<Node*> PathFinder::AStar(Node* start, Node* end, Grid* grid)
{
	std::vector<Node*> path;                                 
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
			if (visited == nullptr || node.second < open[visited])   
			{
				visited = node.first;
			}
		}

		if (visited == end)
		{
			for (Node* n = end; n != start; n = parents[n])
			{
				path.push_back(n);
			}
			std::reverse(path.begin(), path.end());  
			return path;
		}


		open.erase(visited);
		for (Node* n : CheckNeighbors(visited, grid))
		{
			glm::uint32 new_g_cost = g_costs[visited] + n->cost;
			if (!g_costs.contains(n) || new_g_cost < g_costs[n])
			{
				g_costs[n] = new_g_cost;
				open[n] = new_g_cost + Heuristic(n, end);
				parents[n] = visited;
			}
		}
	}
	return path;
}