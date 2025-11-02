#pragma once
#include "Engine/Math/Vec2.hpp"


//-----------------------------------------------------------------------------------------------
struct OBB2
{
public:
	Vec2 m_center;
	Vec2 m_iBasisNormal;
	Vec2 m_halfDimensions;

public:
	// Construction/Destruction
	OBB2() = default;
	OBB2( OBB2 const& copyFrom );
	explicit OBB2( Vec2 const& center, Vec2 const& iBasis, Vec2 const& halfDimensions );
	~OBB2() = default;

	void GetCornerPoints( Vec2* outFourCornerWorldPositions ) const;
	Vec2 const GetLocalPosFromWorldPos( Vec2 const& worldPos ) const;
	Vec2 const GetWorldPosFromLocalPos( Vec2 const& localPos ) const;
	void RotateAboutCenter( float rotationDeltaDegrees );
};