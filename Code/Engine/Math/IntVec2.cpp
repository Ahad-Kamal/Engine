#include "IntVec2.hpp"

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
	return 0.f;
}

int IntVec2::GetLengthSquared() const
{
	return 0;
}

int IntVec2::GetTaxicabLength() const
{
	return 0;
}

float IntVec2::GetOrientationDegrees() const
{
	return 0.f;
}

float IntVec2::GetOrientationRadians() const
{
	return 0.f;
}

IntVec2 const IntVec2::GetRotatedBy90Degrees() const
{
	return IntVec2();
}

IntVec2 const IntVec2::GetRotatedByMinus90Degrees() const
{
	return IntVec2();
}

void IntVec2::Rotate90Degrees()
{

}

void IntVec2::RotateMinus90Degrees()
{

}

void IntVec2::operator=( IntVec2 const& copyFrom )
{

}

