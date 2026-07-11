#pragma once
#include <string>
#include <deque>


//-----------------------------------------------------------------------------------------------
class Timer;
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

	static bool Command_RemoteCmd( EventArgs& args ); // Note: have this function append remote=true instead?
	NetState GetNetState() const;
	int GetNumClients() const;

public:
	NetworkConfig m_config;
	Timer* m_stopTimer = nullptr;

	std::deque<char> m_sendQueue;
	std::deque<char> m_recvQueue;

	std::string m_remoteAddress = "127.0.0.1";
	std::string m_port = "3100";

private:
	uint64_t m_listenSocket;
	uint64_t m_clientSocket;
	uint64_t m_connectionToServer;

	int m_numClients = 0;
	NetState m_netState = NET_STATE_INACTIVE;
};


/*
struct NetworkConnection
	uint64_t m_socketId;
	std::deque m_sendQueue;
	std::deque m_recvQueue;
*/