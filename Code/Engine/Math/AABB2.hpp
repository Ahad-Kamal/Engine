#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"

//-----------------------------------------------------------------------------------------------
struct AABB3;

//-----------------------------------------------------------------------------------------------
struct AABB2
{
public:
	Vec2 m_mins;
	Vec2 m_maxs;

public:
	// Construction/Destruction
	AABB2();
	AABB2( AABB2 const& copyFrom );
	explicit AABB2( float minX, float minY, float maxX, float maxY);
	explicit AABB2( int minX, int minY, int maxX, int maxY);
	explicit AABB2( Vec2 const& mins, Vec2 const& maxs );
	explicit AABB2( IntVec2 const& mins, IntVec2 const& maxs );
	explicit AABB2( AABB3 const& copyFrom );
	~AABB2() {};

	// Accessors (const methods)
	bool IsPointInside( Vec2 const& point ) const;
	Vec2 const GetCenter() const;
	Vec2 const GetDimensions() const;
	Vec2 const GetNearestPoint( Vec2 const& referencePoint ) const;
	Vec2 const GetNearestPointXY( Vec3 const& referencePoint ) const;
	Vec2 const GetPointAtUV( Vec2 const& uv ) const;
	Vec2 const GetUVForPoint( Vec2 const& point ) const;

	// Mutators (non-const methods)
	void Translate( Vec2 const& translation );
	void SetCenter( Vec2 const& newCenter );
	void SetDimensions( Vec2 const& newDimensions );
	void StretchToIncludePoint( Vec2 const& point );

	static const AABB2 ZERO_TO_ONE;

	// Operators
	bool		operator==( AABB2 const& compare ) const;
	bool		operator!=( AABB2 const& compare ) const;
};