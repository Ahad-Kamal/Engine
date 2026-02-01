#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
EulerAngles::EulerAngles( float yawDegrees, float pitchDegrees, float rollDegrees )
	:	m_yawDegrees( yawDegrees )
	,	m_pitchDegrees( pitchDegrees )
	,	m_rollDegrees( rollDegrees )
{
}

//-----------------------------------------------------------------------------------------------
Vec3 EulerAngles::GetForwardDir_IFwd_JLeft_KUp() const
{
	float Ix = CosDegrees( m_yawDegrees ) * CosDegrees( m_pitchDegrees );
	float Iy = SinDegrees( m_yawDegrees ) * CosDegrees( m_pitchDegrees );
	float Iz = -SinDegrees( m_pitchDegrees );

	return Vec3( Ix, Iy, Iz );
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::GetAsVectors_IFwd_JLeft_KUp( Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis ) const
{
	float Ix = CosDegrees( m_yawDegrees ) * CosDegrees( m_pitchDegrees );
	float Iy = SinDegrees( m_yawDegrees ) * CosDegrees( m_pitchDegrees );
	float Iz = -SinDegrees( m_pitchDegrees );
	out_forwardIBasis = Vec3( Ix, Iy, Iz );

	float Jx = ( CosDegrees( m_yawDegrees ) * SinDegrees( m_pitchDegrees ) * SinDegrees( m_rollDegrees ) ) - ( SinDegrees( m_yawDegrees ) * CosDegrees( m_rollDegrees ) );
	float Jy = ( SinDegrees( m_yawDegrees ) * SinDegrees( m_pitchDegrees ) * SinDegrees( m_rollDegrees ) ) + ( CosDegrees( m_yawDegrees ) * CosDegrees( m_rollDegrees ) );
	float Jz = CosDegrees( m_pitchDegrees ) * SinDegrees( m_rollDegrees );
	out_leftJBasis = Vec3( Jx, Jy, Jz );

	float Kx = ( CosDegrees( m_yawDegrees ) * SinDegrees( m_pitchDegrees ) * CosDegrees( m_rollDegrees ) ) + ( SinDegrees( m_yawDegrees ) * SinDegrees( m_rollDegrees ) );
	float Ky = ( SinDegrees( m_yawDegrees ) * SinDegrees( m_pitchDegrees ) * CosDegrees( m_rollDegrees ) ) - ( CosDegrees( m_yawDegrees ) * SinDegrees( m_rollDegrees ) );
	float Kz = CosDegrees( m_pitchDegrees ) * CosDegrees( m_rollDegrees );
	out_upKBasis = Vec3( Kx, Ky, Kz );
}

//-----------------------------------------------------------------------------------------------
Mat44 EulerAngles::GetAsMatrix_IFwd_JLeft_KUp() const
{
	float Ix = CosDegrees( m_yawDegrees ) * CosDegrees( m_pitchDegrees );
	float Iy = SinDegrees( m_yawDegrees ) * CosDegrees( m_pitchDegrees );
	float Iz = -SinDegrees( m_pitchDegrees );
	Vec3 IFwd = Vec3( Ix, Iy, Iz );

	float Jx = ( CosDegrees( m_yawDegrees ) * SinDegrees( m_pitchDegrees ) * SinDegrees( m_rollDegrees ) ) - ( SinDegrees( m_yawDegrees ) * CosDegrees( m_rollDegrees ) );
	float Jy = ( SinDegrees( m_yawDegrees ) * SinDegrees( m_pitchDegrees ) * SinDegrees( m_rollDegrees ) ) + ( CosDegrees( m_yawDegrees ) * CosDegrees( m_rollDegrees ) );
	float Jz = CosDegrees( m_pitchDegrees ) * SinDegrees( m_rollDegrees );
	Vec3 JLeft = Vec3( Jx, Jy, Jz );

	float Kx = ( CosDegrees( m_yawDegrees ) * SinDegrees( m_pitchDegrees ) * CosDegrees( m_rollDegrees ) ) + ( SinDegrees( m_yawDegrees ) * SinDegrees( m_rollDegrees ) );
	float Ky = ( SinDegrees( m_yawDegrees ) * SinDegrees( m_pitchDegrees ) * CosDegrees( m_rollDegrees ) ) - ( CosDegrees( m_yawDegrees ) * SinDegrees( m_rollDegrees ) );
	float Kz = CosDegrees( m_pitchDegrees ) * CosDegrees( m_rollDegrees );
	Vec3 Kup = Vec3( Kx, Ky, Kz );

	return Mat44( IFwd, JLeft, Kup, Vec3() );
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::operator+=( EulerAngles const& anglesToAdd )
{
	m_yawDegrees += anglesToAdd.m_yawDegrees;
	m_pitchDegrees += anglesToAdd.m_pitchDegrees;
	m_rollDegrees += anglesToAdd.m_rollDegrees;
}

//-----------------------------------------------------------------------------------------------
EulerAngles const Interpolate( EulerAngles const& from, EulerAngles const& to, float lerpFraction )
{
	float yawDisp = GetShortestAngularDispDegrees( from.m_yawDegrees, to.m_yawDegrees );
	float newYaw = Interpolate( from.m_yawDegrees, from.m_yawDegrees + yawDisp, lerpFraction );
	float newPitch = Interpolate( from.m_pitchDegrees, to.m_pitchDegrees, lerpFraction );
	float newRoll = Interpolate( from.m_rollDegrees, to.m_rollDegrees, lerpFraction );

	return EulerAngles( newYaw, newPitch, newRoll );
}