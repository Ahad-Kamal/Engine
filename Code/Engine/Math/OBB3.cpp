#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/MathUtils.hpp"


//-----------------------------------------------------------------------------------------------
OBB3::OBB3( OBB3 const& copyFrom )
	: m_center( copyFrom.m_center )
	, m_iBasisNormal( copyFrom.m_iBasisNormal )
	, m_jBasisNormal( copyFrom.m_jBasisNormal )
	, m_kBasisNormal( copyFrom.m_kBasisNormal )
	, m_halfDimensions( copyFrom.m_halfDimensions )
{
}

//-----------------------------------------------------------------------------------------------
OBB3::OBB3( Vec3 const& center, Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis, Vec3 const& halfDimensions )
	: m_center( center )
	, m_iBasisNormal( iBasis )
	, m_jBasisNormal( jBasis )
	, m_kBasisNormal( kBasis )
	, m_halfDimensions( halfDimensions )
{
}

//-----------------------------------------------------------------------------------------------
void OBB3::GetCornerPoints( Vec3* outFourCornerWorldPositions ) const
{
	Vec3 iStep = m_iBasisNormal * m_halfDimensions.x;
	Vec3 jStep = m_jBasisNormal * m_halfDimensions.y;
	Vec3 kStep = m_kBasisNormal * m_halfDimensions.z;

	// +I -J -K
	outFourCornerWorldPositions[ 0 ] = m_center + iStep - jStep - kStep;

	// +I +J -K
	outFourCornerWorldPositions[ 1 ] = m_center + iStep + jStep - kStep;

	// +I +J +K
	outFourCornerWorldPositions[ 2 ] = m_center + iStep + jStep + kStep;

	// +I -J +K
	outFourCornerWorldPositions[ 3 ] = m_center + iStep - jStep + kStep;

	// -I +J -K
	outFourCornerWorldPositions[ 4 ] = m_center - iStep + jStep - kStep;

	// -I -J -K
	outFourCornerWorldPositions[ 5 ] = m_center - iStep - jStep - kStep;

	// -I -J +K
	outFourCornerWorldPositions[ 6 ] = m_center - iStep - jStep + kStep;

	// -I +J +K
	outFourCornerWorldPositions[ 7 ] = m_center - iStep + jStep + kStep;
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetLocalPosFromWorldPos( Vec3 const& worldPos ) const
{
	Vec3 centerToPoint = worldPos - m_center;
	float iPos = DotProduct3D( centerToPoint, m_iBasisNormal );
	float jPos = DotProduct3D( centerToPoint, m_jBasisNormal );
	float kPos = DotProduct3D( centerToPoint, m_kBasisNormal );
	return Vec3( iPos, jPos, kPos );
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetWorldPosFromLocalPos( Vec3 const& localPos ) const
{
	return m_center + ( localPos.x * m_iBasisNormal ) + ( localPos.y * m_jBasisNormal ) + ( localPos.z * m_kBasisNormal );
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetLocalDirFromWorldDir( Vec3 const& worldDir ) const
{
	float iPos = DotProduct3D( worldDir, m_iBasisNormal );
	float jPos = DotProduct3D( worldDir, m_jBasisNormal );
	float kPos = DotProduct3D( worldDir, m_kBasisNormal );
	return Vec3( iPos, jPos, kPos );
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetWorldDirFromLocalDir( Vec3 const& localDir ) const
{
	return ( localDir.x * m_iBasisNormal ) + ( localDir.y * m_jBasisNormal ) + ( localDir.z * m_kBasisNormal );
}

//-----------------------------------------------------------------------------------------------
void OBB3::Translate( Vec3 const& translation )
{
	Vec3 cornerPoints[ 8 ];
	GetCornerPoints( cornerPoints );

	for( int pointIndex = 0; pointIndex < 8; pointIndex++ )
	{
		cornerPoints[ pointIndex ] += translation;
	}
}
