#pragma once


//-----------------------------------------------------------------------------------------------
struct JobSystemConfig
{
	bool m_isEnabled = false;
};

//-----------------------------------------------------------------------------------------------
class JobSystem
{
public:
	JobSystem( JobSystemConfig const config );
	~JobSystem();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

public:
	JobSystemConfig m_config;
};