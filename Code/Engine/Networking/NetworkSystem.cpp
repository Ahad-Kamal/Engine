#include "Engine/Networking/NetworkSystem.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <WinSock2.h>
#include <WS2TCPIP.h>
#pragma comment(lib, "Ws2_32.lib")


//-----------------------------------------------------------------------------------------------
SOCKET m_listenSocket;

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
	WSADATA data;
	int errorCode = WSAStartup( MAKEWORD( 2,2 ), &data );

	if( errorCode != 0 )
	{
		std::string errorString = Stringf( "Error: Something went wrong with the NetworkSystem startup; WSAStartup returned error code: %d", errorCode );
		ERROR_AND_DIE( errorString );
	}
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::Shutdown()
{
	int errorCode = WSACleanup();

	if( errorCode == SOCKET_ERROR )
	{
		errorCode = WSAGetLastError();
		std::string errorString = Stringf( "Error: Something went wrong with the NetworkSystem shutdown; WSACleanup returned error code: %d", errorCode );
		ERROR_AND_DIE( errorString );
	}
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::BeginFrame()
{

}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::EndFrame()
{

}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::StartServer()
{
	// Create a server listen socket
	m_listenSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP );

	// Set listen socket to non-blocking
	unsigned long blockingMode = 1;
	ioctlsocket( m_listenSocket, FIONBIO, &blockingMode );

	// Bind the server listen socket to an incoming port
	uint32_t myIPAddressU32 = INADDR_ANY;
	uint16_t myListenPortU16 = static_cast<unsigned short>( atoi( "3100" ) );
	sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_addr.S_un.S_addr = htonl( myIPAddressU32 );
	addr.sin_port = htons( myListenPortU16 );
	int result = bind( m_listenSocket, (sockaddr*) &addr, static_cast<int>( sizeof( addr ) ) );
	if( result == SOCKET_ERROR )
	{
		result = WSAGetLastError();
		std::string errorString = Stringf( "Error: Something went wrong with the NetworkSystem Server Startup; bind returned error code: %d", result );
		ERROR_AND_DIE( errorString );
	}

	// Listen for new incoming connections on this socket
	listen( m_listenSocket, SOMAXCONN );
}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::StartClient()
{

}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::StopServer()
{

}

//-----------------------------------------------------------------------------------------------
void NetworkSystem::StopClient()
{

}