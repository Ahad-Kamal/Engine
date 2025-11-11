#pragma once
#include "Engine/Math/Vec2.hpp"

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