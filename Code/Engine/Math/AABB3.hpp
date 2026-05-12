#pragma once
#include "Engine/Math/Vec3.hpp"


//-----------------------------------------------------------------------------------------------
struct AABB3
{
public:
	Vec3 m_mins;
	Vec3 m_maxs;

public:
	AABB3();
	AABB3( AABB3 const& copyFrom );
	explicit AABB3( float minX, float minY, float minZ, float maxX, float maxY, float maxZ );
	explicit AABB3( Vec3 const& mins, Vec3 const& maxs );
	~AABB3() = default;

	bool IsPointInside( Vec3 const& point ) const;
	Vec3 GetCenter() const;
	Vec3 GetDimensions() const;
	Vec3 GetNearestPoint( Vec3 const& referencePoint ) const;
	void GetCornerPoints( Vec3* outFourCornerWorldPositions ) const;
	
	void Translate( Vec3 const& translation ); // TO-DO use better transform position
	void SetCenter( Vec3 const& newCenter );
};