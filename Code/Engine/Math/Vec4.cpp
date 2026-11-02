#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/MathUtils.hpp"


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
Vec4::Vec4( Rgba8 color )
{
	x = RangeMapClamped( static_cast<float>( color.r ), 0.f, 255.f, 0.f, 1.f );
	y = RangeMapClamped( static_cast<float>( color.g ), 0.f, 255.f, 0.f, 1.f );
	z = RangeMapClamped( static_cast<float>( color.b ), 0.f, 255.f, 0.f, 1.f );
	w = RangeMapClamped( static_cast<float>( color.a ), 0.f, 255.f, 0.f, 1.f );
}

//-----------------------------------------------------------------------------------------------
Vec4 Vec4::ConvertFromColor()
{
	Vec4 values;
	values.x = RangeMapClamped( static_cast<float>( x ), 0.f, 255.f, 0.f, 1.f );
	values.y = RangeMapClamped( static_cast<float>( y ), 0.f, 255.f, 0.f, 1.f );
	values.z = RangeMapClamped( static_cast<float>( z ), 0.f, 255.f, 0.f, 1.f );
	values.w = RangeMapClamped( static_cast<float>( w ), 0.f, 255.f, 0.f, 1.f );
	return values;
}

//-----------------------------------------------------------------------------------------------
Vec4 const Vec4::operator+( Vec4 const& vecToAdd ) const
{
	return Vec4( x + vecToAdd.x, y + vecToAdd.y, z + vecToAdd.z, w + vecToAdd.w );
}

//-----------------------------------------------------------------------------------------------
Vec4 const Vec4::operator-( Vec4 const& vecToSubtract ) const
{
	return Vec4( x - vecToSubtract.x, y - vecToSubtract.y, z - vecToSubtract.z, w - vecToSubtract.w );
}

//-----------------------------------------------------------------------------------------------
Vec4 const Vec4::operator*( float uniformScale ) const
{
	return Vec4( x * uniformScale, y * uniformScale, z * uniformScale, w * uniformScale );
}

//-----------------------------------------------------------------------------------------------
Vec4 const Vec4::operator*( Vec4 const& vecToMultiply ) const
{
	return Vec4( x * vecToMultiply.x, y * vecToMultiply.y, z * vecToMultiply.z, w * vecToMultiply.w );
}

//-----------------------------------------------------------------------------------------------
void Vec4::operator+=( Vec4 const& vecToAdd )
{
	x += vecToAdd.x;
	y += vecToAdd.y;
	z += vecToAdd.z;
	w += vecToAdd.w;
}

//-----------------------------------------------------------------------------------------------
void Vec4::operator-=( Vec4 const& vecToSubtract )
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
	z -= vecToSubtract.z;
	w -= vecToSubtract.w;
}

//-----------------------------------------------------------------------------------------------
void Vec4::operator*=( const float uniformScale )
{
	x *= uniformScale;
	y *= uniformScale;
	z *= uniformScale;
	w *= uniformScale;
}

//-----------------------------------------------------------------------------------------------
void Vec4::operator*=( Vec4 const& vecToMultiply )
{
	x *= vecToMultiply.x;
	y *= vecToMultiply.y;
	z *= vecToMultiply.z;
	w *= vecToMultiply.w;
}

//-----------------------------------------------------------------------------------------------
void Vec4::operator=( Vec4 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
	w = copyFrom.w;
}

//-----------------------------------------------------------------------------------------------
bool Vec4::operator==( Vec4 const& compare ) const
{
	return ( x == compare.x && y == compare.y && z == compare.z && w == compare.w );
}