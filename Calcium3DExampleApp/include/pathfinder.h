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

	void AStar(Node* start, Node* end, Grid* grid);


};





#endif
