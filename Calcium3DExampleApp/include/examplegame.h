#ifndef EXAMPLEGAME_H
#define EXAMPLEGAME_H
#pragma once


#include <c3d/game.h>
#include <c3d/gamescene.h>

#include <grid.h>
#include <pathfinder.h>
#include <gallium/render/rendererbase.h>
#include <gallium/gpu/device.h>
#include <enemy.h>


class ExampleGame
	: public c3d::Game
{
	c3d::GameScene m_gameScene;
	std::unique_ptr<ga::render::RendererBase> m_renderer;
	Grid pathfinder;
	std::vector<Enemy> m_enemies;
	PathFinder astar;
	std::vector<Node*> m_path = { nullptr };
	size_t m_pathIndex = 0;
	float m_speed = 3.0f;
	c3d::GameObject* player = nullptr;
	Node* current = nullptr;
	bool pathEnded = true;

public:
	ExampleGame();


	inline const char* Title() const override { return "warriorsPath"; }
	inline glm::uvec3  Version() const override { return { 1, 0, 0 }; }


	void Initialize(ga::platform::Platform& platform, ga::gpu::Device& gpu) override;
	void Deinitialize() override;
	void Update(c3d::GameSubsystems& subsystems, float t, float dt) override;
	std::vector<ga::gpu::SemaphoreId> Render(c3d::GameSubsystems& subsystems, ga::gpu::Image& frameImage, const ga::gpu::CommandEncoder& encoder) override;


	void RenderUi() override;
};

#endif /* EXAMPLEGAME_H */