#ifndef UNITSCOMPONENTS_H
#define UNITSCOMPONENTS_H
#pragma once

#include <c3d/component.h>
#include <c3d/gamescene.h>
#include <cell.h>
#include <grid.h>
#include <pathfinder.h>
#include <vector>

class UnitsComponent
	: public c3d::Component
{
	GA_CTTI_OBJECT(UnitsComponent, c3d::Component);

	Grid* m_grid = nullptr;
	PathFinder* m_astar = nullptr;

	std::vector<Node*> m_path;
	size_t m_pathIndex = 0;
	float m_speed = 3.0f;
	Node* m_current = nullptr;  
	c3d::GameObject* m_self = nullptr;

public:
	explicit UnitsComponent(c3d::GameObject* owner);
	explicit UnitsComponent(ga::core::CttiDeserializer& deserializer);

	void Init(c3d::GameObject* self, Grid* grid, PathFinder* astar, float speed);

	bool MovingUnits(Node* end);

	bool IsMoving() const;

	void Update(float t, float dt, c3d::GameSubsystems& subsystems) override;
};

#endif