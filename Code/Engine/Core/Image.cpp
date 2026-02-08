#include "Engine/Core/Image.hpp"
#include "Engine/Core//Rgba8.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

#define STB_IMAGE_IMPLEMENTATION // Exactly one .CPP (this Image.cpp) should #define this before #including stb_image.h
#include "ThirdParty/stb/stb_image.h"


//-----------------------------------------------------------------------------------------------
Image::Image()
{

}

//-----------------------------------------------------------------------------------------------
Image::~Image()
{

}

//-----------------------------------------------------------------------------------------------
Image::Image( char const* imageFilePath )
{
	m_imageFilePath = imageFilePath;
	int	bytesPerTexel = 0;
	stbi_set_flip_vertically_on_load( 1 ); // We prefer uvTexCoords has origin (0,0) at BOTTOM LEFT
	unsigned char* imageDataBytes = stbi_load( imageFilePath, &m_dimensions.x, &m_dimensions.y, &bytesPerTexel, 0 );
	
	GUARANTEE_OR_DIE( imageDataBytes != nullptr, Stringf( "Failed to load image \"%s\"", imageFilePath ) );
	GUARANTEE_OR_DIE( bytesPerTexel == 3 || bytesPerTexel == 4, Stringf( "Can't load image from file %s; only has %i components; we only support 3 or 4", imageFilePath, bytesPerTexel ) );
	
	int numTexels = m_dimensions.x * m_dimensions.y;
	m_texelsData.resize( numTexels );

	for( int texelIndex = 0; texelIndex < numTexels; texelIndex++ )
	{
		Rgba8& texel = m_texelsData[ texelIndex ];
		texel.r = imageDataBytes[ texelIndex * bytesPerTexel ];
		texel.g = imageDataBytes[ ( texelIndex * bytesPerTexel ) + 1 ];
		texel.b = imageDataBytes[ ( texelIndex * bytesPerTexel ) + 2 ];
		texel.a = ( bytesPerTexel == 3 ) ? 255 : imageDataBytes[ ( texelIndex * bytesPerTexel ) + 3 ];
	}

	stbi_image_free( imageDataBytes );
}

//-----------------------------------------------------------------------------------------------
Image::Image( IntVec2 size, Rgba8 color )
	:	m_dimensions( size )
{
	for( unsigned int index = 0; index < m_texelsData.size(); index++ )
	{
		m_texelsData[ index ] = color;
	}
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
const void* Image::GetRawData() const
{
	return &m_texelsData;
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
