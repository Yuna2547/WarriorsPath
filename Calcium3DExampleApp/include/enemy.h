#ifndef ENEMY_H
#define ENEMY_H	
#pragma once

#include <vector>
#include <cstdint>
#include <glm/glm.hpp>
#include <c3d/gameobject.h>
#include <c3d/gamescene.h>
#include <gallium/gpu/device.h>
#include <grid.h>

class Enemy
{
	int m_cellX, m_cellY;
	c3d::GameObject* m_object = nullptr;

public:
	Enemy(int cellX, int cellY);

	void Init(c3d::GameScene& scene, ga::gpu::Device& gpu, uint32_t bodyMat, int id);
	c3d::GameObject* Object() const { return m_object; }
};

#endif
