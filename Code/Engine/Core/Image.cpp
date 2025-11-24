#include "Engine/Core/Image.hpp"
#include "Engine/Core//Rgba8.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

#define STB_IMAGE_IMPLEMENTATION // Exactly one .CPP (this Image.cpp) should #define this before #including stb_image.h
#include "ThirdParty/stb/stb_image.h"

//-----------------------------------------------------------------------------------------------
Image::Image( char const* imageFilePath )
{
	m_imageFilePath = imageFilePath;
	int numComponents = 0;
	unsigned char* imageDataBytes = stbi_load( imageFilePath, &m_dimensions.x, &m_dimensions.y, &numComponents, 0 );
	
	GUARANTEE_OR_DIE( imageDataBytes != nullptr, Stringf( "Failed to load image \"%s\"", imageFilePath ) );
	GUARANTEE_OR_DIE( numComponents == 3 || numComponents == 4, Stringf( "Can't load image from file %s; only has %i components; we only support 3 or 4", imageFilePath, numComponents ) );
	
	int numTexels = m_dimensions.x * m_dimensions.y;
	m_texelsData.resize( numTexels );

	for( int texelIndex = 0; texelIndex < numTexels; texelIndex++ )
	{
		Rgba8& texel = m_texelsData[ texelIndex ];
		texel.r = imageDataBytes[ texelIndex * numComponents ];
		texel.g = imageDataBytes[ ( texelIndex * numComponents ) + 1 ];
		texel.b = imageDataBytes[ ( texelIndex * numComponents ) + 2 ];
		texel.a = ( numComponents == 3 ) ? 255 : imageDataBytes[ ( texelIndex * numComponents ) + 3 ];
	}

	stbi_image_free( imageDataBytes );
}

//-----------------------------------------------------------------------------------------------
std::string	const& Image::GetImageFilePath() const
{
	return m_imageFilePath;
}

//-----------------------------------------------------------------------------------------------
IntVec2 Image::GetDimensions() const
{
	return m_dimensions;
}

//-----------------------------------------------------------------------------------------------
Rgba8 Image::GetTexelColor( IntVec2 const& texelCoords ) const
{
	int index = ( texelCoords.y * m_dimensions.x ) + texelCoords.x;
	return m_texelsData[ index ];
}

//-----------------------------------------------------------------------------------------------
void Image::SetTexelColor( IntVec2 const& texelCoords, Rgba8 const& newColor )
{
	int index = ( texelCoords.y * m_dimensions.x ) + texelCoords.x;
	m_texelsData[ index ] = newColor;
}
