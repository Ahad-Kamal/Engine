#include "Engine/Math/Plane3D.hpp"


//-----------------------------------------------------------------------------------------------
Plane3D::Plane3D( Plane3D const& copyFrom )
	: m_normal( copyFrom.m_normal )
	, m_distance( copyFrom.m_distance )
{
}

//-----------------------------------------------------------------------------------------------
Plane3D::Plane3D( EulerAngles const& normal, float distance )
	: m_normal( normal )
	, m_distance( distance )
{
}

//-----------------------------------------------------------------------------------------------
bool Plane3D::IsPointInFrontOfMe( Vec3 const& point )
{
	return false;
}