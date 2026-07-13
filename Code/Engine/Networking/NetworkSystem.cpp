#include "Engine/Networking/NetworkSystem.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/Timer.hpp"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <WinSock2.h>
#include <WS2TCPIP.h>
#pragma comment(lib, "Ws2_32.lib")


//-----------------------------------------------------------------------------------------------
NetworkSystem::NetworkSystem( NetworkConfig const& config )
	: m_config( config )
{
}

//-----------------------------------------------------------------------------------------------
NetworkSystem::~NetworkSystem()
{

}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::Startup()
{
	SubscribeEventCallbackFunction( "RemoteCmd", Command_RemoteCmd );
	g_engine->m_devConsole->AddValidCommand( "RemoteCmd" );
	m_listenSocket = INVALID_SOCKET;
	m_clientSocket = INVALID_SOCKET;
	m_connectionToServer = INVALID_SOCKET;


	WSADATA data;
	int errorCode = WSAStartup( MAKEWORD( 2,2 ), &data );

	if( errorCode != 0 )
	{
		std::string errorString = Stringf( "Error: Something went wrong with the NetworkSystem startup; WSAStartup returned error code: %d", errorCode );
		ERROR_AND_DIE( errorString );
	}
	m_netState = NET_STATE_IDLE;
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::Shutdown()
{
	if( !this )
	{
		return;
	}

	delete m_stopTimer;
	m_stopTimer = nullptr;

	int errorCode = WSACleanup();

	if( errorCode == SOCKET_ERROR )
	{
		errorCode = WSAGetLastError();
		std::string errorString = Stringf( "Error: Something went wrong with the NetworkSystem shutdown; WSACleanup returned error code: %d", errorCode );
		ERROR_AND_DIE( errorString );
	}
	m_netState = NET_STATE_INACTIVE;
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame()
{
	SOCKET newClientSocket;
	int result;
	timeval waitTime = {};

	switch( m_netState )
	{
		case NET_STATE_SERVER_LISTENING:
			// While waiting for a client to connect
			if( !m_stopTimer ) // If we are disconnecting, stop listening for new clients
			{
				newClientSocket = accept( (SOCKET)m_listenSocket, NULL, NULL );
				if( newClientSocket != INVALID_SOCKET )
				{
					m_clientSocket = newClientSocket;
					// if the above returned a valid client socket, set it to non-blocking
					unsigned long blockingMode = 1;
					ioctlsocket( (SOCKET)m_clientSocket, FIONBIO, &blockingMode );
					m_numClients = 1;
					g_engine->m_devConsole->AddLine( Rgba8::GREEN, "Client Connected!" );
				}
			}

			// While connected
			// Do do, make this a vector of listening clients, not just one
			if( m_clientSocket != INVALID_SOCKET )
			{
				constexpr int SEND_BUFFER_SIZE = 1200;
				if( !m_sendQueue.empty() )
				{
					char sendBuffer[ SEND_BUFFER_SIZE ] = {};
					int writeSlot = 0;
					while( !m_sendQueue.empty() && writeSlot < SEND_BUFFER_SIZE )
					{
						sendBuffer[ writeSlot++ ] = m_sendQueue.back();
						m_sendQueue.pop_back();
					}
					// Add While loop to add up to SEND_BUFFER_SIZE bytes of data from the queue to the buffer
					int numBytesToSend = writeSlot;
					// Note:result = bytes sent
					result = send( (SOCKET)m_clientSocket, sendBuffer, numBytesToSend, 0);
				}

				int recvBufferSize = SEND_BUFFER_SIZE; // default buffer length
				char recvBuffer[ SEND_BUFFER_SIZE ] = {};
				result = recv( (SOCKET)m_clientSocket, recvBuffer, recvBufferSize, 0 );
				
				for( int charNum = result - 1; charNum >= 0; charNum-- )
				{
					m_recvQueue.push_front( recvBuffer[ charNum ] );
				}
				if( result > 0 && result < SEND_BUFFER_SIZE - 12 )
				{
					std::string remoteString = " remote=true";
					for( int charIndex = 0; charIndex < 12; charIndex++ )
					{
						m_recvQueue.push_back( remoteString[ charIndex ] );
					}
				}
				else if( result < 0 )
				{
					DebuggerPrintf( "recv failed: %d\n", WSAGetLastError() );
				}
			}
			break;

		case NET_STATE_CLIENT_CONNECTING:
			// While trying to connect, check status of an ongoing connection attempt
			fd_set writeSockets; // List of sockets that can be written to
			fd_set exceptSockets; // List of sockets with errors
			FD_ZERO( &writeSockets ); // clear
			FD_ZERO( &exceptSockets ); // clear

			FD_SET( (SOCKET)m_connectionToServer, &writeSockets ); // push back
			FD_SET( (SOCKET)m_connectionToServer, &exceptSockets ); // push back
			result = select( 0, NULL, &writeSockets, &exceptSockets, &waitTime ); // gathers connection status information about each socket in both sets 
			if( result == SOCKET_ERROR ) // If the return code is SOCKET_ERROR the connection attempt failed and you should call connect again.
			{
				// Begin connecting to a server
				IN_ADDR inAddr;
				result = inet_pton( AF_INET, m_remoteAddress.c_str(), &inAddr ); // server's IP
				if( result != 1 )
				{
					result = WSAGetLastError();
					std::string errorString = Stringf( "Error: Something went wrong with the NetworkSystem Client Startup; inet_pton returned error code: %d", result );
					ERROR_AND_DIE( errorString );
				}

				uint32_t serverIPAddressU32 = ntohl( inAddr.S_un.S_addr );
				uint16_t serverPortU16 = static_cast<unsigned short>( atoi( m_port.c_str() ) );
				sockaddr_in addr;
				addr.sin_family = AF_INET;
				addr.sin_addr.S_un.S_addr = htonl( serverIPAddressU32 );
				addr.sin_port = htons( serverPortU16 );
				connect( (SOCKET)m_connectionToServer, (sockaddr*)( &addr ), static_cast<int>( sizeof( addr ) ) );
				m_netState = NET_STATE_CLIENT_CONNECTING;
			}
			else // If the return code is 0 do nothing and keep checking the socket status each frame.
			{
				result = FD_ISSET( m_connectionToServer, &exceptSockets );
				if( result != 0 ) // If true (nonzero), this socket is in the list of error sockets; the connection failed!  You must call connect() again.
				{
					// Begin connecting to a server
					IN_ADDR inAddr;
					result = inet_pton( AF_INET, m_remoteAddress.c_str(), &inAddr ); // server's IP
					if( result != 1 )
					{
						result = WSAGetLastError();
						std::string errorString = Stringf( "Error: Something went wrong with the NetworkSystem Client Startup; inet_pton returned error code: %d", result );
						ERROR_AND_DIE( errorString );
					}

					uint32_t serverIPAddressU32 = ntohl( inAddr.S_un.S_addr );
					uint16_t serverPortU16 = static_cast<unsigned short>( atoi( m_port.c_str() ) );
					sockaddr_in addr;
					addr.sin_family = AF_INET;
					addr.sin_addr.S_un.S_addr = htonl( serverIPAddressU32 );
					addr.sin_port = htons( serverPortU16 );
					connect( (SOCKET)m_connectionToServer, (sockaddr*)( &addr ), static_cast<int>( sizeof( addr ) ) );
					m_netState = NET_STATE_CLIENT_CONNECTING;
				}
				result = FD_ISSET( m_connectionToServer, &writeSockets );
				if( result != 0 ) // If true (nonzero), this socket is in the list of writeable sockets; the connection succeeded!  You can now send() & recv().
				{
					m_netState = NET_STATE_CLIENT_CONNECTED;
					g_engine->m_devConsole->AddLine( Rgba8::GREEN, "Connected to Server!" );
				}
			}
			break;

		case NET_STATE_CLIENT_CONNECTED:
			constexpr int SEND_BUFFER_SIZE = 1200;
			if( !m_sendQueue.empty() )
			{
				char sendBuffer[ SEND_BUFFER_SIZE ] = {};
				int writeSlot = 0;
				while( !m_sendQueue.empty() && writeSlot < SEND_BUFFER_SIZE )
				{
					sendBuffer[ writeSlot++ ] = m_sendQueue.back();
					m_sendQueue.pop_back();
				}
				// Add While loop to add up to SEND_BUFFER_SIZE bytes of data from the queue to the buffer
				int numBytesToSend = writeSlot;
				// Note:result = bytes sent
				result = send( (SOCKET)m_connectionToServer, sendBuffer, numBytesToSend, 0 );
			}

			int recvBufferSize = SEND_BUFFER_SIZE; // default buffer length
			char recvBuffer[ SEND_BUFFER_SIZE ] = {};
			result = recv( (SOCKET)m_connectionToServer, recvBuffer, recvBufferSize, 0 );

			for( int charNum = result - 1; charNum >= 0; charNum-- )
			{
				m_recvQueue.push_front( recvBuffer[ charNum ] );
			}
			if( result > 0 && result < SEND_BUFFER_SIZE - 12 )
			{
				std::string remoteString = " remote=true";
				for( int charIndex = 0; charIndex < 12; charIndex++ )
				{
					m_recvQueue.push_back( remoteString[ charIndex ] );
				}
			}
			else if( result < 0 )
			{
				DebuggerPrintf( "recv failed: %d\n", WSAGetLastError() );
			}
			break;
	}
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::EndFrame()
{
	if( m_stopTimer && m_stopTimer->HasPeriodElapsed() )
	{
		if( m_netState == NET_STATE_SERVER_LISTENING )
		{
			StopServer();
			delete m_stopTimer;
			m_stopTimer = nullptr;
		}
		else if( m_netState == NET_STATE_CLIENT_CONNECTING || m_netState == NET_STATE_CLIENT_CONNECTED )
		{
			StopClient();
			delete m_stopTimer;
			m_stopTimer = nullptr;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::StartServer()
{
	// Create a server listen socket
	m_listenSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP );

	// Set listen socket to non-blocking
	unsigned long blockingMode = 1;
	ioctlsocket( (SOCKET)m_listenSocket, FIONBIO, &blockingMode );

	// Bind the server listen socket to an incoming port
	uint32_t myIPAddressU32 = INADDR_ANY;
	uint16_t myListenPortU16 = static_cast<unsigned short>( atoi( m_port.c_str() ) );
	sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_addr.S_un.S_addr = htonl( myIPAddressU32 );
	addr.sin_port = htons( myListenPortU16 );
	int result = bind( (SOCKET)m_listenSocket, (sockaddr*) &addr, static_cast<int>( sizeof( addr ) ) );
	if( result == SOCKET_ERROR )
	{
		result = WSAGetLastError();
		std::string errorString = Stringf( "Error: Something went wrong with the NetworkSystem Server Startup; bind returned error code: %d", result );
		ERROR_AND_DIE( errorString );
	}

	// Listen for new incoming connections on this socket
	listen( (SOCKET)m_listenSocket, SOMAXCONN );
	m_netState = NET_STATE_SERVER_LISTENING;
	g_engine->m_devConsole->AddLine( Rgba8::YELLOW, "Listening..." );
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::StartClient()
{
	// Create a client socket
	m_connectionToServer = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP );

	// Set client connect socket to non-blocking
	unsigned long blockingMode = 1;
	ioctlsocket( (SOCKET)m_connectionToServer, FIONBIO, &blockingMode );
	
	// Begin connecting to a server
	IN_ADDR inAddr;
	int result = inet_pton( AF_INET, m_remoteAddress.c_str(), &inAddr ); // server's IP
	if( result != 1 )
	{
		result = WSAGetLastError();
		std::string errorString = Stringf( "Error: Something went wrong with the NetworkSystem Client Startup; inet_pton returned error code: %d", result );
		ERROR_AND_DIE( errorString );
	}

	uint32_t serverIPAddressU32 = ntohl( inAddr.S_un.S_addr );
	uint16_t serverPortU16 = static_cast<unsigned short>( atoi( m_port.c_str() ) );
	sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_addr.S_un.S_addr = htonl( serverIPAddressU32 );
	addr.sin_port = htons( serverPortU16 );
	connect( (SOCKET)m_connectionToServer, (sockaddr*) (&addr), static_cast<int>( sizeof( addr ) ) );
	m_netState = NET_STATE_CLIENT_CONNECTING;
	g_engine->m_devConsole->AddLine( Rgba8::YELLOW, "Connecting..." );
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::StopServer()
{
	closesocket( (SOCKET)m_clientSocket );
	closesocket( (SOCKET)m_listenSocket );
	m_netState = NET_STATE_IDLE;
	if( m_clientSocket != SOCKET_ERROR && m_clientSocket != INVALID_SOCKET )	
	{
		g_engine->m_devConsole->AddLine( Rgba8::YELLOW, "Disconnected from Client" );
	}
	m_numClients = 0;
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::StopClient()
{
	closesocket( (SOCKET)m_connectionToServer );
	m_netState = NET_STATE_IDLE;
	if( m_connectionToServer != SOCKET_ERROR && m_connectionToServer != INVALID_SOCKET )
	{
		g_engine->m_devConsole->AddLine( Rgba8::YELLOW, "Disconnected from Server" );
	}
}

//-----------------------------------------------------------------------------------------------
bool NetworkSystem::Command_RemoteCmd( EventArgs& args )
{
	std::string commandToSend;
	std::string command = args.GetValue( "cmd", "" );

	if( command.empty() )
	{
		g_engine->m_devConsole->AddLine( DevConsole::ERRORS, "Error: No command found for RemoteCmd" );
		return true;
	}

	commandToSend.append( command );

	StringMap keyPairs = args.GetPairs();
	for( const auto& [key, value] : keyPairs )
	{
		if( key != "cmd" )
		{
			std::string keyValueToAdd = " " + key + "=" + value;
			commandToSend.append( keyValueToAdd );
		}
	}

	for( unsigned int charIndex = 0; charIndex < commandToSend.size(); charIndex++ )
	{
		g_engine->m_networkSys->m_sendQueue.push_front( commandToSend[ charIndex ] );
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
NetState NetworkSystem::GetNetState() const
{
	return m_netState;
}

//-----------------------------------------------------------------------------------------------
int NetworkSystem::GetNumClients() const
{
	return m_numClients;
}
