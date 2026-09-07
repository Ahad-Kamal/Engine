#include "Engine/Math/IntVec3.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"


//-----------------------------------------------------------------------------------------------
IntVec3::IntVec3( IntVec3 const& copyFrom )
	: x( copyFrom.x )
	, y( copyFrom.y )
	, z( copyFrom.z )
{
}

//-----------------------------------------------------------------------------------------------
IntVec3::IntVec3( int initialX, int initialY, int initialZ /*= 0.f */ )
	: x( initialX )
	, y( initialY )
	, z( initialZ )
{
}

//-----------------------------------------------------------------------------------------------
IntVec3::IntVec3( IntVec2 const& copyFrom )
	: x( copyFrom.x )
	, y( copyFrom.y )
{
}

//-----------------------------------------------------------------------------------------------
IntVec3::IntVec3( Vec3 const& copyFrom )
{
	x = static_cast<int>( copyFrom.x );
	y = static_cast<int>( copyFrom.y );
	z = static_cast<int>( copyFrom.z );
}

//-----------------------------------------------------------------------------------------------
IntVec3 const IntVec3::MakeFromText( char const* text )
{
	std::vector<std::string> splitText = SplitStringOnDelimiter( text, ',' );
	GUARANTEE_OR_DIE( splitText.size() == 3, "Error Vec3 SetFromText: invalid input" );

	char const* xValue = splitText[ 0 ].c_str();
	char const* yValue = splitText[ 1 ].c_str();
	char const* zValue = splitText[ 2 ].c_str();
	int newX = static_cast<int>( atoi( xValue ) );
	int newY = static_cast<int>( atoi( yValue ) );
	int newZ = static_cast<int>( atoi( zValue ) );

	return IntVec3( newX, newY, newZ );
}

//-----------------------------------------------------------------------------------------------
IntVec3 const IntVec3::operator+( int intToAdd ) const
{
	return IntVec3( x + intToAdd, y + intToAdd, z + intToAdd );
}

//-----------------------------------------------------------------------------------------------
IntVec3 const IntVec3::operator+( IntVec3 vecToAdd ) const
{
	int newX = x + vecToAdd.x;
	int newY = y + vecToAdd.y;
	int newZ = z + vecToAdd.z;
	return IntVec3( newX, newY, newZ );
}

