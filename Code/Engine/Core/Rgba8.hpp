#pragma once
#include "Engine/Math/Vec3.hpp"

struct Rgba8
{
public:
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;

	// Static methods (creation functions)
	static Rgba8 const MakeFromText( char const* text );
	static Rgba8 InterpolateValues( Rgba8 start, Rgba8 end, float fractionOfEnd );
	static float NormalizeByte( unsigned char value );
	static unsigned char DenormalizeByte( float value );

	void ScaleColor( float colorMultiplier );
	void ScaleAlpha( float alphaMultiplier );
	void SetFromText( char const* text );
	void GetAsFloats( float* colorAsFloats ) const;

	static const Rgba8 TRANSPARENT_WHITE;
	static const Rgba8 TRANSPARENT_BLACK;
	static const Rgba8 WHITE;
	static const Rgba8 BLACK;
	static const Rgba8 LIGHT_GREY;
	static const Rgba8 GREY;
	static const Rgba8 DARK_GREY;
	static const Rgba8 RED;
	static const Rgba8 GREEN;
	static const Rgba8 BLUE;
	static const Rgba8 YELLOW;
	static const Rgba8 CYAN;
	static const Rgba8 MAGENTA;
	static const Rgba8 ORANGE;
	static const Rgba8 PURPLE;
	static const Rgba8 BROWN;
	static const Rgba8 NORMAL;
	static const Rgba8 TANGENT;
	static const Rgba8 BITANGENT;
	static const Rgba8 NEG_NORMAL;
	static const Rgba8 NEG_TANGENT;
	static const Rgba8 NEG_BITANGENT;

	// Operators
	bool		operator==( Rgba8 const& compare ) const;
	bool		operator!=( Rgba8 const& compare ) const;

public:
	Rgba8();
	explicit Rgba8( unsigned redByte, unsigned greenByte, unsigned blueByte, unsigned alphaByte=255 );
	~Rgba8() = default;
};