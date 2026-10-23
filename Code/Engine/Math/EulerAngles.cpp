#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Quaternions.hpp"
#include "Engine/Math/MathUtils.hpp"
#include <cmath>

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
	float Cy = CosDegrees( m_yawDegrees );
	float Sy = SinDegrees( m_yawDegrees );

	float Cp = CosDegrees( m_pitchDegrees );
	float Sp = SinDegrees( m_pitchDegrees );

	float Cr = CosDegrees( m_rollDegrees );
	float Sr = SinDegrees( m_rollDegrees );

	float Ix = Cy * Cp;
	float Iy = Sy * Cp;
	float Iz = -Sp;
	out_forwardIBasis = Vec3( Ix, Iy, Iz );

	float Jx = ( Cy * Sp * Sr ) - ( Sy * Cr );
	float Jy = ( Sy * Sp * Sr ) + ( Cy * Cr );
	float Jz = Cp * Sr;
	out_leftJBasis = Vec3( Jx, Jy, Jz );

	float Kx = ( Cy * Sp * Cr ) + ( Sy * Sr );
	float Ky = ( Sy * Sp * Cr ) - ( Cy * Sr );
	float Kz = Cp * Cr;
	out_upKBasis = Vec3( Kx, Ky, Kz );
}

//-----------------------------------------------------------------------------------------------
Mat44 EulerAngles::GetAsMatrix_IFwd_JLeft_KUp() const
{
	float Cy = CosDegrees( m_yawDegrees );
	float Sy = SinDegrees( m_yawDegrees );

	float Cp = CosDegrees( m_pitchDegrees );
	float Sp = SinDegrees( m_pitchDegrees );

	float Cr = CosDegrees( m_rollDegrees );
	float Sr = SinDegrees( m_rollDegrees );

	float Ix = Cy * Cp;
	float Iy = Sy * Cp;
	float Iz = -Sp;
	Vec3 IFwd = Vec3( Ix, Iy, Iz );

	float Jx = ( Cy * Sp * Sr ) - ( Sy * Cr );
	float Jy = ( Sy * Sp * Sr ) + ( Cy * Cr );
	float Jz = Cp * Sr;
	Vec3 JLeft = Vec3( Jx, Jy, Jz );

	float Kx = ( Cy * Sp * Cr ) + ( Sy * Sr );
	float Ky = ( Sy * Sp * Cr ) - ( Cy * Sr );
	float Kz = Cp * Cr;
	Vec3 Kup = Vec3( Kx, Ky, Kz );

	return Mat44( IFwd, JLeft, Kup, Vec3() );
}

//-----------------------------------------------------------------------------------------------
Quaternion EulerAngles::GetAsQuaternion_IFwd_JLeft_KUp() const
{
	// Calculate half angles
	float cosYaw = CosDegrees( m_yawDegrees * 0.5f );
	float sinYaw = SinDegrees( m_yawDegrees * 0.5f );
	
	float cosPitch = CosDegrees( m_pitchDegrees * 0.5f );
	float sinPitch = SinDegrees( m_pitchDegrees * 0.5f );
	
	float cosRoll = CosDegrees( m_rollDegrees * 0.5f );
	float sinRoll = SinDegrees( m_rollDegrees * 0.5f );

	// Calculate quaternion components
	float x = ( cosYaw * cosPitch * sinRoll ) - ( sinYaw * sinPitch * cosRoll );
	float y = ( cosYaw * sinPitch * cosRoll ) + ( sinYaw * cosPitch * sinRoll );
	float z = ( sinYaw * cosPitch * cosRoll ) - ( cosYaw * sinPitch * sinRoll );
	float w = ( cosYaw * cosPitch * cosRoll ) + ( sinYaw * sinPitch * sinRoll );

	return Quaternion( x, y, z, w );
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::GetAsFloats( float* floatArray ) const
{
	floatArray[ 0 ] = m_rollDegrees;
	floatArray[ 1 ] = m_pitchDegrees;
	floatArray[ 2 ] = m_yawDegrees;
}

//-----------------------------------------------------------------------------------------------
EulerAngles const EulerAngles::operator+( EulerAngles const& anglesToAdd )
{
	float yaw = m_yawDegrees + anglesToAdd.m_yawDegrees;
	float pitch = m_pitchDegrees + anglesToAdd.m_pitchDegrees;
	float roll = m_rollDegrees + anglesToAdd.m_rollDegrees;

	return EulerAngles( yaw, pitch, roll );
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::operator+=( EulerAngles const& anglesToAdd )
{
	m_yawDegrees += anglesToAdd.m_yawDegrees;
	m_pitchDegrees += anglesToAdd.m_pitchDegrees;
	m_rollDegrees += anglesToAdd.m_rollDegrees;
}

//-----------------------------------------------------------------------------------------------
EulerAngles const EulerAngles::operator-( EulerAngles const& anglesToSubtract )
{
	float yaw = m_yawDegrees - anglesToSubtract.m_yawDegrees;
	float pitch = m_pitchDegrees - anglesToSubtract.m_pitchDegrees;
	float roll = m_rollDegrees - anglesToSubtract.m_rollDegrees;

	return EulerAngles( yaw, pitch, roll );
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::operator-=( EulerAngles const& anglesToSubtract )
{
	m_yawDegrees -= anglesToSubtract.m_yawDegrees;
	m_pitchDegrees -= anglesToSubtract.m_pitchDegrees;
	m_rollDegrees -= anglesToSubtract.m_rollDegrees;
}

//-----------------------------------------------------------------------------------------------
EulerAngles const EulerAngles::operator*( float uniformScale ) const
{
	float yaw = m_yawDegrees * uniformScale;
	float pitch = m_pitchDegrees * uniformScale;
	float roll = m_rollDegrees * uniformScale;

	return EulerAngles( yaw, pitch, roll );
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