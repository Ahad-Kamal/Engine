#define WIN32_LEAN_AND_MEAN	
#include <windows.h>

#include "Engine/Input/InputSystem.hpp"
#include "Game/GameCommon.hpp"
#include "Game/App.hpp"

unsigned char const KEYCODE_F1 = VK_F1; 
unsigned char const KEYCODE_F2 = VK_F2;
unsigned char const KEYCODE_F3 = VK_F3;
unsigned char const KEYCODE_F4 = VK_F4;
unsigned char const KEYCODE_F5 = VK_F5;
unsigned char const KEYCODE_F6 = VK_F6;
unsigned char const KEYCODE_F7 = VK_F7;
unsigned char const KEYCODE_F8 = VK_F8; 
unsigned char const KEYCODE_F9 = VK_F9;
unsigned char const KEYCODE_F10 = VK_F10;
unsigned char const KEYCODE_F11= VK_F11;
unsigned char const KEYCODE_F12 = VK_F12;

void InputSystem::Startup()
{

}

void InputSystem::Shutdown()
{

}

void InputSystem::BeginFrame()
{
	UpdateFromKeyboard();
}

void InputSystem::EndFrame()
{
	for( int i = 0; i < 256; ++i )
		{
			m_wasPressedLastFrame[ i ] = m_keyStates[ i ];
		}
}

void InputSystem::HandleKeyPressed( unsigned char keyCode )
{
	if( !m_keyStates[ keyCode ] )
	{
		m_keyStates[ keyCode ] = true;
	}
}

void InputSystem::HandleKeyReleased( unsigned char keyCode )
{
	if( m_keyStates[ keyCode ] )
	{
		m_keyStates[ keyCode ] = false;
	}
}

bool InputSystem::isKeyDown( unsigned char keyCode ) const
{
	if( m_keyStates[ keyCode ] )
	{
		return true;
	}

	return false;
}

bool InputSystem::wasKeyJustPressed( unsigned char keyCode ) const
{
	if( m_keyStates[ keyCode ] == true && m_wasPressedLastFrame[ keyCode ] == false )
	{
		return true;
	}

	return false;
}

void InputSystem::UpdateFromKeyboard()
{
	// Function Input
	if( wasKeyJustPressed( KEYCODE_F1 ) )
	{
		if( !g_app->m_debugDraw )
		{
			g_app->m_debugDraw = true;
		}
		else
		{
			g_app->m_debugDraw = false;
		}
	}

	if( wasKeyJustPressed( KEYCODE_F8 ) )
	{
		g_app->RestartGame();
	}
}

