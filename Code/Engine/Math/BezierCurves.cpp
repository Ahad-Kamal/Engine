#include "Engine/Math/BezierCurves.hpp"


//-----------------------------------------------------------------------------------------------
CubicBezierCurve2D::CubicBezierCurve2D( Vec2 startPos, Vec2 guidePos1, Vec2 guidePos2, Vec2 endPos )
	: m_startPos( startPos )
	, m_guidePos1( guidePos1 )
	, m_guidePos2( guidePos2 )
	, m_endPos( endPos )
{
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicBezierCurve2D::EvaluateAtParametric( float parametricZeroToOne ) const
{
	return Vec2();
}

//-----------------------------------------------------------------------------------------------
float CubicBezierCurve2D::GetApproximateLength( int numSubdivisions /*= 64 */ ) const
{
	return 0.f;
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicBezierCurve2D::EvaluateAtApproximateDistance( float distanceAlongCurve, int numSubdivisions /*= 64 */ )
{
	return Vec2();
}