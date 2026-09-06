#include "Engine/Math/Quaternions.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/MathUtils.hpp"
#include <cmath>


//-----------------------------------------------------------------------------------------------
Quaternion::Quaternion( float initialX, float initialY, float initialZ, float initialW )
	: x( initialX )
	, y( initialY )
	, z( initialZ )
	, w( initialW )
{
}

//-----------------------------------------------------------------------------------------------
float Quaternion::GetLength() const
{
	return sqrtf( ( x*x ) + ( y*y ) + ( z*z ) );
}

//-----------------------------------------------------------------------------------------------
float Quaternion::GetLengthSquared() const
{
	return ( x*x ) + ( y*y ) + ( z*z );
}

//-----------------------------------------------------------------------------------------------
void Quaternion::Normalize()
{
	float lengthSquared = GetLengthSquared();

	if( lengthSquared <= 0.f )
	{
		return;
	}

	float length = sqrtf( lengthSquared );
	x /= length;
	y /= length;
	z /= length;
	w /= length;
}

//-----------------------------------------------------------------------------------------------
Quaternion Quaternion::GetNormalized() const
{
	float lengthSquared = GetLengthSquared();

	if( lengthSquared <= 0.f )
	{
		return Quaternion();
	}

	float length = sqrtf( lengthSquared );
	float newX = x / length;
	float newY = y / length;
	float newZ = z / length;
	float newW = w / length;

	return Quaternion( newX, newY, newW, newZ );
}

//-----------------------------------------------------------------------------------------------
Vec3 Quaternion::GetForwardDir_IFwd_JLeft_KUp() const
{
	return Vec3();
}

//-----------------------------------------------------------------------------------------------
void Quaternion::GetAsVectors_IFwd_JLeft_KUp( Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis ) const
{
	
}

//-----------------------------------------------------------------------------------------------
Mat44 Quaternion::GetAsMatrix_IFwd_JLeft_KUp() const
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
EulerAngles Quaternion::GetAsEulerAngle_IFwd_JLeft_KUp() const
{
	// Normalize quaternion
	Quaternion qNorm = GetNormalized();
	float xNorm = qNorm.x;
	float yNorm = qNorm.y;
	float zNorm = qNorm.z;
	float wNorm = qNorm.w;

	// Roll
	float rollY = 2.f * ( ( wNorm * xNorm ) + ( yNorm * zNorm ) );
	float rollX = 1.f - ( 2.f * ( ( xNorm*xNorm ) + ( yNorm*yNorm ) ) );
	float roll = atan2f( rollY, rollX );

	// Pitch, pitch could end up greater than 1 or lower than -1 so we need to clamp it
	float asinInput = 2.f * ( ( wNorm * yNorm ) - ( xNorm * zNorm ) );
	asinInput = GetClamped( asinInput, -1.f, 1.f );
	float pitch = asinf( asinInput );

	// Yaw
	float yawY = 2.f * ( ( wNorm * zNorm ) + ( xNorm * yNorm ) );
	float yawX = 1.f - ( 2.f * ( ( yNorm*yNorm ) + ( zNorm*zNorm ) ) );
	float yaw = atan2f( yawY, yawX );

	// Convert to degrees
	float rollDegrees = ConvertRadiansToDegrees( roll );
	float pitchDegrees = ConvertRadiansToDegrees( pitch );
	float yawDegrees = ConvertRadiansToDegrees( yaw );

	return EulerAngles( yawDegrees, pitchDegrees, rollDegrees );
}

//-----------------------------------------------------------------------------------------------
void Quaternion::GetAsFloats( float* floatArray ) const
{
	floatArray[ 0 ] = x;
	floatArray[ 1 ] = y;
	floatArray[ 2 ] = z;
	floatArray[ 3 ] = w;
}

//-----------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator+( Quaternion const& quaternionToAdd )
{
	float newX = x + quaternionToAdd.x;
	float newY = y + quaternionToAdd.y;
	float newZ = z + quaternionToAdd.z;
	float newW = w + quaternionToAdd.w;

	return Quaternion( newX, newY, newZ, newW );
}

//-----------------------------------------------------------------------------------------------
void Quaternion::operator+=( Quaternion const& quaternionToAdd )
{
	x += quaternionToAdd.x;
	y += quaternionToAdd.y;
	z += quaternionToAdd.z;
	w += quaternionToAdd.w;
}

//-----------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator-( Quaternion const& quaternionToSubtract )
{
	float newX = x + quaternionToSubtract.x;
	float newY = y + quaternionToSubtract.y;
	float newZ = z + quaternionToSubtract.z;
	float newW = w + quaternionToSubtract.w;

	return Quaternion( newX, newY, newZ, newW );
}

//-----------------------------------------------------------------------------------------------
void Quaternion::operator-=( Quaternion const& quaternionToSubtract )
{
	x -= quaternionToSubtract.x;
	y -= quaternionToSubtract.y;
	z -= quaternionToSubtract.z;
	w -= quaternionToSubtract.w;
}

//-----------------------------------------------------------------------------------------------
Quaternion const Interpolate( Quaternion const& from, Quaternion const& to, float lerpFraction )
{
	return Quaternion();
}