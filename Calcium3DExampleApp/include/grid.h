#ifndef GRID_H
#define GRID_H
#pragma once

#include "cell.h"
#include <optional>
#include <string>
#include <vector>

struct EnemySpawn { int x, y; };

class Grid {
public:
	unsigned int gridWidth;
	unsigned int gridHeight;
	std::vector<Node*> grid;
	std::vector<EnemySpawn> enemySpawns;

	Grid();

	void CreateGrid(unsigned int width, unsigned int height);
	void AddWalls(unsigned int x, unsigned int y);
	bool LoadGrid(const std::string& filename);
	std::optional<glm::vec3> GetCoor(c3d::GameObject* camera, c3d::GameSubsystems& subsystem, c3d::GameScene& gameScene);
	Node* At(int x, int y);
	Node* At(float wx, float wy);

	bool IsWall(Node node);


};




#endif
