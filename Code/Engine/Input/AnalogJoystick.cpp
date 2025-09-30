#include "Engine/Input/AnalogJoystick.hpp"
#include "Engine/Math/Vec2.hpp"
#include <Engine/Math/MathUtils.hpp>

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
	return m_innerDeadZoneFraction;
}

float AnalogJoystick::GetOuterDeadZoneFraction() const
{
	return m_outerDeadZoneFraction;
}

void AnalogJoystick::Reset()
{
	m_rawPosition = Vec2( 0.f, 0.f );
	m_correctedPosition = Vec2( 0.f, 0.f );
}

void AnalogJoystick::SetDeadZoneThresholds( float normalizedInnerDeadzoneThreshold, float normalizedOuterDeadzoneThreshold )
{
	m_innerDeadZoneFraction = normalizedInnerDeadzoneThreshold;
	m_outerDeadZoneFraction = normalizedOuterDeadzoneThreshold;
}

void AnalogJoystick::UpdatePosition( float rawNormalizedX, float rawNormalizedY )
{
	m_rawPosition = Vec2( rawNormalizedX, rawNormalizedY );

	float magnitude = m_rawPosition.GetLength();
	float orientation = m_rawPosition.GetOrientationDegrees();

	magnitude = RangeMapClamped( magnitude, m_innerDeadZoneFraction, m_outerDeadZoneFraction, 0.f, 1.f);
	
	m_correctedPosition = Vec2::MakeFromPolarDegrees( orientation, magnitude );
}

