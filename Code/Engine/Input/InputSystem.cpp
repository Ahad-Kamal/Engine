#include "Engine/Input/InputSystem.hpp"
#include "Game/GameCommon.hpp"
#include "Game/App.hpp"

void InputSystem::Startup()
{

}

void InputSystem::Shutdown()
{

}

void InputSystem::BeginFrame()
{
	CheckFunctionInput();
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

void InputSystem::CheckFunctionInput()
{
	if( wasKeyJustPressed( FUNCTION_KEY_1 ) )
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

	if( wasKeyJustPressed( FUNCTION_KEY_8 ) )
	{
		g_app->RestartGame();
	}
}

