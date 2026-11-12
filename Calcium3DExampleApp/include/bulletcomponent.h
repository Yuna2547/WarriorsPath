#ifndef BULLETCOMPONENT_H
#define BULLETCOMPONENT_H
#pragma once
#include <c3d/component.h>
#include <grid.h>

class BulletComponent
	: public c3d::Component
{
	GA_CTTI_OBJECT(BulletComponent, c3d::Component);


public:
	glm::vec3 m_dir = { 0, 0, 0 };
	float m_speed = 0.0f;
	float m_remaining = 0.0f;

	Node* m_target = nullptr;
	Grid* m_grid = nullptr;
	bool m_done = false;

public:
	explicit BulletComponent(c3d::GameObject* owner);
	explicit BulletComponent(ga::core::CttiDeserializer& deserializer);
};

#endif