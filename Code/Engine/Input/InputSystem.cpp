#define WIN32_LEAN_AND_MEAN	
#include <windows.h>
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/NamedStrings.hpp"


//-----------------------------------------------------------------------------------------------
unsigned char const KEYCODE_LEFT_MOUSE = VK_LBUTTON;
unsigned char const KEYCODE_RIGHT_MOUSE = VK_RBUTTON;
unsigned char const KEYCODE_MIDDLE_MOUSE = VK_MBUTTON;
unsigned char const KEYCODE_UP_ARROW = VK_UP;
unsigned char const KEYCODE_LEFT_ARROW = VK_LEFT;
unsigned char const KEYCODE_DOWN_ARROW = VK_DOWN;
unsigned char const KEYCODE_RIGHT_ARROW = VK_RIGHT;
unsigned char const KEYCODE_ESC = VK_ESCAPE;
unsigned char const KEYCODE_SPACE = VK_SPACE;
unsigned char const KEYCODE_SHIFT = VK_SHIFT;
unsigned char const KEYCODE_ENTER = VK_RETURN;
unsigned char const KEYCODE_BACKSPACE = VK_BACK;
unsigned char const KEYCODE_INSERT = VK_INSERT;
unsigned char const KEYCODE_DELETE = VK_DELETE;
unsigned char const KEYCODE_CTRL = VK_CONTROL;
unsigned char const KEYCODE_HOME = VK_HOME;
unsigned char const KEYCODE_END = VK_END;
unsigned char const KEYCODE_SEMICOLON = VK_OEM_1;
unsigned char const KEYCODE_FWD_SLASH = VK_OEM_2;
unsigned char const KEYCODE_GRAVE_ACCENT = VK_OEM_3;
unsigned char const KEYCODE_LEFT_BRACE = VK_OEM_4;
unsigned char const KEYCODE_BACK_SLASH = VK_OEM_5;
unsigned char const KEYCODE_RIGHT_BRACE = VK_OEM_6;
unsigned char const KEYCODE_APOSTROPHE = VK_OEM_7;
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
unsigned char const KEYCODE_F11 = VK_F11;
unsigned char const KEYCODE_F12 = VK_F12;

//-----------------------------------------------------------------------------------------------
InputSystem::InputSystem( InputConfig const& config )
	: m_config( config )
{

}

//-----------------------------------------------------------------------------------------------
InputSystem::~InputSystem()
{

}

//-----------------------------------------------------------------------------------------------
void InputSystem::Startup()
{
	g_engine->m_eventSys->SubscribeEventCallbackFunction( "KeyPressed", Event_KeyPressed );
	g_engine->m_eventSys->SubscribeEventCallbackFunction( "KeyReleased", Event_KeyReleased );
}

//-----------------------------------------------------------------------------------------------
void InputSystem::Shutdown()
{

}

//-----------------------------------------------------------------------------------------------
void InputSystem::BeginFrame()
{
	/*for( int controllerIndex = 0; controllerIndex < NUM_XBOX_CONTROLLERS; controllerIndex++ )
	{
		m_controllers[ controllerIndex ].RefreshStatus();
	}*/
	m_controllers[ 0 ].BeginFrame();

	CURSORINFO cursorInfo = {};
	cursorInfo.cbSize = sizeof( CURSORINFO );
	GetCursorInfo( &cursorInfo );

	if( m_cursorState.m_cursorMode == CursorMode::POINTER )
	{
		while( ShowCursor( TRUE ) < 0 ) {}
	}
	else if( m_cursorState.m_cursorMode == CursorMode::FPS )
	{
		while( ShowCursor( FALSE ) >= 0 ) {}
	}

	IntVec2 prevCursorPosition = GetCursorClientPosition();
	POINT cursorCoords;
	GetCursorPos( &cursorCoords );
	IntVec2 currentCursorPosition = IntVec2( cursorCoords.x, cursorCoords.y );

	if( m_cursorState.m_cursorMode == CursorMode::FPS )
	{
		m_cursorState.m_cursorClientDelta = prevCursorPosition - currentCursorPosition;
		IntVec2 centerScreen = g_engine->m_window->GetClientDimensions() * 0.5f;
		SetCursorPos( centerScreen.x, centerScreen.y );
	}
	else if( m_cursorState.m_cursorMode == CursorMode::POINTER )
	{
		m_cursorState.m_cursorClientDelta = IntVec2();
	}

	if( !IsWindowActive() )
	{
		m_cursorState.m_cursorClientDelta = IntVec2();
	}

	m_cursorState.m_cursorClientPosition = currentCursorPosition;
}

//-----------------------------------------------------------------------------------------------
void InputSystem::EndFrame()
{
	for( int i = 0; i < NUM_KEYCODES; i++ )
	{
		m_keyStates[ i ].m_wasPressedLastFrame = m_keyStates[ i ].m_isPressed;
	}

	m_controllers[ 0 ].EndFrame();
}

//-----------------------------------------------------------------------------------------------
void InputSystem::HandleKeyPressed( unsigned char keyCode )
{
	if( !m_keyStates[ keyCode ].m_isPressed )
	{
		m_keyStates[ keyCode ].m_isPressed = true;
	}
}

//-----------------------------------------------------------------------------------------------
void InputSystem::HandleKeyReleased( unsigned char keyCode )
{
	if( m_keyStates[ keyCode ].m_isPressed )
	{
		m_keyStates[ keyCode ].m_isPressed = false;
	}
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::IsKeyDown( unsigned char keyCode ) const
{
	if( m_keyStates[ keyCode ].m_isPressed )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::WasKeyJustPressed( unsigned char keyCode ) const
{
	if( m_keyStates[ keyCode ].m_isPressed == true && m_keyStates[ keyCode ].m_wasPressedLastFrame == false )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::WasKeyJustReleased( unsigned char keyCode ) const
{
	if( m_keyStates[ keyCode ].m_isPressed == false && m_keyStates[ keyCode ].m_wasPressedLastFrame == true )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::Event_KeyPressed( EventArgs& args )
{
	if( !g_engine->m_input->m_config.m_isEnabled )
	{
		return false;
	}

	unsigned char keyCode = (unsigned char) args.GetValue( "KeyCode", -1 );
	g_engine->m_input->HandleKeyPressed( keyCode );
	return true;
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::Event_KeyReleased( EventArgs& args )
{
	if( !g_engine->m_input->m_config.m_isEnabled )
	{
		return false;
	}

	unsigned char keyCode = (unsigned char)args.GetValue( "KeyCode", -1 );
	g_engine->m_input->HandleKeyReleased( keyCode );
	return true;
}

//-----------------------------------------------------------------------------------------------
void InputSystem::SetCursorMode( CursorMode cursorMode )
{
	m_cursorState.m_cursorMode = cursorMode;
}

//-----------------------------------------------------------------------------------------------
IntVec2 InputSystem::GetCursorClientDelta() const
{
	return m_cursorState.m_cursorClientDelta;
}

//-----------------------------------------------------------------------------------------------
IntVec2 InputSystem::GetCursorClientPosition() const
{
	return m_cursorState.m_cursorClientPosition;
}

//-----------------------------------------------------------------------------------------------
Vec2 InputSystem::GetCursorNormalizedPosition() const
{
	HWND windowHandle = static_cast<HWND>( g_engine->m_window->GetHwnd() );
	POINT cursorCoords;
	RECT clientRect;
	::GetCursorPos( &cursorCoords );
	::ScreenToClient( windowHandle, &cursorCoords );
	::GetClientRect( windowHandle, &clientRect );
	float cursorX = static_cast<float>( cursorCoords.x ) / static_cast<float>( clientRect.right );
	float cursorY = static_cast<float>( cursorCoords.y ) / static_cast<float>( clientRect.bottom );
	return Vec2( cursorX, 1.f - cursorY );
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::IsWindowActive()
{
	if( GetActiveWindow() == g_engine->m_window->GetHwnd() )
	{
		return true;
	}

	return false;
}

