#include "Engine/Math/Vec4.hpp"


//-----------------------------------------------------------------------------------------------
Vec4::Vec4( Vec4 const& copyFrom )
	:	x( copyFrom.x )
	,	y( copyFrom.y )
	,	z( copyFrom.z )
	,	w( copyFrom.w )
{
}

//-----------------------------------------------------------------------------------------------
Vec4::Vec4( float initialX, float initialY, float initialZ, float initialW )
	: x( initialX )
	, y( initialY )
	, z( initialZ )
	, w( initialW )
{
}

//-----------------------------------------------------------------------------------------------
bool Vec4::operator==( Vec4 const& compare ) const
{
	return ( x == compare.x && y == compare.y && z == compare.z && w == compare.w );
}