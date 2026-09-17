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

	if( config.m_eventSysConfig.m_isEnabled )		m_eventSys = new EventSystem( config.m_eventSysConfig );
	if( config.m_windowConfig.m_isEnabled )			m_window = new Window( config.m_windowConfig );
	if( config.m_renderConfig.m_isEnabled )			m_render = new Renderer( config.m_renderConfig );
	if( config.m_inputConfig.m_isEnabled )			m_input = new InputSystem( config.m_inputConfig );
	if( config.m_devConsoleConfig.m_isEnabled )		m_devConsole = new DevConsole( config.m_devConsoleConfig );
	if( config.m_audioConfig.m_isEnabled )			m_audio = new AudioSystem( config.m_audioConfig );
	if( config.m_networkConfig.m_isEnabled )		m_networkSys = new NetworkSystem( config.m_networkConfig );
	if( config.m_jobSysConfig.m_isEnabled )			m_jobSys = new JobSystem( config.m_jobSysConfig );
	if( config.m_dearImGuiConfig.m_isEnabled )		m_dearImGui = new DearImGui( config.m_dearImGuiConfig );

	if( m_eventSys )	m_eventSys->Startup();
	if( m_window )		m_window->Startup();
	if( m_render )		m_render->Startup();
	if( m_devConsole )	m_devConsole->Startup();
	if(	m_input )		m_input->Startup();
	if( m_audio )		m_audio->Startup();
	if( m_networkSys )	m_networkSys->Startup();
	if( m_jobSys )		m_jobSys->Startup();
	if( m_dearImGui )	m_dearImGui->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	m_dearImGui->Shutdown();
	delete m_dearImGui;
	m_dearImGui = nullptr;

	m_jobSys->Shutdown();
	delete m_jobSys;
	m_jobSys = nullptr;

	m_networkSys->Shutdown();
	delete m_networkSys;
	m_networkSys = nullptr;

	m_audio->Shutdown();
	delete m_audio;
	m_audio = nullptr;

	m_input->Shutdown();
	delete m_input;
	m_input = nullptr;

	m_devConsole->Shutdown();
	delete m_devConsole;
	m_devConsole = nullptr;

	m_render->Shutdown();
	delete m_render;
	m_render = nullptr;

	m_window->Shutdown();
	delete m_window;
	m_window = nullptr;

	m_eventSys->Shutdown();
	delete m_eventSys;
	m_eventSys = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{
	if( m_eventSys )	m_eventSys->BeginFrame();
	if( m_devConsole )	m_devConsole->BeginFrame();
	if( m_window )		m_window->BeginFrame();
	if( m_render )		m_render->BeginFrame();
	if( m_input )		m_input->BeginFrame();
	if( m_audio )		m_audio->BeginFrame();
	if( m_networkSys )	m_networkSys->BeginFrame();
	if( m_jobSys )		m_jobSys->BeginFrame();
	if( m_dearImGui )	m_dearImGui->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	if( m_eventSys )	m_eventSys->EndFrame();
	if( m_devConsole )	m_devConsole->EndFrame();
	if( m_window )		m_window->EndFrame();
	if( m_dearImGui )	m_dearImGui->EndFrame();
	if( m_render )		m_render->EndFrame();
	if( m_input )		m_input->EndFrame();
	if( m_audio )		m_audio->EndFrame();
	if( m_networkSys )	m_networkSys->EndFrame();
	if( m_jobSys )		m_jobSys->EndFrame();
}
