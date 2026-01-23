#pragma once
#include <string>


//-----------------------------------------------------------------------------------------------
struct Vec2;

//----------------------------------------------------------------------------------------------
struct WindowConfig
{
	bool			m_isEnabled = true;
	float			m_clientAspect = 2.0f;
	std::string		m_windowTitle = "Unnamed Application";
};

//-----------------------------------------------------------------------------------------------
class Window
{
public:
	Window( WindowConfig const& config );
	~Window();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	Vec2	GetNormalizedMouseUV() const;
	void*	GetHwnd() const;
	void*	GetDeviceContext() const;

private:
	void CreateOSWindow();
	void RunMessagePump();

public:
	WindowConfig m_config;
	void* m_displayDeviceContext = nullptr;
	void* m_windowHandle = nullptr;
};