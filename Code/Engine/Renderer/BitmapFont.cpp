#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/Mat44.hpp"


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
	for( unsigned  int textIndex = 0; textIndex < text.length(); textIndex++ )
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
	IntVec2 numGlyphsAndNewLines = CalculateGlyphNum( text );
	Strings linesOfText;

	if( numGlyphsAndNewLines.x > maxGlyphsToDraw )
	{
		std::string newString = text;
		int glyphNum = 0;
		for( unsigned int glyphIndex = 0; glyphIndex < text.size(); glyphIndex++ )
		{
			if( glyphNum >= maxGlyphsToDraw && newString[ glyphIndex ] != '\n' )
			{
				newString[ glyphIndex ] = ' ';
			}
			else if( newString[ glyphIndex ] != '\n' )
			{
				glyphNum++;
			}
		}

		linesOfText = SplitStringOnDelimiter( newString, '\n' );
	}
	else
	{
		linesOfText = SplitStringOnDelimiter( text, '\n' );
	}

	float scaledHeight = cellHeight * cellAspectScale;

	float boxLength = box.m_maxs.x - box.m_mins.x;
	float boxHeight = box.m_maxs.y - box.m_mins.y;

	float textHeight = static_cast<float>( linesOfText.size() ) * scaledHeight;
	float lineMinY = box.m_mins.y + ( boxHeight - textHeight ) * alignment.y + ( textHeight - scaledHeight );

	if( mode == TextDrawMode::OVERRUN )
	{
		for( unsigned int linesIndex = 0; linesIndex < linesOfText.size(); linesIndex++ )
		{
			float lineWidth = GetTextWidth( cellHeight, linesOfText[ linesIndex ], cellAspectScale );
			float lineEmptySpaceX = boxLength - lineWidth;

			float lineMinX = box.m_mins.x + ( lineEmptySpaceX * alignment.x );
			Vec2 lineMins = Vec2( lineMinX, lineMinY );

			AddVertsForText2D( verts, lineMins, cellHeight, linesOfText[ linesIndex ], tint, cellAspectScale );

			lineMinY -= scaledHeight;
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

		for( unsigned int linesIndex = 0; linesIndex < linesOfText.size(); linesIndex++ )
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
void BitmapFont::AddVertsForText3DAtOriginXForward( VertexList& verts, Vec3 const& textCenter, float cellHeight, std::string const& text, Rgba8 const& tint /*= Rgba8::WHITE*/, float cellAspect /*= 1.f*/, [[maybe_unused]] Vec2 const& alignment /*= Vec2( 0.5f, 0.5f )*/, [[maybe_unused]] int maxGlyphsToDraw /*= 999 */ )
{
	AddVertsForText2D( verts, Vec2( textCenter ), cellHeight, text, tint, cellAspect );

	float floats[ 16 ] = { 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.f };
	Mat44 swizzleMatrix = Mat44( floats );

	float xTranslation = ( static_cast<float>( text.size() ) * cellHeight * cellAspect ) * 0.5f;
	float yTranslation = cellHeight * cellAspect * 0.5f;

	Vec2 translation = Vec2( -xTranslation, -yTranslation );
	swizzleMatrix.AppendTranslation2D( translation );

	TransformVertexArray3D( verts, swizzleMatrix );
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
	int longestLengthIndex = 0;

	for( unsigned int lineIndex = 0; lineIndex < linesOfText.size(); lineIndex++ )
	{
		if( static_cast<int>( linesOfText[ lineIndex ].size() ) > longestLength )
		{
			longestLength = static_cast<int>( linesOfText[ lineIndex ].size() );
			longestLengthIndex = lineIndex;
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

//-----------------------------------------------------------------------------------------------
IntVec2 BitmapFont::CalculateGlyphNum( std::string const& text ) // x = Number of Glyphs, y = Number of New Line Characters
{
	int glyphNum = 0;
	int newLineNum = 0;

	for( unsigned int glyphIndex = 0; glyphIndex < text.size(); glyphIndex++ )
	{
		if( text[ glyphIndex ] != '\n' )
		{
			glyphNum++;
		}
		else
		{
			newLineNum++;
		}
	}

	return IntVec2( glyphNum, newLineNum );
}
