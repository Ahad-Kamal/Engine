#pragma once


//-----------------------------------------------------------------------------------------------
struct IntVec2;
struct Vec3;

//-----------------------------------------------------------------------------------------------
struct IntVec3
{
public:
	int x = 0;
	int y = 0;
	int z = 0;

	~IntVec3() {}												// destructor (do nothing)
	IntVec3() {}												// default constructor (do nothing)
	IntVec3( IntVec3 const& copyFrom );							// copy constructor (from another vec3)
	IntVec3( Vec3 const& copyFrom );
	explicit IntVec3( int initialX, int initialY, int initialZ = 0.f );		// explicit constructor (from x, y, z)
	IntVec3( IntVec2 const& copyFrom );	

	// Static methods (creation functions)
	static IntVec3 const MakeFromText( char const* text );

	IntVec3 const	operator+( int intToAdd ) const;
	IntVec3 const	operator+( IntVec3 vecToAdd ) const;
};