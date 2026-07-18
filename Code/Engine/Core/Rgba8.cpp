#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/MathUtils.hpp"


//-----------------------------------------------------------------------------------------------
Rgba8::Rgba8()
{
	r = static_cast<unsigned char>( 255 );
	g = static_cast<unsigned char>( 255 );
	b = static_cast<unsigned char>( 255 );
	a = static_cast<unsigned char>( 255 );
}

//-----------------------------------------------------------------------------------------------
Rgba8::Rgba8(unsigned redByte, unsigned greenByte, unsigned blueByte, unsigned alphaByte/*=255 */)
{
	r = static_cast<unsigned char>(redByte);
	g = static_cast<unsigned char>(greenByte);
	b = static_cast<unsigned char>(blueByte);
	a = static_cast<unsigned char>(alphaByte);
}

//-----------------------------------------------------------------------------------------------
Rgba8 const Rgba8::MakeFromText( char const* text )
{
	std::vector<std::string> splitText = SplitStringOnDelimiter( text, ',' );
	GUARANTEE_OR_DIE( ( splitText.size() == 3 || splitText.size() == 4 ), "Error Rgba8 SetFromText: invalid input" );

	int redValue = std::stoi( splitText[ 0 ] );
	int greenValue = std::stoi( splitText[ 1 ] );
	int blueValue = std::stoi( splitText[ 2 ] );

	unsigned char newR = static_cast<unsigned char>( redValue );
	unsigned char newG = static_cast<unsigned char>( greenValue );
	unsigned char newB = static_cast<unsigned char>( blueValue );
	unsigned char newA;

	if( splitText.size() == 3 )
	{
		newA = 255;
	
	}
	else
	{
		int alphaValue = std::stoi( splitText[ 3 ] );
		newA = static_cast<unsigned char>( alphaValue );
	}

	return Rgba8( newR, newG, newB, newA );
}

//-----------------------------------------------------------------------------------------------
void Rgba8::ScaleColor( float colorMultiplier )
{
	r = static_cast<unsigned char> ( colorMultiplier * static_cast<float>( r ) );
	g = static_cast<unsigned char> ( colorMultiplier * static_cast<float>( g ) );
	b = static_cast<unsigned char> ( colorMultiplier * static_cast<float>( b ) );
}

//-----------------------------------------------------------------------------------------------
void Rgba8::ScaleAlpha( float alphaMultiplier )
{
	a = static_cast<unsigned char> ( alphaMultiplier * static_cast<float>( a ) );
}

//-----------------------------------------------------------------------------------------------
void Rgba8::SetFromText( char const* text )
{
	std::vector<std::string> splitText = SplitStringOnDelimiter( text, ',' );
	GUARANTEE_OR_DIE( ( splitText.size() == 3 || splitText.size() == 4 ), "Error Rgba8 SetFromText: invalid input" );

	int redValue = std::stoi( splitText[ 0 ] );
	int greenValue = std::stoi( splitText[ 1 ] );
	int blueValue = std::stoi( splitText[ 2 ] );

	r = static_cast<unsigned char>( redValue );
	g = static_cast<unsigned char>( greenValue );
	b = static_cast<unsigned char>( blueValue );

	if( splitText.size() == 3 )
	{
		a = 255;
	}
	else
	{
		int alphaValue = std::stoi( splitText[ 3 ] );
		a = static_cast<unsigned char>( alphaValue );
	}
}

//-----------------------------------------------------------------------------------------------
void Rgba8::GetAsFloats( float* colorAsFloats ) const
{
	colorAsFloats[ 0 ] = RangeMap( static_cast<float>( r ), 0.f, 255.f, 0.f, 1.f );
	colorAsFloats[ 1 ] = RangeMap( static_cast<float>( g ), 0.f, 255.f, 0.f, 1.f );
	colorAsFloats[ 2 ] = RangeMap( static_cast<float>( b ), 0.f, 255.f, 0.f, 1.f );
	colorAsFloats[ 3 ] = RangeMap( static_cast<float>( a ), 0.f, 255.f, 0.f, 1.f );
}

//-----------------------------------------------------------------------------------------------
Rgba8 Rgba8::InterpolateValues( Rgba8 start, Rgba8 end, float fractionOfEnd )
{
	float newR = Interpolate( NormalizeByte( start.r ), NormalizeByte( end.r ), fractionOfEnd );
	float newG = Interpolate( NormalizeByte( start.g ), NormalizeByte( end.g ), fractionOfEnd );
	float newB = Interpolate( NormalizeByte( start.b ), NormalizeByte( end.b ), fractionOfEnd );
	float newA = Interpolate( NormalizeByte( start.a ), NormalizeByte( end.a ), fractionOfEnd );
	return Rgba8( DenormalizeByte( newR ), DenormalizeByte( newG ), DenormalizeByte( newB ), DenormalizeByte( newA) );
}

//-----------------------------------------------------------------------------------------------
float Rgba8::NormalizeByte( unsigned char value )
{
	return RangeMapClamped( static_cast<float>( value ), 0.f, 255.f, 0.f, 1.f );
}

//-----------------------------------------------------------------------------------------------
unsigned char Rgba8::DenormalizeByte( float value )
{
	return static_cast<unsigned char>( RangeMapClamped( value, 0.f, 1.f, 0.f, 255.f ) );
}

//-----------------------------------------------------------------------------------------------
const Rgba8 Rgba8::TRANSPARENT_WHITE = Rgba8( 255, 255, 255, 100 );
const Rgba8 Rgba8::TRANSPARENT_BLACK = Rgba8( 0, 0, 0, 100 );
const Rgba8 Rgba8::WHITE = Rgba8( 255, 255, 255 );
const Rgba8 Rgba8::BLACK = Rgba8( 0, 0, 0 );
const Rgba8 Rgba8::LIGHT_GREY = Rgba8( 179, 179, 179 );
const Rgba8 Rgba8::GREY = Rgba8( 127, 127, 127 );
const Rgba8 Rgba8::DARK_GREY = Rgba8( 77, 77, 77 );
const Rgba8 Rgba8::RED = Rgba8( 255, 0, 0 );
const Rgba8 Rgba8::GREEN = Rgba8( 0, 255, 0 );
const Rgba8 Rgba8::BLUE = Rgba8( 0, 0, 255 );
const Rgba8 Rgba8::YELLOW = Rgba8( 255, 255, 0 );
const Rgba8 Rgba8::CYAN = Rgba8( 0, 255, 255 );
const Rgba8 Rgba8::MAGENTA = Rgba8( 255, 0, 255 );
const Rgba8 Rgba8::ORANGE = Rgba8( 255, 102, 0 );
const Rgba8 Rgba8::PURPLE = Rgba8( 153, 0, 255 );
const Rgba8 Rgba8::BROWN = Rgba8( 128, 64, 0 );
const Rgba8 Rgba8::NORMAL = Rgba8( 127, 127, 255 );
const Rgba8 Rgba8::TANGENT = Rgba8( 255, 127, 127 );
const Rgba8 Rgba8::BITANGENT = Rgba8( 127, 255, 127 );
const Rgba8 Rgba8::NEG_NORMAL = Rgba8( 127, 127, 0 );
const Rgba8 Rgba8::NEG_TANGENT = Rgba8( 0, 127, 127 );
const Rgba8 Rgba8::NEG_BITANGENT = Rgba8( 127, 0, 127 );

bool Rgba8::operator==( Rgba8 const& compare ) const
{
	return( r == compare.r && g == compare.g && b == compare.b && a == compare.a );
}

bool Rgba8::operator!=( Rgba8 const& compare ) const
{
	return( r != compare.r || g != compare.g || b != compare.b || a != compare.a );
}