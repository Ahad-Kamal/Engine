#pragma once
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/JobSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Window/Window.hpp"
#include "Engine/Window/DearImGui.hpp"
#include "Engine/Networking/NetworkSystem.hpp"


//-----------------------------------------------------------------------------------------------
class Engine;

//-----------------------------------------------------------------------------------------------
extern Engine* g_engine;

//-----------------------------------------------------------------------------------------------
struct EngineConfig
{
	EventSystemConfig	m_eventSysConfig;
	DevConsoleConfig	m_devConsoleConfig;
	WindowConfig		m_windowConfig;
	RenderConfig		m_renderConfig;
	AudioConfig			m_audioConfig;
	InputConfig			m_inputConfig;
	NetworkConfig		m_networkConfig;
	JobSystemConfig		m_jobSysConfig;
	DearImGUIConfig		m_dearImGuiConfig;
};

//-----------------------------------------------------------------------------------------------
class Engine
{
public:
	Engine( EngineConfig const&	config );
	~Engine();
	void BeginFrame();
	void EndFrame();

public:
	EventSystem* m_eventSys = nullptr;
	DevConsole* m_devConsole = nullptr;
	Window* m_window = nullptr;
	Renderer* m_render = nullptr;
	AudioSystem* m_audio = nullptr;
	InputSystem* m_input = nullptr;
	NetworkSystem* m_networkSys = nullptr;
	JobSystem* m_jobSys = nullptr;
	DearImGui* m_dearImGui = nullptr;

	EngineConfig m_config;
};