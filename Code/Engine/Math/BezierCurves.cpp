#include "Engine/Math/BezierCurves.hpp"
#include "Engine/Math/MathUtils.hpp"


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
	float xPos = ComputeCubicBezier1D( m_startPos.x, m_guidePos1.x, m_guidePos2.x, m_endPos.x, parametricZeroToOne );
	float yPos = ComputeCubicBezier1D( m_startPos.y, m_guidePos1.y, m_guidePos2.y, m_endPos.y, parametricZeroToOne );

	return Vec2( xPos, yPos );
}

//-----------------------------------------------------------------------------------------------
float CubicBezierCurve2D::GetApproximateLength( int numSubdivisions /*= 64 */ ) const
{
	float distance = 0.f;
	for( int segmentIndex = 0; segmentIndex < numSubdivisions; segmentIndex++ )
	{
		float currentT = RangeMap( static_cast<float>( segmentIndex ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );
		float nextT = RangeMap( static_cast<float>( segmentIndex + 1 ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );

		Vec2 currentPos = EvaluateAtParametric( currentT );
		Vec2 nextPos = EvaluateAtParametric( nextT );

		distance += GetDistance2D( currentPos, nextPos );
	}

	return distance;
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicBezierCurve2D::EvaluateAtApproximateDistance( float distanceAlongCurve, int numSubdivisions /*= 64 */ )
{
	float currentDist = 0.f;

	for( int segmentIndex = 0; segmentIndex < numSubdivisions; segmentIndex++ )
	{
		float currentT = RangeMap( static_cast<float>( segmentIndex ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );
		float nextT = RangeMap( static_cast<float>( segmentIndex + 1 ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );

		Vec2 currentPos = EvaluateAtParametric( currentT );
		Vec2 nextPos = EvaluateAtParametric( nextT );

		float segmentLength = GetDistance2D( currentPos, nextPos );
		if( currentDist + segmentLength >= distanceAlongCurve )
		{
			float remainingDist = distanceAlongCurve - currentDist;
			float distFraction = remainingDist / segmentLength;
			return Interpolate( currentPos, nextPos, distFraction );
		}

		currentDist += segmentLength;
	}

	return EvaluateAtParametric( 1.f );
}