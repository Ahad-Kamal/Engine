#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"


//-----------------------------------------------------------------------------------------------
struct RaycastResult2D
{
public:
	bool m_didImpact = false;
	float m_implactDist = 0.f;
	Vec2 m_impactPos;
	Vec2 m_impactNormal;

	Vec2 m_rayStartPos;
	Vec2 m_rayFwdNormal;
	float m_rayMaxLength = 1.f;

public:
	RaycastResult2D() = default;
	RaycastResult2D( Vec2 const& rayStartPos, Vec2 const& rayFwdNormal, float rayMaxLength );
};

//-----------------------------------------------------------------------------------------------
struct RaycastResult3D
{
public:
	bool m_didImpact = false;
	float m_implactDist = 0.f;
	Vec3 m_impactPos;
	Vec3 m_impactNormal;

	Vec3 m_rayStartPos;
	Vec3 m_rayFwdNormal;
	float m_rayMaxLength = 1.f;

public:
	RaycastResult3D() = default;
	RaycastResult3D( Vec3 const& rayStartPos, Vec3 const& rayFwdNormal, float rayMaxLength );
	RaycastResult3D( RaycastResult2D raycastResult2D );
};