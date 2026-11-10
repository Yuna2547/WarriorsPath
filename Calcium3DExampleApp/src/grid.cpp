#include "grid.h"
#include <cubecomponent.h>
#include <c3d/gameobject.h>
#include <gallium/platform/platform.h>
#include <gallium/platform/input.h>
#include <c3d/game.h>
#include <c3d/components/rendering/camera.h>
#include <c3d/component.h>
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <cmath>



Grid::Grid()
{
}

void Grid::CreateGrid(unsigned int width, unsigned int height)
{
	gridWidth = width;
	gridHeight = height;
	Node sizeNode;
	for (unsigned int y = 0; y < height; y++) {
		for (unsigned int x = 0; x < width; x++) {
			glm::vec3 m_pos = { sizeNode.m_size.x * x + sizeNode.m_size.x/2 ,0 , sizeNode.m_size.z * y + sizeNode.m_size.z/2 };
			Node* node = new Node();
			node->m_pos = m_pos;
			node->x = x;
			node->y = y;
			grid.push_back(node);
		}
	}

}

void Grid::AddWalls(unsigned int x, unsigned int y)
{
    if (x >= gridWidth || y >= gridHeight) 
    {
        return;
    }
    grid[y * gridWidth + x]->isWall = true;
}

bool Grid::LoadGrid(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cout << "Impossible d'ouvrir " << filename << std::endl;
        return false;
    }

	enemySpawns.clear();
    std::vector<std::string> lines;
    std::string line;
    unsigned int w = 0;
    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        int last = -1;
        for (int i = (int)line.size() - 1; i >= 0; i--)
        {
            if (line[i] == '#')
            {
                last = i;
                break;
            }
        }
        if (last != -1)
            w = std::max(w, (unsigned int)(last + 1));
        lines.push_back(line);
    }

    for (Node* n : grid) delete n;
    grid.clear();

    CreateGrid(w, (unsigned int)lines.size());

    for (unsigned int y = 0; y < lines.size(); y++)
    {
        for (unsigned int x = 0; x < lines[y].size(); x++)
        {
            if (lines[y][x] == '#')
            {
                AddWalls(x, y);
            }
            else if (lines[y][x] == '~' && x < gridWidth)
            {
                grid[y * gridWidth + x]->cost = 3;   
            }
            else if (lines[y][x] == 'E' && x < gridWidth)
            {
                enemySpawns.push_back({ (int)x, (int)y });

				Node* n = grid[y * gridWidth + x];
                n->isWall = true;
				n->isEnemy = true;
			}
        }
    }
    return true;
}

std::optional<glm::vec3> Grid::GetCoor(c3d::GameObject* camera, c3d::GameSubsystems& subsystem, c3d::GameScene& gameScene)
{
	if (subsystem.platform.Input().IsPressed(ga::platform::EMouseButton::Left))
	{
		auto cameraComp = camera->GetComponent<c3d::components::rendering::Camera>();
		auto [posCam, dirCam] = cameraComp->Deproject(subsystem.platform.Input().MousePosition());
		int distMax = 2000;
		auto distCamClick = gameScene.RayCast(posCam, dirCam, distMax);

		if (distCamClick)
		{
			return posCam + dirCam * (*distCamClick * distMax);
		}
	}
	return std::nullopt;
}

Node* Grid::At(int x_, int y_)
{
	if (x_ < 0 || y_ < 0 || x_ >= (int)gridWidth || y_ >= (int)gridHeight) 
	{
		return nullptr;
	}
	return grid[y_ * gridWidth + x_];
}

Node* Grid::At(float wx, float wz)
{
    return At((int)std::floor(wx), (int)std::floor(wz));
}

bool Grid::IsWall(Node node)
{
	return node.isWall;
}


