#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
AABB3::AABB3()
{
}

//-----------------------------------------------------------------------------------------------
AABB3::AABB3( AABB3 const& copyFrom )
	:	m_mins( copyFrom.m_mins )
	,	m_maxs( copyFrom.m_maxs )
{
}

//-----------------------------------------------------------------------------------------------
AABB3::AABB3( float minX, float minY, float minZ, float maxX, float maxY, float maxZ )
{
	m_mins.x = minX;
	m_mins.y = minY;
	m_mins.z = minZ;

	m_maxs.x = maxX;
	m_maxs.y = maxY;
	m_maxs.z = maxZ;
}

//-----------------------------------------------------------------------------------------------
AABB3::AABB3( Vec3 const& mins, Vec3 const& maxs )
	:	m_mins( mins )
	,	m_maxs( maxs )
{
}

//-----------------------------------------------------------------------------------------------
void AABB3::Translate( Vec3 const& translation )
{
	TransformPosition3D( m_mins, 1.f, 0.f, translation );
	TransformPosition3D( m_maxs, 1.f, 0.f, translation );
}

//-----------------------------------------------------------------------------------------------
void AABB3::SetCenter( Vec3 const& newCenter )
{
	Vec3 dimensions = GetDimensions();
	float dimensionsHalfX = dimensions.x * 0.5f;
	float dimensionsHalfY = dimensions.y * 0.5f;
	float dimensionsHalfZ = dimensions.z * 0.5f;

	m_mins.x = newCenter.x - dimensionsHalfX;
	m_mins.y = newCenter.y - dimensionsHalfY;
	m_mins.z = newCenter.z - dimensionsHalfZ;

	m_maxs.x = newCenter.x + dimensionsHalfX;
	m_maxs.y = newCenter.y + dimensionsHalfY;
	m_maxs.z = newCenter.z + dimensionsHalfZ;
}

//-----------------------------------------------------------------------------------------------
bool AABB3::IsPointInside( Vec3 const& point ) const
{
	if( point.x > m_mins.x && point.x < m_maxs.x && 
		point.y > m_mins.y && point.y < m_maxs.y &&
		point.z > m_mins.z && point.z < m_maxs.z )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
Vec3 AABB3::GetCenter() const
{
	float centerX = m_mins.x + ( m_maxs.x - m_mins.x ) * 0.5f;
	float centerY = m_mins.y + ( m_maxs.y - m_mins.y ) * 0.5f;
	float centerZ = m_mins.z + ( m_maxs.z - m_mins.z ) * 0.5f;

	return Vec3( centerX, centerY, centerZ );
}

//-----------------------------------------------------------------------------------------------
Vec3 AABB3::GetDimensions() const
{
	float lengthOfX = m_maxs.x - m_mins.x;
	float lengthOfY = m_maxs.y - m_mins.y;
	float lengthOfZ = m_maxs.z - m_mins.z;

	return Vec3( lengthOfX, lengthOfY, lengthOfZ );
}

//-----------------------------------------------------------------------------------------------
Vec3 AABB3::GetNearestPoint( Vec3 const& referencePoint ) const
{
	Vec3 closestPoint;
	closestPoint.x = GetClamped( referencePoint.x, m_mins.x, m_maxs.x );
	closestPoint.y = GetClamped( referencePoint.y, m_mins.y, m_maxs.y );
	closestPoint.z = GetClamped( referencePoint.z, m_mins.z, m_maxs.z );

	return closestPoint;
}

//-----------------------------------------------------------------------------------------------
void AABB3::GetCornerPoints( Vec3* outFourCornerWorldPositions ) const
{
	// +X -Y -Z
	outFourCornerWorldPositions[ 0 ] = Vec3( m_maxs.x, m_mins.y, m_mins.z );

	// +X +Y -Z
	outFourCornerWorldPositions[ 1 ] = Vec3( m_maxs.x, m_maxs.y, m_mins.z );

	// +X +Y +Z
	outFourCornerWorldPositions[ 2 ] = m_maxs;

	// +X -Y +Z
	outFourCornerWorldPositions[ 3 ] = Vec3( m_maxs.x, m_mins.y, m_maxs.z );

	// -X +Y -Z
	outFourCornerWorldPositions[ 4 ] = Vec3( m_mins.x, m_maxs.y, m_mins.z );

	// -X -Y -Z
	outFourCornerWorldPositions[ 5 ] = m_mins;

	// -X -Y +Z
	outFourCornerWorldPositions[ 6 ] = Vec3( m_mins.x, m_mins.y, m_maxs.z );

	// -X +Y +Z
	outFourCornerWorldPositions[ 7 ] = Vec3( m_mins.x, m_maxs.y, m_maxs.z );
}

