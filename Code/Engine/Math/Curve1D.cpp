#include "Engine/Math/Curve1D.hpp"
#include "Engine/Math/MathUtils.hpp"


//-----------------------------------------------------------------------------------------------
LinearCurve1D::LinearCurve1D( float start, float end )
	: m_startValue( start )
	, m_endValue( end )
{
}

//-----------------------------------------------------------------------------------------------
float LinearCurve1D::Evaluate( float t )
{
	return Interpolate( m_startValue, m_endValue, t );
}

//-----------------------------------------------------------------------------------------------
SubCurve::SubCurve( float t, Curve1D* curve )
	: m_t( t )
	, m_curve( curve )
{
}

//-----------------------------------------------------------------------------------------------
PiecewiseCurve1D::PiecewiseCurve1D( std::vector<SubCurve> curves )
	: m_curves( curves )
{
}

//-----------------------------------------------------------------------------------------------
float PiecewiseCurve1D::Evaluate( float t )
{
	if( m_curves.empty() )
	{
		return 0.f;
	}

	for( unsigned int curveIndex = 0; curveIndex < m_curves.size(); curveIndex++ )
	{
		float startT = m_curves[ curveIndex ].m_t;
		float endT = 1.f;
		
		if( curveIndex + 1 < m_curves.size() )
		{
			endT = m_curves[ curveIndex + 1 ].m_t;
		}

		if( t >= startT && t <= endT )
		{
			float localT = RangeMap( t, startT, endT, 0.f, 1.f );
			return m_curves[ curveIndex ].m_curve->Evaluate( localT );
		}
	}

	if( t < m_curves[ 0 ].m_t )
	{
		return m_curves[ 0 ].m_curve->Evaluate( 0.f );
	}

	return m_curves[ m_curves.size() - 1 ].m_curve->Evaluate( 1.f );
}