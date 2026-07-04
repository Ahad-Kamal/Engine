#include "Engine/Networking/NetworkSystem.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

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