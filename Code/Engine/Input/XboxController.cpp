#include "Engine/Input/XboxController.hpp"

#define WIN32_LEAN_AND_MEAN	
#include <windows.h>
#include <Xinput.h>
#pragma comment( lib, "xinput" ) 

XboxController::XboxController()
{

}

XboxController::~XboxController()
{

}

bool XboxController::IsConnected() const
{
	return false;
}

int XboxController::GetControllerID() const
{
	return 0;
}

AnalogJoystick const& XboxController::GetLeftStick() const
{
	return AnalogJoystick();
}

AnalogJoystick const& XboxController::GetRightStick() const
{
	return AnalogJoystick();
}

float XboxController::GetLeftTrigger() const
{
	return 0.f;
}

float XboxController::GetRightTrigger() const
{
	return 0.f;
}

KeyButtonState const& XboxController::GetButton( XboxButtonID buttonID ) const
{
	return KeyButtonState();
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

