#include "Engine/Core/Engine.hpp"
#include "../Renderer/Renderer.hpp"
#include "../Renderer/Camera.hpp"

Engine* g_engine = nullptr;

Engine::Engine()
{
	m_render = new Renderer();
	m_camera = new Camera();

	m_render->Startup();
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
