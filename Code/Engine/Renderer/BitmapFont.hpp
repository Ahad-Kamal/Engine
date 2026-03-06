#pragma once
#include <vector>
#include <string>
#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Core/Rgba8.hpp"

//-----------------------------------------------------------------------------------------------
struct Vec2;
struct Vertex;
class Texture;
typedef  std::vector<Vertex> VertexList;

//-----------------------------------------------------------------------------------------------
enum class TextDrawMode
{
	SHRINK_TO_FIT,
	OVERRUN
};

//-----------------------------------------------------------------------------------------------
typedef std::vector< std::string >	Strings; 

//------------------------------------------------------------------------------------------------
class BitmapFont
{
	friend class Renderer; // Only the Renderer can create new BitmapFont objects!

private:
	BitmapFont( char const* fontFilePathNameWithNoExtension, Texture& fontTexture );

public:
	Texture& GetTexture();

	void AddVertsForText2D( std::vector<Vertex>& vertexArray, Vec2 textMins,
		float cellHeight, std::string const& text, Rgba8 tint = Rgba8(), float cellAspectScale = 1.f );

	// Adds verts for the just the text
	void AddVertsForTextInBox2D( std::vector<Vertex>& verts, std::string const& text, AABB2 const& box, float cellHeight, Rgba8 tint = Rgba8(),
		float cellAspectScale = 1.f, Vec2 alignment = Vec2( 0.5f, 0.5f ), TextDrawMode mode = TextDrawMode::SHRINK_TO_FIT, int maxGlyphsToDraw = 99999999 );
	void AddVertsForText3DAtOriginXForward( VertexList& verts, Vec3 const& textCenter, float cellHeight, std::string const& text, Rgba8 const& tint = Rgba8::WHITE,
		float cellAspect = 1.f, Vec2 const& alignment = Vec2( 0.5f, 0.5f ), int maxGlyphsToDraw = 999 );

	float GetTextWidth( float cellHeight, std::string const& text, float cellAspectScale = 1.f );

protected:
	float GetLongestLineWidth( Strings const& linesOfText, float cellHeight, float cellAspectScale = 1.f );
	float GetGlyphAspect( int glyphUnicode ) const; // For now this will always return m_fontDefaultAspect
	IntVec2  CalculateGlyphNum( std::string const& text ); // x = Number of Glyphs, y = Number of New Line Characters

protected:
	std::string	m_fontFilePathNameWithNoExtension;
	SpriteSheet	m_fontGlyphsSpriteSheet;
	float		m_fontDefaultAspect = 1.0f; // For basic (tier 1) fonts, set this to the aspect of the sprite sheet texture
};
