#include "Engine/Input/XboxController.hpp"
#include "Engine/Math/MathUtils.hpp"

#define WIN32_LEAN_AND_MEAN	
#include <windows.h>
#include <Xinput.h>
#pragma comment( lib, "xinput" ) 


XboxController::XboxController( int controllerID )
{
	m_id = controllerID;

	float innerDeadZoneNormalized = RangeMap( INNER_DEAD_ZONE, -32768.f, 32767.f, -1.f, 1.f );
	float outerDeadZoneNormalized = RangeMap( OUTER_DEAD_ZONE, -32768.f, 32767.f, -1.f, 1.f );

	m_leftStick.SetDeadZoneThresholds( innerDeadZoneNormalized, outerDeadZoneNormalized );
	m_rightStick.SetDeadZoneThresholds( innerDeadZoneNormalized, outerDeadZoneNormalized );
}

XboxController::~XboxController()
{

}

void XboxController::BeginFrame()
{
	RefreshStatus();
}

void XboxController::EndFrame()
{
	for( int buttonIndex = 0; buttonIndex < static_cast<int>( XboxButtonID::NUM_BUTTONS ); buttonIndex++ )
	{
		m_buttons[ buttonIndex ].m_wasPressedLastFrame = m_buttons[ buttonIndex ].m_isPressed;
	}
}

bool XboxController::IsConnected() const
{
	return m_isConnected;
}

int XboxController::GetControllerID() const
{
	return m_id;
}

AnalogJoystick const& XboxController::GetLeftStick() const
{
	return m_leftStick;
}

AnalogJoystick const& XboxController::GetRightStick() const
{
	return m_rightStick;
}

float XboxController::GetLeftTrigger() const
{
	return m_leftTrigger;
}

float XboxController::GetRightTrigger() const
{
	return m_rightTrigger;
}

KeyButtonState const& XboxController::GetButton( XboxButtonID buttonID ) const
{
	return m_buttons[ static_cast<int>(buttonID) ];
}

bool XboxController::IsButtonDown( XboxButtonID buttonID ) const
{
	return m_buttons[ static_cast<int>(buttonID) ].m_isPressed;
}

bool XboxController::WasButtonJustPressed( XboxButtonID buttonID ) const
{
	return ( m_buttons[ static_cast<int>(buttonID) ].m_isPressed && !m_buttons[ static_cast<int>(buttonID) ].m_wasPressedLastFrame);
}

bool XboxController::WasButtonJustReleased( XboxButtonID buttonID ) const
{
	return ( !m_buttons[ static_cast<int>(buttonID) ].m_isPressed && m_buttons[ static_cast<int>(buttonID) ].m_wasPressedLastFrame);;
}

void XboxController::RefreshStatus()
{
	XINPUT_STATE xboxControllerState = {};
	DWORD result = XInputGetState( m_id, &xboxControllerState );
	if( result == ERROR_SUCCESS )
	{
		m_isConnected = true;

		// Update D Pad
		UpdateButton( XboxButtonID::D_PAD_UP, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_UP);
		UpdateButton( XboxButtonID::D_PAD_DOWN, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_DOWN );
		UpdateButton( XboxButtonID::D_PAD_LEFT, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_LEFT );
		UpdateButton( XboxButtonID::D_PAD_RIGHT, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_RIGHT );

		// Update Start and Select
		UpdateButton( XboxButtonID::START, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_START );
		UpdateButton( XboxButtonID::SELECT, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_BACK );

		// Update Stick Press
		UpdateButton( XboxButtonID::LEFT_STICK_PRESS, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_LEFT_THUMB );
		UpdateButton( XboxButtonID::RIGHT_STICK_PRESS, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_THUMB );

		// Update Bumpers
		UpdateButton( XboxButtonID::LEFT_BUMPER, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_LEFT_SHOULDER );
		UpdateButton( XboxButtonID::RIGHT_BUMPER, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_SHOULDER );

		// Update Buttons
		UpdateButton( XboxButtonID::A, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_A ) ;
		UpdateButton( XboxButtonID::B, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_B );
		UpdateButton( XboxButtonID::X, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_X );
		UpdateButton( XboxButtonID::Y, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_Y );

		// Update Triggers
		UpdateTrigger( m_leftTrigger, xboxControllerState.Gamepad.bLeftTrigger );
		UpdateTrigger( m_rightTrigger, xboxControllerState.Gamepad.bRightTrigger );

		// Update Joysticks
		UpdateJoystick( m_leftStick, xboxControllerState.Gamepad.sThumbLX, xboxControllerState.Gamepad.sThumbLY );
		UpdateJoystick( m_rightStick, xboxControllerState.Gamepad.sThumbRX, xboxControllerState.Gamepad.sThumbRY );
	}
	else
	{
		m_isConnected = false;
		RefreshStatus();
	}
}

void XboxController::ResetStatus()
{
	// Reset Buttons
	for( int buttonIndex = 0; buttonIndex < static_cast<int>( XboxButtonID::NUM_BUTTONS ); buttonIndex++ )
	{
		m_buttons[ buttonIndex ].m_isPressed = false;
	}

	// Reset Triggers
	m_leftTrigger = 0.f;
	m_rightTrigger = 0.f;

	// Reset Joysticks
	m_leftStick.Reset();
	m_rightStick.Reset();
}

void XboxController::UpdateJoystick( AnalogJoystick& outJoystick, short rawX, short rawY )
{
	float rawNormalizedX = RangeMapClamped( static_cast<float>( rawX ), -32768.f, 32767.f, -1.f, 1.f );
	float rawNormalizedY = RangeMapClamped( static_cast<float>( rawY ), -32768.f, 32767.f, -1.f, 1.f );
	
	outJoystick.UpdatePosition( rawNormalizedX, rawNormalizedY );
}

void XboxController::UpdateTrigger( float& outTriggerValue, unsigned char rawValue )
{
	float normalizedValue = static_cast<float>( rawValue );
	outTriggerValue = RangeMapClamped( normalizedValue, 0.f, 255.f, 0.f, 1.f );
}

void XboxController::UpdateButton( XboxButtonID buttonID, unsigned short buttonFlags, unsigned short buttonFlag )
{
	if( ( buttonFlags & buttonFlag ) == buttonFlag )
	{
		m_buttons[ static_cast<int>( buttonID ) ].m_isPressed = true;
	}
	else
	{
		m_buttons[ static_cast<int>( buttonID ) ].m_isPressed = false;
	}
}

