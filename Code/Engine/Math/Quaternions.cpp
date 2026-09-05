#include "Engine/Math/Quaternions.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/EulerAngles.hpp"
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
void Quaternion::Normalize()
{
	float length = GetLength();
	x /= length;
	y /= length;
	z /= length;
	w /= length;
}

//-----------------------------------------------------------------------------------------------
Quaternion Quaternion::GetNormalized() const
{
	float length = GetLength();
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
	return EulerAngles();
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