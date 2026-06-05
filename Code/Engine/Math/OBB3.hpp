#pragma once
#include "Engine/Math/Vec3.hpp"


//-----------------------------------------------------------------------------------------------
struct OBB3
{
public:
	Vec3 m_center;
	Vec3 m_iBasisNormal;
	Vec3 m_jBasisNormal;
	Vec3 m_kBasisNormal;
	Vec3 m_halfDimensions;

public:
	// Construction/Destruction
	OBB3() = default;
	OBB3( OBB3 const& copyFrom );
	explicit OBB3( Vec3 const& center, Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis, Vec3 const& halfDimensions );
	~OBB3() = default;

	void GetCornerPoints( Vec3* outFourCornerWorldPositions ) const;
	Vec3 const GetLocalPosFromWorldPos( Vec3 const& worldPos ) const;
	Vec3 const GetWorldPosFromLocalPos( Vec3 const& localPos ) const;
	Vec3 const GetLocalDirFromWorldDir( Vec3 const& worldDir ) const;
	Vec3 const GetWorldDirFromLocalDir( Vec3 const& localDir ) const;

	void Translate( Vec3 const& translation );
};