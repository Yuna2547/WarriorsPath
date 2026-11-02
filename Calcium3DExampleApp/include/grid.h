#ifndef GRID_H
#define GRID_H
#pragma once

#include "cell.h"

class Grid {
public:
	unsigned int gridWidth;
	unsigned int gridHeight;
	std::vector<Node*> grid;

	Grid();

	void CreateGrid(unsigned int width, unsigned int height);
	void AddWalls(unsigned int x, unsigned int y);
	void GetCoor(c3d::GameObject* camera, c3d::GameSubsystems& subsystem, c3d::GameScene& gameScene);

	bool IsWall(Node node);


};




#endif
