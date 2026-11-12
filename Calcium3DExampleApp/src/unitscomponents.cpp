#include "unitscomponents.h"
#include <c3d/gameobject.h>

UnitsComponent::UnitsComponent(c3d::GameObject* owner)
	: c3d::Component(owner)
{
}

UnitsComponent::UnitsComponent(ga::core::CttiDeserializer& deserializer)
	: c3d::Component(deserializer)
{
}

void UnitsComponent::Init(c3d::GameObject* self, Grid* grid, PathFinder* astar, float speed)
{
	m_self = self;
	m_grid = grid;
	m_astar = astar;
	m_speed = speed;

	glm::vec3 pos = m_self->Transform->Position();
	m_current = m_grid->At(pos.x, pos.z);
}

bool UnitsComponent::MovingUnits(Node* end)
{
	if (!m_grid || !m_astar || !end)
	{
		return false;
	}

	glm::vec3 pos = m_self->Transform->Position();
	Node* start = m_grid->At(pos.x, pos.z);

	if (!start || start == end || end->isWall)
	{
		return false;
	}

	auto newPath = m_astar->AStar(start, end, m_grid);
	if (newPath.empty())
	{
		return false;
	}

	m_path = std::move(newPath);
	m_pathIndex = 0;
	if (!m_current)
	{
		m_current = start;
	}
	return true;
}

bool UnitsComponent::IsMoving() const
{
	return m_pathIndex < m_path.size();
}

void UnitsComponent::Update(float t, float dt, c3d::GameSubsystems& subsystems)
{
	if (!m_self || !IsMoving())
	{
		return;
	}
	c3d::GameObject* self = m_self;
	glm::vec3 pos = self->Transform->Position();
	Node* target = m_path[m_pathIndex];

	float cost = target->cost > 0 ? (float)target->cost : 1.0f;
	float step = (m_speed / cost) * dt;

	glm::vec3 targetPos = target->m_pos;
	targetPos.y = pos.y;

	glm::vec3 toTarget = targetPos - pos;
	float dist = glm::length(toTarget);

	if (dist <= step)
	{
		self->Transform->Position = targetPos;

		if (m_current && m_current->player == self)
		{
			m_current->player = nullptr;
		}

		target->player = self;
		m_current = target;
		m_pathIndex++;
		m_pathIndex++;
		if (m_pathIndex >= m_path.size())
		{
			m_path.clear();
			m_pathIndex = 0;
		}
	}
	else
	{
		self->Transform->Position = pos + (toTarget / dist) * step;
	}
}