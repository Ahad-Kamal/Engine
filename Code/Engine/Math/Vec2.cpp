#include <math.h>
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
Vec2::Vec2( Vec2 const& copy )
	: x( copy.x )
	, y( copy.y )
{
}


//-----------------------------------------------------------------------------------------------
Vec2::Vec2( float initialX, float initialY )
	: x( initialX )
	, y( initialY )
{
}

//-----------------------------------------------------------------------------------------------
Vec2::Vec2( IntVec2 const& copyFrom )
{
	x = static_cast<float>( copyFrom.x );
	y = static_cast<float>( copyFrom.y );
}

//-----------------------------------------------------------------------------------------------
Vec2::Vec2( int initialX, int initialY )
{
	x = static_cast<float>( initialX );
	y = static_cast<float>( initialY );
}

//-----------------------------------------------------------------------------------------------
Vec2::Vec2( Vec3 const& copyFrom )
	: x( copyFrom.x )
	, y( copyFrom.y )
{
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator + ( Vec2 const& vecToAdd ) const
{
	return Vec2( x + vecToAdd.x, y + vecToAdd.y );
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator-( Vec2 const& vecToSubtract ) const
{
	return Vec2( x - vecToSubtract.x, y - vecToSubtract.y );
}


//------------------------------------------------------------------------------------------------
Vec2 const Vec2::operator-() const
{
	return Vec2( x * -1 , y * -1 );
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator*( float uniformScale ) const
{
	return Vec2( x * uniformScale, y * uniformScale );
}


//------------------------------------------------------------------------------------------------
Vec2 const Vec2::operator*( Vec2 const& vecToMultiply ) const
{
	return Vec2( x * vecToMultiply.x, y * vecToMultiply.y );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::MakeFromPolarDegrees(float orientationDegrees, float length /* = 1.f */)
{
	float newX = length * CosDegrees(orientationDegrees);
	float newY = length * SinDegrees(orientationDegrees);
	
	return Vec2( newX, newY );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::MakeFromPolarRadians(float orientationRadians, float length /* = 1.f */)
{
	float newX = length * cosf(orientationRadians);
	float newY = length * sinf(orientationRadians);

	return Vec2( newX, newY );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::MakeFromText( char const* text )
{
	std::vector<std::string> splitText = SplitStringOnDelimiter( text, ',' );
	GUARANTEE_OR_DIE( splitText.size() == 2, "Error Vec2 SetFromText: invalid input" );

	char const* xValue = splitText[ 0 ].c_str();
	char const* yValue = splitText[ 1 ].c_str();
	float newX = static_cast<float>( atof( xValue ) );
	float newY = static_cast<float>( atof( yValue ) );

	return Vec2( newX, newY );
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetLength() const
{
	float length = sqrtf((x*x) + (y*y));
	return length;
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetLengthSquared() const
{
	float lengthSquared = (x * x) + (y * y);
	return lengthSquared;
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetOrientationDegrees() const
{
	float orientation = Atan2Degrees(y, x);
	return orientation;
}

//-----------------------------------------------------------------------------------------------
float Vec2::GetOrientationRadians() const
{
	float orientation = Atan2Degrees(y, x);
	return ConvertDegreesToRadians(orientation);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedBy90Degrees() const
{
	return Vec2(-y, x);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedByMinus90Degrees() const
{
	return Vec2(y, -x);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedByDegrees(float rotationDegrees) const
{
	float orientation = GetOrientationDegrees();
	float length = GetLength();

	orientation += rotationDegrees;

	float newX = length * CosDegrees(orientation);
	float newY = length * SinDegrees(orientation);
	
	return Vec2( newX, newY );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetRotatedByRadians(float rotationRadians) const
{
	float orientation = GetOrientationDegrees();
	float length = GetLength();

	orientation += ConvertRadiansToDegrees(rotationRadians);

	float newX = length * CosDegrees(orientation);
	float newY = length * SinDegrees(orientation);

	return Vec2( newX, newY );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetClamped(float maxLength) const
{
	float orientation = GetOrientationDegrees();
	float length = GetLength();

	if (length > maxLength)
	{
		length = maxLength;

		float newX = length * CosDegrees(orientation);
		float newY = length * SinDegrees(orientation);

		return Vec2( newX, newY );
	}
	
	return Vec2( x, y );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetNormalized() const
{
	float orientation = GetOrientationDegrees();
	float length = 1;

	float newX = length * CosDegrees(orientation);
	float newY = length * SinDegrees(orientation);

	return Vec2( newX, newY );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::GetReflected( Vec2 const& normalOfSurfaceToReflectOffOf ) const
{
	float projection = DotProduct2D( *this, normalOfSurfaceToReflectOffOf );

	Vec2 projectedVector = projection * normalOfSurfaceToReflectOffOf;

	Vec2 tangentialVector = *this - projectedVector;

	Vec2 reflectedVector = tangentialVector - projectedVector;

	return reflectedVector;
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetOrientationDegrees(float newOrientationDegrees)
{
	float orientation = newOrientationDegrees;
	float length = GetLength();

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetOrientationRadians(float newOrientationRadians)
{
	float orientation = ConvertRadiansToDegrees(newOrientationRadians);
	float length = GetLength();

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetPolarDegrees(float newOrientationDegrees, float newLength)
{
	float orientation = newOrientationDegrees;
	float length = newLength;

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetPolarRadians(float newOrientationRadians, float newLength)
{
	float orientation = ConvertRadiansToDegrees(newOrientationRadians);
	float length = newLength;

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
void Vec2::Rotate90Degrees()
{
	float temp = x;
	x = -y;
	y = temp;
}

//-----------------------------------------------------------------------------------------------
void Vec2::RotateMinus90Degrees()
{
	float temp = x;
	x = y;
	y = -temp;
}

//-----------------------------------------------------------------------------------------------
void Vec2::RotateDegrees(float rotationDegrees)
{
	float orientation = GetOrientationDegrees();
	float length = GetLength();

	orientation += rotationDegrees;

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
void Vec2::RotateRadians(float rotationRadians)
{
	float orientation = GetOrientationDegrees();
	float length = GetLength();

	orientation += ConvertRadiansToDegrees(rotationRadians);;

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetLength(float newLength)
{
	float orientation = GetOrientationDegrees();
	float length = newLength;

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
void Vec2::ClampLength(float maxLength)
{
	float orientation = GetOrientationDegrees();
	float length = GetLength();

	if (length > maxLength)
	{
		length = maxLength;

		x = length * CosDegrees(orientation);
		y = length * SinDegrees(orientation);
	}
}

//-----------------------------------------------------------------------------------------------
void Vec2::Normalize()
{
	float orientation = GetOrientationDegrees();
	float length = 1;

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
float Vec2::NormalizeAndGetPreviousLength()
{
	float orientation = GetOrientationDegrees();
	float length = 1;
	float prevLength = GetLength();

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);

	return prevLength;
}

//-----------------------------------------------------------------------------------------------
void Vec2::Reflect( Vec2 const& normalOfSurfaceToReflectOffOf )
{
	float projection = DotProduct2D( *this, normalOfSurfaceToReflectOffOf );

	Vec2 projectedVector = projection * normalOfSurfaceToReflectOffOf;

	Vec2 tangentialVector = *this - projectedVector;

	*this = tangentialVector - projectedVector;
}

//-----------------------------------------------------------------------------------------------
void Vec2::SetFromText( char const* text )
{
	std::vector<std::string> splitText = SplitStringOnDelimiter( text, ',' );
	GUARANTEE_OR_DIE( splitText.size() == 2, "Error Vec2 SetFromText: invalid input" );
	
	char const* xValue = splitText[ 0 ].c_str();
	char const* yValue = splitText[ 1 ].c_str();
	x = static_cast<float>( atof( xValue ) );
	y = static_cast<float>( atof( yValue ) );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator/( float inverseScale ) const
{
	float divisor = 1 / inverseScale;
	return Vec2( x * divisor, y * divisor );
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator+=( Vec2 const& vecToAdd )
{
	x += vecToAdd.x;
	y += vecToAdd.y;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator-=( Vec2 const& vecToSubtract )
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
}

//-----------------------------------------------------------------------------------------------
void Vec2::operator*=( Vec2 const& vecToMultiply )
{
	x *= vecToMultiply.x;
	y *= vecToMultiply.y;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator*=( const float uniformScale )
{
	x *= uniformScale;
	y *= uniformScale;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator/=( const float uniformDivisor )
{
	float divisor = 1 / uniformDivisor;
	x *= divisor;
	y *= divisor;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator=( Vec2 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}


//-----------------------------------------------------------------------------------------------
Vec2 const operator*( float uniformScale, Vec2 const& vecToScale )
{
	return Vec2( uniformScale * vecToScale.x, uniformScale * vecToScale.y );
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator==( Vec2 const& compare ) const
{
	return (x == compare.x && y == compare.y);
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator!=( Vec2 const& compare ) const
{
	return (x != compare.x || y != compare.y);
}

