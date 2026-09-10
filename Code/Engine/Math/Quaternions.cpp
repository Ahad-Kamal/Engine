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
	return sqrtf( ( x*x ) + ( y*y ) + ( z*z ) + ( w*w ) );
}

//-----------------------------------------------------------------------------------------------
float Quaternion::GetLengthSquared() const
{
	return ( x*x ) + ( y*y ) + ( z*z ) + ( w*w );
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
	float Ix = 1.f - ( 2.f * y * y ) - ( 2.f * z * z );
	float Iy = ( 2.f * x * y ) + ( 2.f * w * z );
	float Iz = ( 2.f * x * z ) - ( 2.f * w * y );
	Vec3 IFwd = Vec3( Ix, Iy, Iz );

	return IFwd;
}

//-----------------------------------------------------------------------------------------------
void Quaternion::GetAsVectors_IFwd_JLeft_KUp( Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis ) const
{
	float Ix = 1.f - ( 2.f * y * y ) - ( 2.f * z * z );
	float Iy = ( 2.f * x * y ) + ( 2.f * w * z );
	float Iz = ( 2.f * x * z ) - ( 2.f * w * y );
	out_forwardIBasis = Vec3( Ix, Iy, Iz );

	float Jx = ( 2.f * x * y ) - ( 2.f * w * z );
	float Jy = 1.f - ( 2.f * x * x ) - ( 2.f * z * z );
	float Jz = ( 2.f * y * z ) + ( 2.f * w * x );
	out_leftJBasis = Vec3( Jx, Jy, Jz );

	float Kx = ( 2.f * x * z ) + ( 2.f * w * y );
	float Ky = ( 2.f * y * z ) - ( 2.f * w * x );
	float Kz = ( 1.f - ( 2.f * x * x ) - ( 2.f * y * y ) );
	out_upKBasis = Vec3( Kx, Ky, Kz );
}

//-----------------------------------------------------------------------------------------------
Mat44 Quaternion::GetAsMatrix_IFwd_JLeft_KUp() const
{
	float Ix = 1.f - ( 2.f * y * y ) - ( 2.f * z * z );
	float Iy = ( 2.f * x * y ) + ( 2.f * w * z );
	float Iz = ( 2.f * x * z ) - ( 2.f * w * y );
	Vec3 IFwd = Vec3( Ix, Iy, Iz );

	float Jx = ( 2.f * x * y ) - ( 2.f * w * z );
	float Jy = 1.f - ( 2.f * x * x ) - ( 2.f * z * z );
	float Jz = ( 2.f * y * z ) + ( 2.f * w * x );
	Vec3 JLeft = Vec3( Jx, Jy, Jz );

	float Kx = ( 2.f * x * z ) + ( 2.f * w * y );
	float Ky = ( 2.f * y * z ) - ( 2.f * w * x );
	float Kz = ( 1.f - ( 2.f * x * x ) - ( 2.f * y * y ) );
	Vec3 KUp = Vec3( Kx, Ky, Kz );

	return Mat44( IFwd, JLeft, KUp, Vec3() );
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
Quaternion const Quaternion::operator*( Quaternion const& quaternionToMult )
{
	float x2 = quaternionToMult.x;
	float y2 = quaternionToMult.y;
	float z2 = quaternionToMult.z;
	float w2 = quaternionToMult.w;

	float newZ = ( w * z2 ) + ( x * y2 ) - ( y * x2 ) + ( z * x2 );
	float newW = ( w * w2 ) - ( x * x2 ) - ( y * y2 ) - ( z * z2 );
	float newX = ( w * x2 ) + ( x * w2 ) + ( y * z2 ) - ( z * y2 );
	float newY = ( w * y2 ) - ( x * z2 ) + ( y * w2 ) + ( z * x2 );

	return Quaternion( newX, newY, newZ, newW );
}

//-----------------------------------------------------------------------------------------------
Quaternion const NInterpolate( Quaternion const& from, Quaternion to, float lerpFraction )
{
	float dotResult = DotProductQuat( from, to );

	if( dotResult < 0.f ) // This check is so that we always take the shortest path
	{
		to.x *= -1.f;
		to.y *= -1.f;
		to.z *= -1.f;
		to.w *= -1.f;
	}

	float xDisp = Interpolate( from.x, to.x, lerpFraction );
	float yDisp = Interpolate( from.y, to.y, lerpFraction );
	float zDisp = Interpolate( from.z, to.z, lerpFraction );
	float wDisp = Interpolate( from.w, to.w, lerpFraction );

	Quaternion result = Quaternion( xDisp, yDisp, zDisp, wDisp );
	result.Normalize();

	return result;
}