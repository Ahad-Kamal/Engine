#include "Engine/Math/RaycastUtils.hpp"

RaycastResult2D::RaycastResult2D( Vec2 const& rayStartPos, Vec2 const& rayFwdNormal, float rayMaxLength )
	: m_rayStartPos( rayStartPos )
	, m_rayFwdNormal( rayFwdNormal )
	, m_rayMaxLength( rayMaxLength )
{

}

