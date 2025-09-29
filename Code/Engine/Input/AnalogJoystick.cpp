#include "AnalogJoystick.hpp"
#include "Engine/Math/Vec2.hpp"

Vec2 AnalogJoystick::GetPosition() const
{
	return m_correctedPosition;
}

float AnalogJoystick::GetMagnitude() const
{
	float magnitude = m_correctedPosition.GetLength();
	return magnitude;
}

float AnalogJoystick::GetOrientationDegrees() const
{
	float orientation = m_correctedPosition.GetOrientationDegrees();
	return orientation;
}

Vec2 AnalogJoystick::GetRawUncorrectedPosition() const
{
	return m_rawPosition;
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

