#include "Engine/Core/Engine.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"

Engine* g_engine = nullptr;

Engine::Engine()
{
	m_camera = new Camera();
	m_render = new Renderer();
	m_audio = new AudioSystem();
	m_input = new InputSystem();

	m_audio->CreateOrGetSound()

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

	m_audio->Shutdown();
	delete m_audio;
	m_audio = nullptr;

	m_render->Shutdown();
	delete m_render;
	m_render = nullptr;

	m_camera->Shutdown();
	delete m_camera;
	m_camera = nullptr;
}

void Engine::BeginFrame()
{
	m_render->BeginFrame();
	m_camera->BeginFrame();
	m_audio->BeginFrame();
	m_input->BeginFrame();
}

void Engine::EndFrame()
{
	m_render->EndFrame();
	m_camera->EndFrame();
	m_audio->EndFrame();
	m_input->EndFrame();
}
