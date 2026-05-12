#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/EulerAngles.hpp"


//-----------------------------------------------------------------------------------------------
struct Plane3D
{
public:
	Vec3 m_normal;
	float m_distance; // distance from origin

public:
	Plane3D() = default;
	Plane3D( Plane3D const& copyFrom );
	explicit Plane3D( Vec3 const& normal, float distance );
	~Plane3D() = default;

	bool IsPointInFrontOfMe( Vec3 const& point ) const;
};