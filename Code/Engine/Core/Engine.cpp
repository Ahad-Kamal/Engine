#include "Engine/Core/Engine.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Window/Window.hpp"


//-----------------------------------------------------------------------------------------------
Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine( EngineConfig const& config )
	: m_config( config )
{
	g_engine = this;

	m_eventSys = new EventSystem( config.m_eventSysConfig );
	m_devConsole = new DevConsole( config.m_devConsoleConfig );
	m_window = new Window( config.m_windowConfig );
	m_render = new Renderer( config.m_renderConfig );
	m_input = new InputSystem( config.m_inputConfig );
	m_audio = new AudioSystem( config.m_audioConfig );

	m_eventSys->Startup();
	m_devConsole->Startup();
	m_window->Startup();
	m_render->Startup();
	m_input->Startup();
	m_audio->Startup();
}
//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	m_audio->Shutdown();
	delete m_audio;
	m_audio = nullptr;

	m_input->Shutdown();
	delete m_input;
	m_input = nullptr;

	m_render->Shutdown();
	delete m_render;
	m_render = nullptr;

	m_window->Shutdown();
	delete m_window;
	m_window = nullptr;

	m_devConsole->Shutdown();
	delete m_devConsole;
	m_devConsole = nullptr;

	m_eventSys->Shutdown();
	delete m_eventSys;
	m_eventSys = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{
	m_eventSys->BeginFrame();
	m_devConsole->BeginFrame();
	m_window->BeginFrame();
	m_render->BeginFrame();
	m_input->BeginFrame();
	m_audio->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	m_eventSys->EndFrame();
	m_devConsole->EndFrame();
	m_window->EndFrame();
	m_render->EndFrame();
	m_input->EndFrame();
	m_audio->EndFrame();
}
