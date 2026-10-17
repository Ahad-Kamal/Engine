#pragma once
#include <vector>


//-----------------------------------------------------------------------------------------------
class Curve1D
{
public:
	virtual float Evaluate( float t ) = 0;
};

//-----------------------------------------------------------------------------------------------
class LinearCurve1D : public Curve1D
{
public:
	LinearCurve1D() = default;
	LinearCurve1D( float start, float end );

	virtual float Evaluate( float t ) override;

public:
	float m_startValue = 0.f;
	float m_endValue = 0.f;
};

//-----------------------------------------------------------------------------------------------
struct SubCurve
{
public:
	SubCurve() = default;
	SubCurve( float t, Curve1D* curve );

public:
	float m_t;
	Curve1D* m_curve;
};

//-----------------------------------------------------------------------------------------------
class PiecewiseCurve1D : public Curve1D
{
public:
	PiecewiseCurve1D() = default;
	PiecewiseCurve1D( std::vector<SubCurve> curves );

	virtual float Evaluate( float t ) override;

public:
	std::vector<SubCurve> m_curves; // Assume curves are stored in ascending order
};