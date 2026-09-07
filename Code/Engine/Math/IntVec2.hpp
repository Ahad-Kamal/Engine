#pragma once


//-----------------------------------------------------------------------------------------------
struct IntVec3;

//-----------------------------------------------------------------------------------------------
struct IntVec2 
{
public:
	int x = 0;
	int y = 0;

public:
	// Construction/Destruction
	IntVec2() {};
	IntVec2( IntVec2 const& copyFrom );
	explicit IntVec2( int initialX, int initialY );
	IntVec2( IntVec3 const& copyFrom );
	~IntVec2() {};

	// Static methods (creation functions)
	static IntVec2 const MakeFromText( char const* text );

	// Accessors (const methods)
	float GetLength() const;
	int GetLengthSquared() const;
	int GetTaxicabLength() const;
	float GetOrientationDegrees() const;
	float GetOrientationRadians() const;
	IntVec2 const GetRotatedBy90Degrees() const;
	IntVec2 const GetRotatedByMinus90Degrees() const;
	
	// Mutators (non-const methods)
	void Rotate90Degrees();
	void RotateMinus90Degrees();
	void SetFromText( char const* text );

	// Operators (const)
	bool		operator==( IntVec2 const& compare ) const;
	bool		operator!=( IntVec2 const& compare ) const;
	IntVec2 const	operator+( IntVec2 const& vecToAdd ) const;
	IntVec2 const	operator-( IntVec2 const& vecToSubtract ) const;
	IntVec2 const	operator*( float uniformScale ) const;
	IntVec2 const	operator*( int uniformScale ) const;

	// Operators (self-mutating / non-const)
	void			operator=( IntVec2 const& copyFrom );
	void			operator+=( IntVec2 const& copyFrom );
	void			operator-=( IntVec2 const& copyFrom );
};