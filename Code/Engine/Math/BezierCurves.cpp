#include "Engine/Math/BezierCurves.hpp"
#include "Engine/Math/MathUtils.hpp"


//----------------------------------Cubic Bezier Curve 2D----------------------------------------
//-----------------------------------------------------------------------------------------------
CubicBezierCurve2D::CubicBezierCurve2D( Vec2 startPos, Vec2 guidePos1, Vec2 guidePos2, Vec2 endPos )
	: m_startPos( startPos )
	, m_guidePos1( guidePos1 )
	, m_guidePos2( guidePos2 )
	, m_endPos( endPos )
{
}

//-----------------------------------------------------------------------------------------------
CubicBezierCurve2D::CubicBezierCurve2D( CubicHermiteCurve2D const& fromHermite )
	: m_startPos( fromHermite.m_startPos )
	, m_endPos( fromHermite.m_endPos )
{
	m_guidePos1 = m_startPos + ( 1.f / 3.f ) * fromHermite.m_startVel;
	m_guidePos2 = m_endPos + ( 1.f / 3.f ) * fromHermite.m_endVel;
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


//----------------------------------Cubic Hermite Curve 2D---------------------------------------
//-----------------------------------------------------------------------------------------------
CubicHermiteCurve2D::CubicHermiteCurve2D( Vec2 startPos, Vec2 startVel, Vec2 endPos, Vec2 endVel )
	: m_startPos( startPos )
	, m_startVel( startVel )
	, m_endPos( endPos )
	, m_endVel( endVel )
{
}

//-----------------------------------------------------------------------------------------------
CubicHermiteCurve2D::CubicHermiteCurve2D( CubicBezierCurve2D const& fromBezier )
	: m_startPos( fromBezier.m_startPos )
	, m_endPos( fromBezier.m_endPos )
{
	m_startVel = 3.f * ( fromBezier.m_guidePos1 - m_startPos );
	m_endVel = 3.f * ( m_endPos - fromBezier.m_guidePos2 );
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicHermiteCurve2D::EvaluateAtParametric( float parametricZeroToOne ) const
{
	CubicBezierCurve2D bezierCurve = CubicBezierCurve2D( *this );
	return bezierCurve.EvaluateAtParametric( parametricZeroToOne );
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicHermiteCurve2D::EvaluateAtParametric( float parametricZeroToOne, CubicBezierCurve2D const& bezierCurve ) const
{
	return bezierCurve.EvaluateAtParametric( parametricZeroToOne );
}

//-----------------------------------------------------------------------------------------------
float CubicHermiteCurve2D::GetApproximateLength( int numSubdivisions /*= 64 */ ) const
{
	CubicBezierCurve2D bezierCurve = CubicBezierCurve2D( *this );
	float distance = 0.f;
	for( int segmentIndex = 0; segmentIndex < numSubdivisions; segmentIndex++ )
	{
		float currentT = RangeMap( static_cast<float>( segmentIndex ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );
		float nextT = RangeMap( static_cast<float>( segmentIndex + 1 ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );

		Vec2 currentPos = EvaluateAtParametric( currentT, bezierCurve );
		Vec2 nextPos = EvaluateAtParametric( nextT, bezierCurve );

		distance += GetDistance2D( currentPos, nextPos );
	}

	return distance;
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicHermiteCurve2D::EvaluateAtApproximateDistance( float distanceAlongCurve, int numSubdivisions /*= 64 */ )
{
	CubicBezierCurve2D bezierCurve = CubicBezierCurve2D( *this );
	float currentDist = 0.f;

	for( int segmentIndex = 0; segmentIndex < numSubdivisions; segmentIndex++ )
	{
		float currentT = RangeMap( static_cast<float>( segmentIndex ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );
		float nextT = RangeMap( static_cast<float>( segmentIndex + 1 ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );

		Vec2 currentPos = EvaluateAtParametric( currentT, bezierCurve );
		Vec2 nextPos = EvaluateAtParametric( nextT, bezierCurve );

		float segmentLength = GetDistance2D( currentPos, nextPos );
		if( currentDist + segmentLength >= distanceAlongCurve )
		{
			float remainingDist = distanceAlongCurve - currentDist;
			float distFraction = remainingDist / segmentLength;
			return Interpolate( currentPos, nextPos, distFraction );
		}

		currentDist += segmentLength;
	}

	return EvaluateAtParametric( 1.f, bezierCurve );
}


//----------------------------------Cubic Hermite Curve 2D---------------------------------------
//-----------------------------------------------------------------------------------------------
CubicHermiteSpline2D::CubicHermiteSpline2D( std::vector<Vec2> positions )
{
	int size = static_cast<int>( positions.size() );
	if( size < 2 )
	{
		return;
	}
	if( size == 2 )
	{
		CubicHermiteCurve2D hermiteCurve = CubicHermiteCurve2D( positions[ 0 ], Vec2(), positions[ 1 ], Vec2() );
		m_hermiteCurves.push_back( hermiteCurve );
		return;
	}

	// Starting curve
	Vec2 firstVel = ( positions[ 2 ] - positions[ 0 ] ) * 0.5f;
	CubicHermiteCurve2D firstHermiteCurve = CubicHermiteCurve2D( positions[ 0 ], Vec2(), positions[ 1 ], -firstVel );
	m_hermiteCurves.push_back( firstHermiteCurve );

	for( int posIndex = 1; posIndex < size - 2; posIndex++ )
	{
		Vec2 velocity = ( positions[ posIndex + 1 ] - positions[ posIndex - 1 ] ) * 0.5f;
		CubicHermiteCurve2D hermiteCurve = CubicHermiteCurve2D( positions[ posIndex ], velocity, positions[ posIndex + 1 ], -velocity );
		m_hermiteCurves.push_back( hermiteCurve );
	}

	// Ending Curve
	Vec2 lastVel = ( positions[ size - 1 ] - positions[ size - 3 ] ) * 0.5f;
	CubicHermiteCurve2D lastHermiteCurve = CubicHermiteCurve2D( positions[ size - 2 ], lastVel, positions[ size - 1], Vec2() );
	m_hermiteCurves.push_back( lastHermiteCurve );
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicHermiteSpline2D::EvaluateAtParametric( float parametricValue ) const
{
	int curveNum = static_cast<int>( floorf( parametricValue ) );
	float parametricZeroToOne = fmodf( parametricValue, 1.f );
	return m_hermiteCurves[ curveNum ].EvaluateAtParametric( parametricZeroToOne );
}

//-----------------------------------------------------------------------------------------------
float CubicHermiteSpline2D::GetApproximateLength( int numSubdivisions /*= 64 */ ) const
{
	float distance = 0.f;

	for( unsigned int curveIndex = 0; curveIndex < m_hermiteCurves.size(); curveIndex++ )
	{
		CubicBezierCurve2D bezierCurve = CubicBezierCurve2D( m_hermiteCurves[ curveIndex ] );
		for( int segmentIndex = 0; segmentIndex < numSubdivisions; segmentIndex++ )
		{
			float currentT = RangeMap( static_cast<float>( segmentIndex ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );
			float nextT = RangeMap( static_cast<float>( segmentIndex + 1 ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );

			Vec2 currentPos = bezierCurve.EvaluateAtParametric( currentT );
			Vec2 nextPos = bezierCurve.EvaluateAtParametric( nextT );

			distance += GetDistance2D( currentPos, nextPos );
		}
	}
	
	return distance;
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicHermiteSpline2D::EvaluateAtApproximateDistance( float distanceAlongCurve, int numSubdivisions /*= 64 */ )
{
	float currentDist = 0.f;

	for( unsigned int curveIndex = 0; curveIndex < m_hermiteCurves.size(); curveIndex++ )
	{
		CubicBezierCurve2D bezierCurve = CubicBezierCurve2D( m_hermiteCurves[ curveIndex ] );
		for( int segmentIndex = 0; segmentIndex < numSubdivisions; segmentIndex++ )
		{
			float currentT = RangeMap( static_cast<float>( segmentIndex ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );
			float nextT = RangeMap( static_cast<float>( segmentIndex + 1 ), 0.f, static_cast<float>( numSubdivisions ), 0.f, 1.f );

			Vec2 currentPos = bezierCurve.EvaluateAtParametric( currentT );
			Vec2 nextPos = bezierCurve.EvaluateAtParametric( nextT );

			float segmentLength = GetDistance2D( currentPos, nextPos );
			if( currentDist + segmentLength >= distanceAlongCurve )
			{
				float remainingDist = distanceAlongCurve - currentDist;
				float distFraction = remainingDist / segmentLength;
				return Interpolate( currentPos, nextPos, distFraction );
			}

			currentDist += segmentLength;
		}
	}

	return EvaluateAtParametric( static_cast<float>( m_hermiteCurves.size() ) );
}
