#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Input/InputSystem.hpp"

Engine* g_engine = nullptr;

Engine::Engine()
{
	m_render = new Renderer();
	m_camera = new Camera();
	m_input = new InputSystem();

	m_render->Startup();

	Vec2* bottomLeft = new Vec2(0.f, 0.f);
	Vec2* topRight = new Vec2(200.f, 100.f);
	m_camera->SetOrthoView(*bottomLeft, *topRight);
}

Engine::~Engine()
{
	m_input->Shutdown();
	delete m_input;
	m_input = nullptr;

	m_render->Shutdown();
	delete m_render;
	m_render = nullptr;

	m_camera->Shutdown();
	delete m_camera;
	m_camera = nullptr;
}

void Engine::BeginFrame()
{
	m_input->BeginFrame();
	m_render->BeginFrame();
	m_camera->BeginFrame();
}

void Engine::EndFrame()
{
	m_input->EndFrame();
	m_render->EndFrame();
	m_camera->EndFrame();
}
