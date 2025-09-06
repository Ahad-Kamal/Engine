#include "Engine/Core/Rgba8.hpp"

Rgba8::Rgba8()
{
	r = '255';
	g = '255';
	b = '255';
	a = '255';
}

Rgba8::Rgba8(unsigned redByte, unsigned greenByte, unsigned blueByte, unsigned alphaByte/*=255 */)
{
	r = redByte;
	g = greenByte;
	b = blueByte;
	a = alphaByte;
}
