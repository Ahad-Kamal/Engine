#include "Engine/Core/Rgba8.hpp"

Rgba8::Rgba8()
{
	r = static_cast<unsigned char>('255');
	g = static_cast<unsigned char>('255');
	b = static_cast<unsigned char>('255');
	a = static_cast<unsigned char>('255');
}

Rgba8::Rgba8(unsigned redByte, unsigned greenByte, unsigned blueByte, unsigned alphaByte/*=255 */)
{
	r = static_cast<unsigned char>(redByte);
	g = static_cast<unsigned char>(greenByte);
	b = static_cast<unsigned char>(blueByte);
	a = static_cast<unsigned char>(alphaByte);
}

void Rgba8::ScaleAlpha( float alphaMultiplier )
{
	a = static_cast<unsigned char> ( alphaMultiplier * static_cast<float>( a ) );
}
