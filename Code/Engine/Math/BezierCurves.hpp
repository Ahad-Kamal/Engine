#pragma once
#include "Engine/Math/Vec2.hpp"
#include <vector>


//-----------------------------------------------------------------------------------------------
class CubicHermiteCurve2D;

//-----------------------------------------------------------------------------------------------
class CubicBezierCurve2D
{
public:
	CubicBezierCurve2D() = default;
	CubicBezierCurve2D( Vec2 startPos, Vec2 guidePos1, Vec2 guidePos2, Vec2 endPos );
	explicit CubicBezierCurve2D( CubicHermiteCurve2D const& fromHermite );
	Vec2 EvaluateAtParametric( float parametricZeroToOne ) const;
	float GetApproximateLength( int numSubdivisions = 64 ) const;
	Vec2 EvaluateAtApproximateDistance( float distanceAlongCurve, int numSubdivisions = 64 );

public:
	Vec2 m_startPos;
	Vec2 m_guidePos1;
	Vec2 m_guidePos2;
	Vec2 m_endPos;
};

//-----------------------------------------------------------------------------------------------
class CubicHermiteCurve2D
{
public:
	CubicHermiteCurve2D() = default;
	CubicHermiteCurve2D( Vec2 startPos, Vec2 startVel, Vec2 endPos, Vec2 endVel );
	explicit CubicHermiteCurve2D( CubicBezierCurve2D const& fromBezier );
	Vec2 EvaluateAtParametric( float parametricZeroToOne ) const;
	Vec2 EvaluateAtParametric( float parametricZeroToOne, CubicBezierCurve2D const& bezierCurve ) const;
	float GetApproximateLength( int numSubdivisions = 64 ) const;
	Vec2 EvaluateAtApproximateDistance( float distanceAlongCurve, int numSubdivisions = 64 );

public:
	Vec2 m_startPos;
	Vec2 m_startVel;
	Vec2 m_endPos;
	Vec2 m_endVel;
};

//-----------------------------------------------------------------------------------------------
class CubicHermiteSpline2D
{
public:
	CubicHermiteSpline2D() = default;
	CubicHermiteSpline2D( std::vector<Vec2> positions );
	Vec2 EvaluateAtParametric( float parametricValue ) const;
	float GetApproximateLength( int numSubdivisions = 64 ) const;
	Vec2 EvaluateAtApproximateDistance( float distanceAlongCurve, int numSubdivisions = 64 );

public:
	std::vector<CubicHermiteCurve2D> m_hermiteCurves;
};