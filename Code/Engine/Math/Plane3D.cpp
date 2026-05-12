#include "Engine/Math/Plane3D.hpp"
#include "Engine/Math/MathUtils.hpp"


//-----------------------------------------------------------------------------------------------
Plane3D::Plane3D( Plane3D const& copyFrom )
	: m_normal( copyFrom.m_normal )
	, m_distance( copyFrom.m_distance )
{
}

//-----------------------------------------------------------------------------------------------
Plane3D::Plane3D( Vec3 const& normal, float distance )
	: m_normal( normal )
	, m_distance( distance )
{
}

//-----------------------------------------------------------------------------------------------
bool Plane3D::IsPointInFrontOfMe( Vec3 const& point ) const
{
	float pointDotNormal = DotProduct3D( point, m_normal * m_distance );

	if( pointDotNormal > 0.f )
	{
		return true;
	}

	return false;
}