#include "Engine/Math/EulerAngles.hpp";
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"

//-----------------------------------------------------------------------------------------------
EulerAngles::EulerAngles( float yawDegrees, float pitchDegrees, float rollDegrees )
{

}

//-----------------------------------------------------------------------------------------------
Vec3 EulerAngles::GetForwardDir_IFwd_JLeft_KUp() const
{
	return Vec3();
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::GetAsVectors_IFwd_JLeft_KUp( Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis ) const
{

}

//-----------------------------------------------------------------------------------------------
Mat44 EulerAngles::GetAsMatrix_IFwd_JLeft_KUp() const
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::operator+=( EulerAngles const& anglesToAdd )
{

}

//-----------------------------------------------------------------------------------------------
EulerAngles const Interpolate( EulerAngles const& from, EulerAngles const& to, float lerpFraction )
{
	return EulerAngles();
}