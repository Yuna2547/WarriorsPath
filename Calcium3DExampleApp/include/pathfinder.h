#ifndef PATHFINDER_H
#define PATHFINDER_H
#pragma once

#include <gallium/render/mesh.h>
#include <c3d/component.h>
#include <c3d/gamescene.h>

#include <grid.h>

class PathFinder
{
public:
	PathFinder();

	std::vector<Node*> CheckNeighbors(Node* node, Grid* grid);
	int Heuristic(Node* start, Node* end);
	std::vector<Node*> AStar(Node* start, Node* end, Grid* grid);

};

#endif

