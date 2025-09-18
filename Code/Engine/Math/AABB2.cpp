#include "Engine/Math/AABB2.hpp"

AABB2::AABB2( AABB2 const& copyFrom )
{
	m_mins = copyFrom.m_mins;
	m_maxs = copyFrom.m_maxs;
}

AABB2::AABB2( float minX, float minY, float maxX, float maxY )
{
	m_mins = Vec2( minX, minY );
	m_maxs = Vec2( maxX, maxY );
}

AABB2::AABB2( Vec2 const& mins, Vec2 const& maxs )
{
	m_mins = mins;
	m_maxs = maxs;
}

bool AABB2::IsPointInside( Vec2 const& point ) const
{
	return false;
}

Vec2 const AABB2::GetCenter() const
{
	return Vec2();
}

Vec2 const AABB2::GetDimensions() const
{
	return Vec2();
}

Vec2 const AABB2::GetNearestPoint( Vec2 const& referencePoint ) const
{
	return Vec2();
}

Vec2 const AABB2::GetPointAtUV( Vec2 const& uv ) const
{
	return Vec2();
}

Vec2 const AABB2::GetUVForPoint( Vec2 const& point ) const
{
	return Vec2();
}

void AABB2::Translate( Vec2 const& translation )
{

}

void AABB2::SetCenter( Vec2 const& newCenter )
{

}

void AABB2::SetDimensions( Vec2 const& newDimensions )
{

}

void AABB2::StretchToIncludePoint( Vec2 const& point )
{

}

