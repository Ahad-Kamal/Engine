#include <math.h>
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec3.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
Vec3::Vec3( Vec3 const& copy )
	: x( copy.x )
	, y( copy.y )
	, z( copy.z )
{
}


//-----------------------------------------------------------------------------------------------
Vec3::Vec3( float initialX, float initialY, float initialZ )
	: x( initialX )
	, y( initialY )
	, z( initialZ )
{
}

//-----------------------------------------------------------------------------------------------
Vec3::Vec3( Vec2 const& vec2CopyFrom, float initialZ /*= 0.f */ )
	: z( initialZ )
{
	x = vec2CopyFrom.x;
	y = vec2CopyFrom.y;
}

//-----------------------------------------------------------------------------------------------
Vec3::Vec3( IntVec3 const& copyFrom )
	: x( (float)copyFrom.x )
	, y( (float)copyFrom.y )
	, z( (float)copyFrom.z )
{
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::MakeFromPolarDegrees( float pitchDegrees, float yawDegrees, float length /*= 1.f */ )
{
	float newX = length * CosDegrees( yawDegrees ) * CosDegrees( pitchDegrees );
	float newY = length * SinDegrees( yawDegrees ) * CosDegrees( pitchDegrees );
	float newZ = length * -SinDegrees( pitchDegrees );

	return Vec3( newX, newY, newZ );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::MakeFromText( char const* text )
{
	std::vector<std::string> splitText = SplitStringOnDelimiter( text, ',' );
	GUARANTEE_OR_DIE( splitText.size() == 3, "Error Vec3 SetFromText: invalid input" );

	char const* xValue = splitText[ 0 ].c_str();
	char const* yValue = splitText[ 1 ].c_str();
	char const* zValue = splitText[ 2 ].c_str();
	float newX = static_cast<float>( atof( xValue ) );
	float newY = static_cast<float>( atof( yValue ) );
	float newZ = static_cast<float>( atof( zValue ) );

	return Vec3( newX, newY, newZ );
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLength() const
{
	float length = sqrtf((x*x) + (y*y) + (z*z));
	return length;
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLengthXY() const
{
	float length = sqrtf((x * x) + (y * y));
	return length;
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLengthSquared() const
{
	float length = (x * x) + (y * y) + (z * z);
	return length;
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetLengthXYSquared() const
{
	float lengthSquared = (x * x) + (y * y);
	return lengthSquared;
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetOrientationAboutZDegrees() const
{
	float orientation = Atan2Degrees(y, x);
	return orientation;
}

//-----------------------------------------------------------------------------------------------
float Vec3::GetOrientationAboutZRadians() const
{
	float orientation = Atan2Degrees(y, x);
	return ConvertDegreesToRadians(orientation);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetRotated90DegreesAboutZ() const
{
	return Vec3( -y, x, z );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetRotatedMinus90DegreesAboutZ() const
{
	return Vec3( y, -x, z );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetRotatedAboutZDegrees(float rotationDegreesAboutZ) const
{
	float orientation = GetOrientationAboutZDegrees();
	float length = GetLengthXY();

	orientation += rotationDegreesAboutZ;

	float newX = length * CosDegrees(orientation);
	float newY = length * SinDegrees(orientation);

	return Vec3( newX, newY, z );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetRotatedAboutZRadians(float rotationRadiansAboutZ) const
{
	float orientation = GetOrientationAboutZDegrees();
	float length = GetLengthXY();

	orientation += ConvertRadiansToDegrees(rotationRadiansAboutZ);

	float newX = length * CosDegrees(orientation);
	float newY = length * SinDegrees(orientation);

	return Vec3( newX, newY, z );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetClampledToMaxLength(float maxLength) const
{
	float orientation = GetOrientationAboutZDegrees();
	float length = GetLength();

	if (length > maxLength)
	{
		length = maxLength;

		float newX = length * CosDegrees(orientation);
		float newY = length * SinDegrees(orientation);

		return Vec3( newX, newY, z );
	}
	else
	{
		return Vec3( x, y, z );
	}
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::GetNormalized() const
{
	float length = GetLength();
	
	if( length == 0.f )
	{
		return Vec3();
	}

	return Vec3( x / length, y / length, z / length );
}

//-----------------------------------------------------------------------------------------------
void Vec3::RotateZDegrees(float rotationDegreesAboutZ)
{
	float orientation = GetOrientationAboutZDegrees();
	float length = GetLengthXY();

	orientation += rotationDegreesAboutZ;

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
void Vec3::RotateZRadians(float rotationRadiansAboutZ)
{
	float orientation = GetOrientationAboutZDegrees();
	float length = GetLengthXY();

	orientation += ConvertRadiansToDegrees(rotationRadiansAboutZ);

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

//-----------------------------------------------------------------------------------------------
void Vec3::Normalize()
{
	float length = GetLength();

	if( length == 0.f )
	{
		x = 0.f;
		y = 0.f;
		z = 0.f;
		return;
	}

	x /= length;
	y /= length;
	z /= length;
}

//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator + ( Vec3 const& vecToAdd ) const
{
	return Vec3( x + vecToAdd.x, y + vecToAdd.y, z + vecToAdd.z );
}


//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator-( Vec3 const& vecToSubtract ) const
{
	return Vec3( x - vecToSubtract.x, y - vecToSubtract.y, z - vecToSubtract.z );
}


//------------------------------------------------------------------------------------------------
Vec3 const Vec3::operator-() const
{
	return Vec3( x * -1 , y * -1, z * -1 );
}


//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator*( float uniformScale ) const
{
	return Vec3( x * uniformScale, y * uniformScale, z * uniformScale );
}


//------------------------------------------------------------------------------------------------
Vec3 const Vec3::operator*( Vec3 const& vecToMultiply ) const
{
	return Vec3( x * vecToMultiply.x, y * vecToMultiply.y, z * vecToMultiply.z );
}


//-----------------------------------------------------------------------------------------------
Vec3 const Vec3::operator/( float inverseScale ) const
{
	float divisor = 1 / inverseScale;
	return Vec3( x * divisor, y * divisor, z * divisor );
}


//-----------------------------------------------------------------------------------------------
void Vec3::operator+=( Vec3 const& vecToAdd )
{
	x += vecToAdd.x;
	y += vecToAdd.y;
	z += vecToAdd.z;
}


//-----------------------------------------------------------------------------------------------
void Vec3::operator-=( Vec3 const& vecToSubtract )
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
	z -= vecToSubtract.z;
}


//-----------------------------------------------------------------------------------------------
void Vec3::operator*=( const float uniformScale )
{
	x *= uniformScale;
	y *= uniformScale;
	z *= uniformScale;
}


//-----------------------------------------------------------------------------------------------
void Vec3::operator/=( const float uniformDivisor )
{
	float divisor = 1 / uniformDivisor;
	x *= divisor;
	y *= divisor;
	z *= divisor;
}


//-----------------------------------------------------------------------------------------------
void Vec3::operator=( Vec3 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
}


//-----------------------------------------------------------------------------------------------
Vec3 const operator*( float uniformScale, Vec3 const& vecToScale )
{
	return Vec3( uniformScale * vecToScale.x, uniformScale * vecToScale.y, uniformScale * vecToScale.z );
}


//-----------------------------------------------------------------------------------------------
bool Vec3::operator==( Vec3 const& compare ) const
{
	return (x == compare.x && y == compare.y && z == compare.z );
}


//-----------------------------------------------------------------------------------------------
bool Vec3::operator!=( Vec3 const& compare ) const
{
	return (x != compare.x || y != compare.y || z != compare.z );
}