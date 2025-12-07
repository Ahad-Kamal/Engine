#pragma once
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Window/Window.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Input/InputSystem.hpp"


//-----------------------------------------------------------------------------------------------
class Engine;
class Window;
class Renderer;
class InputSystem;
class AudioSystem;

//-----------------------------------------------------------------------------------------------
extern Engine* g_engine;


//-----------------------------------------------------------------------------------------------
struct EngineConfig
{
	EventSystemConfig	m_eventSysConfig;
	WindowConfig		m_windowConfig;
	RenderConfig		m_renderConfig;
	AudioConfig			m_audioConfig;
	InputConfig			m_inputConfig;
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
	Window* m_window = nullptr;
	Renderer* m_render = nullptr;
	AudioSystem* m_audio = nullptr;
	InputSystem* m_input = nullptr;

	EngineConfig m_config;
};