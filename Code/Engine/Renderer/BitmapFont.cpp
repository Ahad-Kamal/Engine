#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/StringUtils.hpp"


//-----------------------------------------------------------------------------------------------
BitmapFont::BitmapFont( char const* fontFilePathNameWithNoExtension, Texture& fontTexture )
	:	m_fontGlyphsSpriteSheet( fontTexture, IntVec2( 16, 16 ) )
	,	m_fontFilePathNameWithNoExtension( fontFilePathNameWithNoExtension )
{
}

//-----------------------------------------------------------------------------------------------
Texture& BitmapFont::GetTexture()
{
	return m_fontGlyphsSpriteSheet.GetTexture();
}

//-----------------------------------------------------------------------------------------------
void BitmapFont::AddVertsForText2D( std::vector<Vertex>& vertexArray, Vec2 textMins, float cellHeight, std::string const& text, Rgba8 tint /*= Rgba8()*/, float cellAspectScale /*= 1.f */ )
{
	// tier 1
	float scaledHeight = cellHeight * cellAspectScale;
	for( int textIndex = 0; textIndex < text.length(); textIndex++ )
	{
		AABB2 textBox = AABB2( textMins.x, textMins.y, textMins.x + scaledHeight, textMins.y + scaledHeight );
		const SpriteDefinition& glyphSpriteDef = m_fontGlyphsSpriteSheet.GetSpriteDef( text[ textIndex ] );
		AABB2 uvBox = glyphSpriteDef.GetUVs();
		AddVertsForAABB2D( vertexArray, textBox, tint, uvBox );
		textMins.x += scaledHeight;
	}
}

//-----------------------------------------------------------------------------------------------
void BitmapFont::AddVertsForTextInBox2D( std::vector<Vertex>& verts, std::string const& text, AABB2 const& box, float cellHeight, Rgba8 tint /*= Rgba8::WHITE*/, float cellAspectScale /*= 1.f*/, Vec2 alignment /*= Vec2( .5f, .5f )*/, TextDrawMode mode /*= TextDrawMode::SHRINK_TO_FIT*/, int maxGlyphsToDraw /*= 99999999 */ )
{
	Strings linesOfText = SplitStringOnDelimiter( text, '\n' );

	float boxLength = box.m_maxs.x - box.m_mins.x;
	float boxHeight = box.m_maxs.y - box.m_mins.y;

	float textMinX = box.m_mins.x + ( boxLength * alignment.x );
	float textMinY = box.m_mins.y + ( boxHeight * alignment.y );
	Vec2 textMins = Vec2( textMinX, textMinY );

	if( mode == TextDrawMode::OVERRUN )
	{
		for( int linesIndex = 0; linesIndex < linesOfText.size(); linesIndex++ )
		{
			AddVertsForText2D( verts, textMins, cellHeight, linesOfText[ linesIndex ], tint, cellAspectScale);
			textMins.y -= cellHeight * cellAspectScale;
		}
	}
	else if( mode == TextDrawMode::SHRINK_TO_FIT )
	{
		int longestLineIndex = GetLongestLineIndex( linesOfText );	
	}
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetTextWidth( float cellHeight, std::string const& text, float cellAspectScale /*= 1.f */ )
{
	// tier 1
	return text.length() * cellHeight * cellAspectScale;
}

//-----------------------------------------------------------------------------------------------
int BitmapFont::GetLongestLineIndex( std::vector< std::string > const& linesOfText )
{
	int longestLength = 0;
	int longestLengthIndex = -1;

	for( int lineNum = 0; lineNum < linesOfText.size(); lineNum++ )
	{
		if( linesOfText[ lineNum ].length() > longestLength )
		{
			longestLength = linesOfText[ lineNum ].length();
			longestLengthIndex = lineNum;
		}
	}

	return longestLengthIndex;
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetGlyphAspect( [[maybe_unused]] int glyphUnicode ) const
{
	// tier 1
	return m_fontDefaultAspect;
}

