#include "grid.h"
#include <cubecomponent.h>
#include <c3d/gameobject.h>
#include <gallium/platform/platform.h>
#include <gallium/platform/input.h>
#include <c3d/game.h>
#include <c3d/components/rendering/camera.h>
#include <c3d/component.h>
#include <iostream>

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
	grid[y * gridWidth + x]->isWall = true;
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

bool Grid::IsWall(Node node)
{
	return node.isWall;
}


