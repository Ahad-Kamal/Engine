#pragma once

class Engine;
class Renderer;
class Camera;
class InputSystem;
class AudioSystem;

extern Engine* g_engine;

class Engine
{
public:
	Engine();
	~Engine();
	void BeginFrame();
	void EndFrame();

public:
	Renderer* m_render = nullptr;
	Camera* m_camera = nullptr;
	InputSystem* m_input = nullptr;
	AudioSystem* m_audio = nullptr;
};