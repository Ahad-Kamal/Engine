#pragma once


//-----------------------------------------------------------------------------------------------
struct DearImGUIConfig
{
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
class DearImGui
{
public:
	DearImGui( DearImGUIConfig config );
	~DearImGui() = default;

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

public:
	DearImGUIConfig m_config;
};