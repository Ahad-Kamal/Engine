#pragma once
#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/XboxController.hpp"


//-----------------------------------------------------------------------------------------------
extern unsigned char const KEYCODE_LEFT_MOUSE;
extern unsigned char const KEYCODE_RIGHT_MOUSE;
extern unsigned char const KEYCODE_UP_ARROW;
extern unsigned char const KEYCODE_LEFT_ARROW;
extern unsigned char const KEYCODE_DOWN_ARROW;
extern unsigned char const KEYCODE_RIGHT_ARROW;
extern unsigned char const KEYCODE_ESC;
extern unsigned char const KEYCODE_SPACE;
extern unsigned char const KEYCODE_ENTER;
extern unsigned char const KEYCODE_F1;
extern unsigned char const KEYCODE_F2;
extern unsigned char const KEYCODE_F3;
extern unsigned char const KEYCODE_F4;
extern unsigned char const KEYCODE_F5;
extern unsigned char const KEYCODE_F6;
extern unsigned char const KEYCODE_F7;
extern unsigned char const KEYCODE_F8;
extern unsigned char const KEYCODE_F9;
extern unsigned char const KEYCODE_F10;
extern unsigned char const KEYCODE_F11;
extern unsigned char const KEYCODE_F12;
extern unsigned char const KEYCODE_GRAVE_ACCENT;

constexpr int NUM_KEYCODES = 256;
constexpr int NUM_XBOX_CONTROLLERS = 4;

//-----------------------------------------------------------------------------------------------
struct InputConfig
{
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
class InputSystem
{
public:
	InputSystem( InputConfig const& config );
	~InputSystem();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void HandleKeyPressed( unsigned char keyCode );
	void HandleKeyReleased( unsigned char keyCode );
	bool IsKeyDown( unsigned char keyCode ) const;
	bool WasKeyJustPressed( unsigned char keyCode ) const;
	bool WasKeyJustReleased( unsigned char keyCode ) const;

public:
	KeyButtonState	m_keyStates[ NUM_KEYCODES ];
	XboxController	m_controllers[ NUM_XBOX_CONTROLLERS ] = { 0, 1, 2, 3 };

	InputConfig m_config;
};