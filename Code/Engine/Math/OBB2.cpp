#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/MathUtils.hpp"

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

void OBB2::GetCornerPoints( Vec2* outFourCornerWorldPositions ) const // Counter Clockwise From Top Right
{
	Vec2 jBasisNormal = m_iBasisNormal.GetRotatedBy90Degrees();
	
	Vec2 iStep = m_iBasisNormal * m_halfDimensions.x;
	Vec2 jStep = jBasisNormal * m_halfDimensions.y;

	// Top Right Point
	outFourCornerWorldPositions[ 0 ] = m_center + iStep + jStep;

	// Top Left Point
	outFourCornerWorldPositions[ 1 ] = m_center - iStep + jStep;

	// Bottom Left Point
	outFourCornerWorldPositions[ 2 ] = m_center - iStep - jStep;

	// Bottom Right Point
	outFourCornerWorldPositions[ 3 ] = m_center + iStep - jStep;
}

Vec2 const OBB2::GetLocalPosFromWorldPos( [[maybe_unused]] Vec2 const& worldPos ) const
{
	Vec2 centerToPoint = worldPos - m_center;
	Vec2 jBasisNormal = m_iBasisNormal.GetRotatedBy90Degrees();
	float iPos = DotProduct2D( centerToPoint, m_iBasisNormal );
	float jPos = DotProduct2D( centerToPoint, jBasisNormal );
	return Vec2( iPos, jPos );
}

Vec2 const OBB2::GetWorldPosFromLocalPos( [[maybe_unused]] Vec2 const& localPos ) const
{
	Vec2 jBasisNormal = m_iBasisNormal.GetRotatedBy90Degrees();
	return m_center + ( localPos.x * m_iBasisNormal ) + ( localPos.y * jBasisNormal );	
}

void OBB2::RotateAboutCenter( [[maybe_unused]] float rotationDeltaDegrees )
{

}

