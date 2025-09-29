#include "Engine/Input/AnalogJoystick.hpp"
#include "Engine/Math/Vec2.hpp"

Vec2 AnalogJoystick::GetPosition() const
{
	return Vec2();
}

float AnalogJoystick::GetMagnitude() const
{
	return 0.f;
}

float AnalogJoystick::GetOrientationDegrees() const
{
	return 0.f;
}

Vec2 AnalogJoystick::GetRawUncorrectedPosition() const
{
	return Vec2();
}

float AnalogJoystick::GetInnerDeadZoneFraction() const
{
	return 0.f;
}

float AnalogJoystick::GetOuterDeadZoneFraction() const
{
	return 0.f;
}

void AnalogJoystick::Reset()
{

}

void AnalogJoystick::SetDeadZoneThresholds( float normalizedInnerDeadzoneThreshold, float normalizedOuterDeadzoneThreshold )
{

}

void AnalogJoystick::UpdatePosition( float rawNormalizedX, float rawNormalizedY )
{

}

