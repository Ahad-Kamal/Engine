#pragma once


//-----------------------------------------------------------------------------------------------
struct DearImGUIConfig
{
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
class DearImGui
{
	friend class Renderer; // Only the Renderer can create new Texture objects!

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