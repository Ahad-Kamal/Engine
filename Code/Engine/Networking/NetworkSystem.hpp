#pragma once
#include <string>


//-----------------------------------------------------------------------------------------------
class NamedStrings;
typedef NamedStrings EventArgs;

//-----------------------------------------------------------------------------------------------
enum NetState
{
	NET_STATE_INACTIVE,
	NET_STATE_IDLE,
	NET_STATE_SERVER_LISTENING,
	NET_STATE_CLIENT_CONNECTING,
	NET_STATE_CLIENT_CONNECTED
};

//-----------------------------------------------------------------------------------------------
struct NetworkConfig
{
	bool m_isEnabled = false;
};

//-----------------------------------------------------------------------------------------------
class NetworkSystem
{
public:
	NetworkSystem( NetworkConfig const& config );
	~NetworkSystem();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void StartServer();
	void StartClient();

	void StopServer();
	void StopClient();

	static bool Command_RemoteCmd( EventArgs& args );

public:
	NetworkConfig m_config;

	std::string m_sendBuffer;
	std::string m_recvBuffer;

private:
	NetState m_netState = NET_STATE_INACTIVE;
};