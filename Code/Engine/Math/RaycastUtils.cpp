#include "Engine/Math/RaycastUtils.hpp"


//-----------------------------------------------------------------------------------------------
RaycastResult2D::RaycastResult2D( Vec2 const& rayStartPos, Vec2 const& rayFwdNormal, float rayMaxLength )
	: m_rayStartPos( rayStartPos )
	, m_rayFwdNormal( rayFwdNormal )
	, m_rayMaxLength( rayMaxLength )
{
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D::RaycastResult3D( Vec3 const& rayStartPos, Vec3 const& rayFwdNormal, float rayMaxLength )
	: m_rayStartPos( rayStartPos )
	, m_rayFwdNormal( rayFwdNormal )
	, m_rayMaxLength( rayMaxLength )
{
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D::RaycastResult3D( RaycastResult2D raycastResult2D )
	: m_didImpact( raycastResult2D.m_didImpact )
	, m_implactDist( raycastResult2D.m_implactDist )
	, m_rayMaxLength( raycastResult2D.m_rayMaxLength )
{
	m_impactPos = Vec3( raycastResult2D.m_impactPos );
	m_impactNormal = Vec3( raycastResult2D.m_impactNormal );
	m_rayStartPos = Vec3( raycastResult2D.m_rayStartPos );
	m_rayFwdNormal = Vec3( raycastResult2D.m_rayFwdNormal );
}