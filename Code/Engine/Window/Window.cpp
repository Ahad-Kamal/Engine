#include "Engine/Window/Window.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/StringUtils.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "ThirdParty/DearImGui/imgui.h"


//-----------------------------------------------------------------------------------------------
Window::Window( WindowConfig const& config )
	: m_config( config )
{

}

//-----------------------------------------------------------------------------------------------
Window::~Window()
{

}

//-----------------------------------------------------------------------------------------------
void Window::Startup()
{
	CreateOSWindow();
}

//-----------------------------------------------------------------------------------------------
void Window::Shutdown()
{

}

//-----------------------------------------------------------------------------------------------
void Window::BeginFrame()
{
	// Process OS messages (keyboard/mouse button clicked, application lost/gained focus, etc.)
	RunMessagePump(); // calls our own WindowsMessageHandlingProcedure() function for us!
}

//-----------------------------------------------------------------------------------------------
void Window::EndFrame()
{

}

//-----------------------------------------------------------------------------------------------
Vec2 Window::GetNormalizedMouseUV() const
{
	HWND windowHandle = static_cast<HWND>( m_windowHandle );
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
void* Window::GetHwnd() const
{
	return m_windowHandle;
}

//-----------------------------------------------------------------------------------------------
void* Window::GetDeviceContext() const
{
	return m_displayDeviceContext;
}

//-----------------------------------------------------------------------------------------------
IntVec2 Window::GetClientDimensions()
{
	RECT desktopRect;
	GetClientRect( (HWND)m_windowHandle, &desktopRect );
	float desktopWidth = (float)( desktopRect.right - desktopRect.left );
	float desktopHeight = (float)( desktopRect.bottom - desktopRect.top );
	m_clientDimension = IntVec2( (int)desktopWidth, (int)desktopHeight );

	return m_clientDimension;
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

//-----------------------------------------------------------------------------------------------
// Handles Windows (Win32) messages/events; i.e. the OS is trying to tell us something happened.
// This function is called back by Windows whenever we tell it to (by calling DispatchMessage).
LRESULT CALLBACK WindowsMessageHandlingProcedure( HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam )
{
	if( ImGui_ImplWin32_WndProcHandler( windowHandle, wmMessageCode, wParam, lParam ) )
	{
		return true;
	}

	switch( wmMessageCode )
	{
		// App close requested via "X" button, or right-click "Close Window" on task bar, or "Close" from system menu, or Alt-F4
		case WM_CLOSE:
		{
			//g_app->m_isQuitting = true;
			//ERROR_AND_DIE( "X-out of the app is not currently supported" );
			FireEvent( "Quit" );
			return 0; // "Consumes" this message (tells Windows "okay, we handled it")
		}

		// Check if left mouse button is down
		case WM_LBUTTONDOWN: 
		{
			if( g_engine->m_input )
			{
				g_engine->m_input->HandleKeyPressed( KEYCODE_LEFT_MOUSE );
			}
			return 0;
		}
		
		// Check if left mouse button is up
		case WM_LBUTTONUP:
		{
			if( g_engine->m_input )
			{
				g_engine->m_input->HandleKeyReleased( KEYCODE_LEFT_MOUSE );
			}
			return 0;
		}

		// Check if right mouse button is down
		case WM_RBUTTONDOWN:
		{
			if( g_engine->m_input )
			{
				g_engine->m_input->HandleKeyPressed( KEYCODE_RIGHT_MOUSE );
			}
			return 0;
		}

		// Check if right mouse button is up
		case WM_RBUTTONUP:
		{
			if( g_engine->m_input )
			{
				g_engine->m_input->HandleKeyReleased( KEYCODE_RIGHT_MOUSE );
			}
			return 0;
		}

		// Check if middle mouse button is down
		case WM_MBUTTONDOWN:
		{
			if( g_engine->m_input )
			{
				g_engine->m_input->HandleKeyPressed( KEYCODE_MIDDLE_MOUSE );
			}
			return 0;
		}

		// Check if middle mouse button is up
		case WM_MBUTTONUP:
		{
			if( g_engine->m_input )
			{
				g_engine->m_input->HandleKeyReleased( KEYCODE_MIDDLE_MOUSE );
			}
		}
		
		// Mouse wheel scroll
		case WM_MOUSEWHEEL:
		{
			EventArgs args;
			int scrollDelta = GET_WHEEL_DELTA_WPARAM( wParam );
			int scrollValue = scrollDelta / WHEEL_DELTA;
			args.SetValue( "ScrollValue", Stringf( "%d", scrollValue ) );
			FireEvent( "MouseScrolled", args );

			return 0;
		}

		// Raw physical keyboard "key-was-just-depressed" event (case-insensitive, not translated)
		case WM_KEYDOWN:
		{
			EventArgs args;
			args.SetValue( "KeyCode", Stringf( "%d", (unsigned char) wParam ) );
			FireEvent( "KeyPressed", args );

			return 0;
		}

		// Raw physical keyboard "key-was-just-released" event (case-insensitive, not translated)
		case WM_KEYUP:
		{
			EventArgs args;
			args.SetValue( "KeyCode", Stringf( "%d", (unsigned char)wParam ) );
			FireEvent( "KeyReleased", args );

			return 0;
		}

		case WM_CHAR:
		{
			EventArgs args;
			args.SetValue( "KeyCode", Stringf( "%d", (unsigned char)wParam ) );
			FireEvent( "CharPressed", args );
		}
	}

	// Send back to Windows any unhandled/unconsumed messages we want other apps to see (e.g. play/pause in music apps, etc.)
	return DefWindowProc( windowHandle, wmMessageCode, wParam, lParam );
}

void Window::CreateOSWindow(  )
{
	HMODULE applicationInstanceHandle = ::GetModuleHandle( NULL );

	SetProcessDpiAwarenessContext( DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 );

	// Define a window style/class
	WNDCLASSEX windowClassDescription;
	memset( &windowClassDescription, 0, sizeof( windowClassDescription ) );
	windowClassDescription.cbSize = sizeof( windowClassDescription );
	windowClassDescription.style = CS_OWNDC; // Redraw on move, request own Display Context
	windowClassDescription.lpfnWndProc = static_cast<WNDPROC>( WindowsMessageHandlingProcedure ); // Register our Windows message-handling function
	windowClassDescription.hInstance = applicationInstanceHandle;
	windowClassDescription.hIcon = NULL;
	windowClassDescription.hCursor = NULL;
	windowClassDescription.lpszClassName = TEXT( "Simple Window Class" );
	RegisterClassEx( &windowClassDescription );

	// #SD1ToDo: Add support for fullscreen mode (requires different window style flags than windowed mode)
	DWORD windowStyleFlags;
	if( m_config.m_isFullscreen )
	{
		windowStyleFlags = WS_POPUP;
	}
	else
	{
		windowStyleFlags = WS_CAPTION | WS_BORDER | WS_SYSMENU | WS_OVERLAPPED;
	}
	DWORD const windowStyleExFlags = WS_EX_APPWINDOW;

	// Get desktop rect, dimensions, aspect
	RECT desktopRect;
	HWND windowHandle = GetDesktopWindow();
	GetClientRect( (HWND) windowHandle, &desktopRect );
	float desktopWidth = (float)( desktopRect.right - desktopRect.left );
	float desktopHeight = (float)( desktopRect.bottom - desktopRect.top );
	float desktopAspect = desktopWidth / desktopHeight;

	// Calculate maximum client size (as some % of desktop size)
	constexpr float maxClientFractionOfDesktop = 0.90f;

	float clientWidth = desktopWidth;
	float clientHeight = desktopHeight;
	if( !m_config.m_isFullscreen )
	{
		clientWidth *= maxClientFractionOfDesktop;
		clientHeight *= maxClientFractionOfDesktop;
	}

	if( m_config.m_clientAspect > desktopAspect && !m_config.m_isFullscreen )
	{
		// Client window has a wider aspect than desktop; shrink client height to match its width
		clientHeight = clientWidth / m_config.m_clientAspect;
	}
	else
	{
		// Client window has a taller aspect than desktop; shrink client width to match its height
		clientWidth = clientHeight * m_config.m_clientAspect;
	}

	// Calculate client rect bounds by centering the client area
	float clientMarginX = 0.5f * ( desktopWidth - clientWidth );
	float clientMarginY = 0.5f * ( desktopHeight - clientHeight );
	RECT clientRect;
	clientRect.left = (int)clientMarginX;
	clientRect.right = clientRect.left + (int)clientWidth;
	clientRect.top = (int)clientMarginY;
	clientRect.bottom = clientRect.top + (int)clientHeight;

	// Calculate the outer dimensions of the physical window, including frame et. al.
	RECT windowRect = clientRect;
	AdjustWindowRectEx( &windowRect, windowStyleFlags, FALSE, windowStyleExFlags );

	WCHAR windowTitle[ 1024 ];
	MultiByteToWideChar( GetACP(), 0, m_config.m_windowTitle.c_str(), -1, windowTitle, sizeof( windowTitle ) / sizeof( windowTitle[ 0 ] ) );
	HWND hWnd = CreateWindowEx(
		windowStyleExFlags,
		windowClassDescription.lpszClassName,
		windowTitle,
		windowStyleFlags,
		windowRect.left,
		windowRect.top,
		windowRect.right - windowRect.left,
		windowRect.bottom - windowRect.top,
		NULL,
		NULL,
		(HINSTANCE)applicationInstanceHandle,
		NULL );

	ShowWindow( hWnd, SW_SHOW );
	SetForegroundWindow( hWnd );
	SetFocus( hWnd );

	m_displayDeviceContext = GetDC( hWnd );
	m_windowHandle = hWnd;
	//m_clientDimension = IntVec2( static_cast<int>( clientWidth ), static_cast<int>( clientHeight ) );

	HCURSOR cursor = LoadCursor( NULL, IDC_ARROW );
	SetCursor( cursor );

}

void Window::RunMessagePump()
{
	MSG queuedMessage;
	for( ;; )
	{
		BOOL const wasMessagePresent = PeekMessage( &queuedMessage, NULL, 0, 0, PM_REMOVE );
		if( !wasMessagePresent )
		{
			break;
		}

		TranslateMessage( &queuedMessage );
		DispatchMessage( &queuedMessage ); // This tells Windows to call our "WindowsMessageHandlingProcedure" (a.k.a. "WinProc") function
	}
}
