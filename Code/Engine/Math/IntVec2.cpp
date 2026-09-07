#include <math.h>
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/IntVec3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"


//-----------------------------------------------------------------------------------------------
IntVec2::IntVec2( IntVec2 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}

//-----------------------------------------------------------------------------------------------
IntVec2::IntVec2( int initialX, int initialY )
{
	x = initialX;
	y = initialY;
}

//-----------------------------------------------------------------------------------------------
IntVec2::IntVec2( IntVec3 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::MakeFromText( char const* text )
{
	std::vector<std::string> splitText = SplitStringOnDelimiter( text, ',' );
	GUARANTEE_OR_DIE( splitText.size() == 2, "Error IntVec2 SetFromText: invalid input" );

	char const* xValue = splitText[ 0 ].c_str();
	char const* yValue = splitText[ 1 ].c_str();
	int newX = atoi( xValue );
	int newY = atoi( yValue );

	return IntVec2( newX, newY );
}

//-----------------------------------------------------------------------------------------------
float IntVec2::GetLength() const
{
	float length = sqrtf( ( static_cast<float>( x ) * static_cast<float>( x ) ) + ( static_cast<float>( y ) * static_cast<float>( y ) ) );
	return length;
}

//-----------------------------------------------------------------------------------------------
int IntVec2::GetLengthSquared() const
{
	int lengthSquared = ( x * x ) + ( y * y );
	return lengthSquared;
}

//-----------------------------------------------------------------------------------------------
int IntVec2::GetTaxicabLength() const
{
	return abs( x ) + abs( y );
}

//-----------------------------------------------------------------------------------------------
float IntVec2::GetOrientationDegrees() const
{
	float orientation = Atan2Degrees( static_cast<float>( y ), static_cast<float>( x ) );
	return orientation;
}

//-----------------------------------------------------------------------------------------------
float IntVec2::GetOrientationRadians() const
{
	float orientation = Atan2Degrees( static_cast<float>( y ), static_cast<float>( x ) );
	return ConvertDegreesToRadians( orientation );
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::GetRotatedBy90Degrees() const
{
	return IntVec2( -y, x );
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::GetRotatedByMinus90Degrees() const
{
	return IntVec2( y, -x );
}

//-----------------------------------------------------------------------------------------------
void IntVec2::Rotate90Degrees()
{
	int temp = x;
	x = -y;
	y = temp;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::RotateMinus90Degrees()
{
	int temp = x;
	x = y;
	y = -temp;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::SetFromText( char const* text )
{
	std::vector<std::string> splitText = SplitStringOnDelimiter( text, ',' );
	GUARANTEE_OR_DIE( splitText.size() == 2, "Error IntVec2 SetFromText: invalid input" );

	char const* xValue = splitText[ 0 ].c_str();
	char const* yValue = splitText[ 1 ].c_str();
	x = atoi( xValue );
	y = atoi( yValue );
}

//-----------------------------------------------------------------------------------------------
bool IntVec2::operator==( IntVec2 const& compare ) const
{
	return ( x == compare.x && y == compare.y );
}

//-----------------------------------------------------------------------------------------------
bool IntVec2::operator!=( IntVec2 const& compare ) const
{
	return ( x != compare.x || y != compare.y );
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::operator+( IntVec2 const& vecToAdd ) const
{
	return IntVec2( x + vecToAdd.x, y + vecToAdd.y );
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::operator-( IntVec2 const& vecToSubtract ) const
{
	return IntVec2( x - vecToSubtract.x, y - vecToSubtract.y );
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::operator*( float uniformScale ) const
{
	return IntVec2( (int)( x * uniformScale ), (int)( y * uniformScale ) );
}

//-----------------------------------------------------------------------------------------------
IntVec2 const IntVec2::operator*( int uniformScale ) const
{
	return IntVec2( x * uniformScale, y * uniformScale );
}

//-----------------------------------------------------------------------------------------------
void IntVec2::operator=( IntVec2 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::operator+=( IntVec2 const& copyFrom )
{
	x = x + copyFrom.x;
	y = y + copyFrom.y;
}

//-----------------------------------------------------------------------------------------------
void IntVec2::operator-=( IntVec2 const& copyFrom )
{
	x = x - copyFrom.x;
	y = y - copyFrom.y;
}
