#ifndef BULLETMANAGERCOMPONENT_H
#define BULLETMANAGERCOMPONENT_H
#pragma once
#include <c3d/component.h>
#include <c3d/gamescene.h>
#include <gallium/gpu/device.h>
#include <cell.h>
#include <grid.h>
#include <bulletcomponent.h>

class BulletManagerComponent 
	: public c3d::Component
{
	GA_CTTI_OBJECT(BulletManagerComponent, c3d::Component);

	std::vector<c3d::GameObject*> vecbullet;

public:
	explicit BulletManagerComponent(c3d::GameObject* owner);
	explicit BulletManagerComponent(ga::core::CttiDeserializer& deserializer);

	void Shoot(c3d::GameScene& scene, ga::gpu::Device& gpu, Node* target, float speed, Grid* grid); 

	void Update(float t, float dt, c3d::GameSubsystems& subsystems) override;
};

#endif