#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"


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
