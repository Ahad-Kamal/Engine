#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"

Engine* g_engine = nullptr;

Engine::Engine()
{
	m_render = new Renderer();
	m_camera = new Camera();

	m_render->Startup();

	Vec2* bottomLeft = new Vec2(0.f, 0.f);
	Vec2* topRight = new Vec2(200.f, 100.f);
	m_camera->SetOrthoView(*bottomLeft, *topRight);
}

Engine::~Engine()
{
	m_render->Shutdown();
	delete m_render;
	m_render = nullptr;

	delete m_camera;
	m_camera = nullptr;
}

void Engine::BeginFrame()
{
	m_render->BeginFrame();
}

void Engine::EndFrame()
{
	m_render->EndFrame();
}
