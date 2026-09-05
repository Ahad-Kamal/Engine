#include "Engine/Math/Quaternions.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/EulerAngles.hpp"


//-----------------------------------------------------------------------------------------------
Quaternion::Quaternion( float initialX, float initialY, float initialZ, float initialW )
	: x( initialX )
	, y( initialY )
	, z( initialZ )
	, w( initialW )
{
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
	return Quaternion();
}

//-----------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator-( Quaternion const& quaternionToAdd )
{
	return Quaternion();
}

//-----------------------------------------------------------------------------------------------
void Quaternion::operator-=( Quaternion const& quaternionToSubtract )
{
	
}

//-----------------------------------------------------------------------------------------------
void Quaternion::operator+=( Quaternion const& quaternionToSubtract )
{

}
