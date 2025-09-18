#include "AABB2.hpp"

AABB2::AABB2()
{

}

AABB2::AABB2( AABB2 const& copyFrom )
{

}

AABB2::AABB2( float minX, float minY, float maxX, float maxY )
{

}

AABB2::AABB2( Vec2 const& mins, Vec2 const& maxs )
{

}

bool AABB2::IsPointInside( Vec2 const& point ) const
{

}

Vec2 const AABB2::GetCenter() const
{

}

Vec2 const AABB2::GetDimensions() const
{

}

Vec2 const AABB2::GetNearestPoint( Vec2 const& referencePoint ) const
{

}

Vec2 const AABB2::GetPointAtUV( Vec2 const& uv ) const
{

}

Vec2 const AABB2::GetUVForPoint( Vec2 const& point ) const
{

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

