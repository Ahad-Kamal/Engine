#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Core/VertexUtils.hpp"

BitmapFont::BitmapFont( char const* fontFilePathNameWithNoExtension, Texture& fontTexture )
	:	m_fontGlyphsSpriteSheet( fontTexture, IntVec2( 16, 16 ) )
	,	m_fontFilePathNameWithNoExtension( fontFilePathNameWithNoExtension )
{

}

Texture& BitmapFont::GetTexture()
{
	return m_fontGlyphsSpriteSheet.GetTexture();
}

void BitmapFont::AddVertsForText2D( std::vector<Vertex>& vertexArray, Vec2 textMins, float cellHeight, std::string const& text, Rgba8 tint /*= Rgba8()*/, [[maybe_unused]] float cellAspectScale /*= 1.f */ )
{
	// tier 1
	for( int textIndex = 0; textIndex < text.length(); textIndex++ )
	{
		AABB2 textBox = AABB2( textMins.x, textMins.y, textMins.x + cellHeight, textMins.y + cellHeight );
		const SpriteDefinition& glyphSpriteDef = m_fontGlyphsSpriteSheet.GetSpriteDef( text[ textIndex ] );
		AABB2 uvBox = glyphSpriteDef.GetUVs();
		AddVertsForAABB2D( vertexArray, textBox, tint, uvBox );
		textMins.x += cellHeight;
	}
}

float BitmapFont::GetTextWidth( [[maybe_unused]] float cellHeight, std::string const& text, [[maybe_unused]] float cellAspectScale /*= 1.f */ )
{
	// tier 1
	return text.length() * m_fontDefaultAspect;
}

float BitmapFont::GetGlyphAspect( [[maybe_unused]] int glyphUnicode ) const
{
	// tier 1
	return m_fontDefaultAspect;
}

