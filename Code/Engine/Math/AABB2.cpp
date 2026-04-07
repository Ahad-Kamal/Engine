#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/MathUtils.hpp"


//-----------------------------------------------------------------------------------------------
AABB2::AABB2()
{
	m_mins.x = 0.f;
	m_mins.y = 0.f;
	m_maxs.x = 1.f;
	m_maxs.y = 1.f;
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2( AABB2 const& copyFrom )
{
	m_mins = copyFrom.m_mins;
	m_maxs = copyFrom.m_maxs;
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2( float minX, float minY, float maxX, float maxY )
{
	m_mins = Vec2( minX, minY );
	m_maxs = Vec2( maxX, maxY );
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2( Vec2 const& mins, Vec2 const& maxs )
{
	m_mins = mins;
	m_maxs = maxs;
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2( int minX, int minY, int maxX, int maxY )
{
	m_mins.x = static_cast<float>( minX );
	m_mins.y = static_cast<float>( minY );
	m_maxs.x = static_cast<float>( maxX );
	m_maxs.y = static_cast<float>( maxY );
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2( IntVec2 const& mins, IntVec2 const& maxs )
{
	m_mins = Vec2( mins );
	m_maxs = Vec2( maxs );
}

//-----------------------------------------------------------------------------------------------
AABB2::AABB2( AABB3 const& copyFrom )
{
	m_mins = Vec2( copyFrom.m_mins.x, copyFrom.m_mins.y );
	m_maxs = Vec2( copyFrom.m_maxs.x, copyFrom.m_maxs.y );
}

//-----------------------------------------------------------------------------------------------
bool AABB2::IsPointInside( Vec2 const& point ) const
{
	if( point.x > m_mins.x && point.x < m_maxs.x && point.y > m_mins.y && point.y < m_maxs.y )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetCenter() const
{
	float centerX = m_mins.x + ( m_maxs.x - m_mins.x ) * 0.5f;
	float centerY = m_mins.y + ( m_maxs.y - m_mins.y ) * 0.5f;

	return Vec2( centerX, centerY );
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetDimensions() const
{
	float lengthOfX = m_maxs.x - m_mins.x;
	float lengthOfY = m_maxs.y - m_mins.y;

	return Vec2( lengthOfX, lengthOfY );
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetNearestPoint( Vec2 const& referencePoint ) const
{
	Vec2 closestPoint;
	closestPoint.x = GetClamped( referencePoint.x, m_mins.x, m_maxs.x );
	closestPoint.y = GetClamped( referencePoint.y, m_mins.y, m_maxs.y );

	return closestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetNearestPointXY( Vec3 const& referencePoint ) const
{
	Vec2 closestPoint;
	closestPoint.x = GetClamped( referencePoint.x, m_mins.x, m_maxs.x );
	closestPoint.y = GetClamped( referencePoint.y, m_mins.y, m_maxs.y );

	return closestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetPointAtUV( Vec2 const& uv ) const
{
	float pointX = Interpolate( m_mins.x, m_maxs.x, uv.x );
	float pointY = Interpolate( m_mins.y, m_maxs.y, uv.y );

	return Vec2( pointX, pointY );
}

//-----------------------------------------------------------------------------------------------
Vec2 const AABB2::GetUVForPoint( Vec2 const& point ) const
{
	float uvX = GetFractionWithinRange( point.x, m_mins.x, m_maxs.x );
	float uvY = GetFractionWithinRange( point.y, m_mins.y, m_maxs.y );

	return Vec2( uvX, uvY );
}

//-----------------------------------------------------------------------------------------------
void AABB2::Translate( Vec2 const& translation )
{
	TransformPosition2D( m_mins, 1.f, 0.f, translation );
	TransformPosition2D( m_maxs, 1.f, 0.f, translation );
}

//-----------------------------------------------------------------------------------------------
void AABB2::SetCenter( Vec2 const& newCenter )
{
	Vec2 dimensions = GetDimensions();
	float dimensionsHalfX = dimensions.x * 0.5f;
	float dimensionsHalfY = dimensions.y * 0.5f;

	m_mins.x = newCenter.x - dimensionsHalfX;
	m_mins.y = newCenter.y - dimensionsHalfY;

	m_maxs.x = newCenter.x + dimensionsHalfX;
	m_maxs.y = newCenter.y + dimensionsHalfY;
}

//-----------------------------------------------------------------------------------------------
void AABB2::SetDimensions( Vec2 const& newDimensions )
{
	Vec2 oldDimensions = GetDimensions();
	float differenceX = newDimensions.x - oldDimensions.x;
	float differenceY = newDimensions.y - oldDimensions.y;

	m_mins.x -= differenceX * 0.5f;
	m_mins.y -= differenceY * 0.5f;

	m_maxs.x += differenceX * 0.5f;
	m_maxs.y += differenceY * 0.5f;
	
}

//-----------------------------------------------------------------------------------------------
void AABB2::StretchToIncludePoint( Vec2 const& point )
{
	if( point.x >= m_mins.x && point.x <= m_maxs.x && point.y >= m_mins.y && point.y <= m_maxs.y )
	{
		return;
	}

	if( point.x < m_mins.x )
	{
		m_mins.x = point.x;
	}
	else if( point.x > m_maxs.x )
	{
		m_maxs.x = point.x;
	}

	if( point.y < m_mins.y )
	{
		m_mins.y = point.y;
	}
	else if( point.y > m_maxs.y )
	{
		m_maxs.y = point.y;
	}
}

//-----------------------------------------------------------------------------------------------
const AABB2 AABB2::ZERO_TO_ONE = AABB2( 0.f, 0.f, 1.f, 1.f );

//-----------------------------------------------------------------------------------------------
bool AABB2::operator==( AABB2 const& compare ) const
{
	return ( m_mins.x == compare.m_mins.x && m_mins.y == compare.m_mins.y && m_maxs.x == compare.m_maxs.x && m_maxs.y == compare.m_maxs.y );
}

//-----------------------------------------------------------------------------------------------
bool AABB2::operator!=( AABB2 const& compare ) const
{
	return ( m_mins.x != compare.m_mins.x || m_mins.y != compare.m_mins.y || m_maxs.x != compare.m_maxs.x || m_maxs.y != compare.m_maxs.y );
}