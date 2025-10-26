#pragma once


//-----------------------------------------------------------------------------------------------
struct IntRange
{
public:
	int m_min = 0;
	int m_max = 0;

public:
	// Construction/Destruction
	IntRange() = default;
	IntRange( IntRange const& copyFrom );
	explicit IntRange( int min, int max );
	~IntRange() = default;

	// Bool Methods
	bool IsOnRange( int num ) const;
	bool IsOverlappingWith( IntRange const& rangeToCompare ) const;

	// Operators (const)
	bool operator==( IntRange const& compare ) const;
	bool operator!=( IntRange const& compare ) const;

	// Operators (self-mutating / non-const)
	void operator=( IntRange const& copyFrom );
};

//-----------------------------------------------------------------------------------------------
static const IntRange ZERO = IntRange();
static const IntRange ONE = IntRange( 1, 1 );
static const IntRange ZERO_TO_ONE = IntRange( 0, 1 );