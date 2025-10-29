#include <math.h>
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/MathUtils.hpp"

IntVec2::IntVec2( IntVec2 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}

IntVec2::IntVec2( int initialX, int initialY )
{
	x = initialX;
	y = initialY;
}

float IntVec2::GetLength() const
{
	float length = sqrtf( ( static_cast<float>( x ) * static_cast<float>( x ) ) + ( static_cast<float>( y ) * static_cast<float>( y ) ) );
	return length;
}

int IntVec2::GetLengthSquared() const
{
	int lengthSquared = ( x * x ) + ( y * y );
	return lengthSquared;
}

int IntVec2::GetTaxicabLength() const
{
	return abs( x ) + abs( y );
}

float IntVec2::GetOrientationDegrees() const
{
	float orientation = Atan2Degrees( static_cast<float>( y ), static_cast<float>( x ) );
	return orientation;
}

float IntVec2::GetOrientationRadians() const
{
	float orientation = Atan2Degrees( static_cast<float>( y ), static_cast<float>( x ) );
	return ConvertDegreesToRadians( orientation );
}

IntVec2 const IntVec2::GetRotatedBy90Degrees() const
{
	return IntVec2( -y, x );
}

IntVec2 const IntVec2::GetRotatedByMinus90Degrees() const
{
	return IntVec2( y, -x );
}

void IntVec2::Rotate90Degrees()
{
	int temp = x;
	x = -y;
	y = temp;
	return;
}

void IntVec2::RotateMinus90Degrees()
{
	int temp = x;
	x = y;
	y = -temp;
	return;
}

IntVec2 const IntVec2::operator+( IntVec2 const& vecToAdd ) const
{
	return IntVec2( x + vecToAdd.x, y + vecToAdd.y );
}

void IntVec2::operator=( IntVec2 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}

