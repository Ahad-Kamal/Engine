#include "Engine/Input/XboxController.hpp"

#define WIN32_LEAN_AND_MEAN	
#include <windows.h>
#include <Xinput.h>
#pragma comment( lib, "xinput" ) 

XboxController::XboxController()
{

}

XboxController::XboxController( int controllerID )
{
	m_id = controllerID;
}

XboxController::~XboxController()
{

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
	return false;
}

bool XboxController::WasButtonJustPressed( XboxButtonID buttonID ) const
{
	return false;
}

bool XboxController::WasButtonJustReleased( XboxButtonID buttonID ) const
{
	return false;
}

void XboxController::Update()
{

}

void XboxController::Reset()
{

}

void XboxController::UpdateJoystick( AnalogJoystick& outJoystick, short rawX, short rawY )
{

}

void XboxController::UpdateTrigger( float& outTriggerValue, unsigned char rawValue )
{

}

void XboxController::UpdateButton( XboxButtonID buttonID, unsigned short buttonFlags, unsigned short buttonFlag )
{

}

