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
	float scaledHeight = fabsf( cellHeight * cellAspectScale );
	for( int textIndex = 0; textIndex < text.length(); textIndex++ )
	{
		AABB2 textBox = AABB2( textMins.x, textMins.y, textMins.x + scaledHeight, textMins.y + scaledHeight );
		const SpriteDefinition& glyphSpriteDef = m_fontGlyphsSpriteSheet.GetSpriteDef( text[ textIndex ] );
		AABB2 uvBox = glyphSpriteDef.GetUVs();
		AddVertsForAABB2D( vertexArray, textBox, tint, uvBox );

		if( cellAspectScale >= 0.f )
		{
			textMins.x += scaledHeight;
		}
		else
		{
			textMins.x -= scaledHeight;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void BitmapFont::AddVertsForTextInBox2D( std::vector<Vertex>& verts, std::string const& text, AABB2 const& box, float cellHeight, Rgba8 tint /*= Rgba8::WHITE*/, float cellAspectScale /*= 1.f*/, Vec2 alignment /*= Vec2( .5f, .5f )*/, TextDrawMode mode /*= TextDrawMode::SHRINK_TO_FIT*/, int maxGlyphsToDraw /*= 99999999 */ )
{
	Strings linesOfText = SplitStringOnDelimiter( text, '\n' );
	float scaledHeight = cellHeight * cellAspectScale;

	float boxLength = box.m_maxs.x - box.m_mins.x;
	float boxHeight = box.m_maxs.y - box.m_mins.y;

	float textHeight = static_cast<float>( linesOfText.size() ) * scaledHeight;
	float lineMinY = box.m_mins.y + ( boxHeight - textHeight ) * alignment.y + ( textHeight - scaledHeight );

	if( mode == TextDrawMode::OVERRUN )
	{
		for( int linesIndex = 0; linesIndex < linesOfText.size(); linesIndex++ )
		{
			float lineWidth = GetTextWidth( cellHeight, linesOfText[ linesIndex ], cellAspectScale );
			float lineEmptySpaceX = boxLength - lineWidth;

			float lineMinX = box.m_mins.x + ( lineEmptySpaceX * alignment.x );
			Vec2 lineMins = Vec2( lineMinX, lineMinY );

			AddVertsForText2D( verts, lineMins, cellHeight, linesOfText[ linesIndex ], tint, cellAspectScale );

			lineMinY -= cellAspectScale;
		}
	}
	else if( mode == TextDrawMode::SHRINK_TO_FIT )
	{
		// Shrink Vertically
		if( textHeight > boxHeight )
		{
			float heightRatio = boxHeight / textHeight;
			cellAspectScale *= heightRatio;
			scaledHeight = cellHeight * cellAspectScale;
			textHeight = static_cast<float>( linesOfText.size() ) * scaledHeight;
			lineMinY = box.m_mins.y + ( boxHeight - textHeight ) * alignment.y + ( textHeight - scaledHeight );
		}

		// Shrink Horizontally
		float longestLineWidth = GetLongestLineWidth( linesOfText, cellHeight, cellAspectScale );
		if( longestLineWidth > boxLength )
		{
			float lengthRatio = boxLength / longestLineWidth;
			cellAspectScale *= lengthRatio;
			scaledHeight = cellHeight * cellAspectScale;
		}

		for( int linesIndex = 0; linesIndex < linesOfText.size(); linesIndex++ )
		{
			float lineWidth = GetTextWidth( cellHeight, linesOfText[ linesIndex ], cellAspectScale );
			float lineEmptySpaceX = boxLength - lineWidth;

			float lineMinX = box.m_mins.x + ( lineEmptySpaceX * alignment.x );
			Vec2 lineMins = Vec2( lineMinX, lineMinY );

			AddVertsForText2D( verts, lineMins, cellHeight, linesOfText[ linesIndex ], tint, cellAspectScale );

			lineMinY -= scaledHeight;
		}
	}
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetTextWidth( float cellHeight, std::string const& text, float cellAspectScale /*= 1.f */ )
{
	// tier 1
	return text.size() * cellHeight * cellAspectScale;
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetLongestLineWidth( Strings const& linesOfText, float cellHeight, float cellAspectScale /*= 1.f */ )
{
	int longestLength = 0;
	int longestLengthIndex = -1;

	for( int lineNum = 0; lineNum < linesOfText.size(); lineNum++ )
	{
		if( static_cast<int>( linesOfText[ lineNum ].size() ) > longestLength )
		{
			longestLength = static_cast<int>( linesOfText[ lineNum ].size() );
			longestLengthIndex = lineNum;
		}
	}

	return GetTextWidth( cellHeight, linesOfText[ longestLengthIndex ], cellAspectScale );
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetGlyphAspect( [[maybe_unused]] int glyphUnicode ) const
{
	// tier 1
	return m_fontDefaultAspect;
}