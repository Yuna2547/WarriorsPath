#include "pathfinder.h"
#include <cubecomponent.h>
#include <c3d/gameobject.h>
#include <gallium/platform/platform.h>
#include <gallium/platform/input.h>
#include <c3d/game.h>
#include <c3d/components/rendering/camera.h>
#include <c3d/component.h>
#include <iostream>

PathFinder::PathFinder()
{
}

void PathFinder::CreateGrid(unsigned int width, unsigned int height)
{
	gridWidth = width;
	gridHeight = height;
	Node sizeNode;
	for (unsigned int y = 0; y < height; y++) {
		for (unsigned int x = 0; x < width; x++) {
			glm::vec3 m_pos = { sizeNode.m_size.x * x + sizeNode.m_size.x/2 ,0.50f , sizeNode.m_size.z * y + sizeNode.m_size.z/2 };
			Node* node = new Node();
			node->m_pos = m_pos;
			grid.push_back(node);
		}
	}

}

void PathFinder::AddWalls(unsigned int x, unsigned int y)
{
	grid[y * gridWidth + x]->isWall = true;
}

void PathFinder::GetCoor(c3d::GameObject* camera, c3d::GameSubsystems& subsystem, c3d::GameScene& gameScene)
{
	if (subsystem.platform.Input().IsPressed(ga::platform::EMouseButton::Left)) 
	{
		auto cameraComp = camera->GetComponent<c3d::components::rendering::Camera>();
		auto [posCam, dirCam] = cameraComp->Deproject(subsystem.platform.Input().MousePosition());
		int distMax = 2000;
		auto distCamClick = gameScene.RayCast(posCam, dirCam, distMax);

		if (distCamClick) 
		{
			float dist = *distCamClick * distMax;
			glm::vec3 click = posCam + dirCam * dist;

			glm::vec2 click2d = { click.x , click.z };

			std::cout << "Pos x, y : " << click2d.x << " " << click2d.y << std::endl;
		}
	}
}

bool PathFinder::IsWall(Node node)
{
	return node.isWall;
}


