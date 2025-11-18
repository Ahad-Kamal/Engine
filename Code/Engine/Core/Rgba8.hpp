#pragma once

struct Rgba8
{
public:
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;

	void ScaleAlpha( float alphaMultiplier );
	void SetFromText( char const* text );

public:
	Rgba8();
	explicit Rgba8( unsigned redByte, unsigned greenByte, unsigned blueByte, unsigned alphaByte=255 );
	~Rgba8() = default;
};