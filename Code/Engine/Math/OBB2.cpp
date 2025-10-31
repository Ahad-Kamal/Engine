#include "Engine/Math/OBB2.hpp"

OBB2::OBB2( OBB2 const& copyFrom )
{
	m_center = copyFrom.m_center;
	m_iBasisNormal = copyFrom.m_iBasisNormal;
	m_halfDimensions = copyFrom.m_halfDimensions;
}

OBB2::OBB2( Vec2 const& center, Vec2 const& iBasis, Vec2 const& halfDimensions )
{
	m_center = center;
	m_iBasisNormal = iBasis;
	m_halfDimensions = halfDimensions;
}

void OBB2::GetCornerPoints( [[maybe_unused]] Vec2* outFourCornerWorldPositions )
{
	
}

Vec2 const OBB2::GetLocalPosFromWorldPos( [[maybe_unused]] Vec2 const& worldPos ) const
{
	return Vec2( 0.f, 0.f );
}

Vec2 const OBB2::GetWorldPosFromLocalPos( [[maybe_unused]] Vec2 const& localPos ) const
{
	return Vec2( 0.f, 0.f );
}

void OBB2::RotateAboutCenter( [[maybe_unused]] float rotationDeltaDegrees )
{

}

