#pragma once


//-----------------------------------------------------------------------------------------------
struct FloatRange
{
public:
	float m_min = 0.f;
	float m_max = 0.f;

public:
	// Construction/Destruction
	FloatRange() = default;
	FloatRange( FloatRange const& copyFrom );
	explicit FloatRange( float min, float max );
	~FloatRange() = default;

	// Bool Methods
	bool IsOnRange( float num ) const;
	bool IsOverlappingWith( FloatRange const& rangeToCompare ) const;

	float GetDifference();

	// Operators (const)
	bool operator==( FloatRange const& compare ) const;
	bool operator!=( FloatRange const& compare ) const;

	// Operators (self-mutating / non-const)
	void operator=( FloatRange const& copyFrom );
};

//-----------------------------------------------------------------------------------------------
static const FloatRange ZERO = FloatRange();
static const FloatRange ONE = FloatRange( 1.f, 1.f );
static const FloatRange ZERO_TO_ONE = FloatRange( 0.f, 1.f );