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

	float boxLength = box.m_maxs.x - box.m_mins.x;
	float boxHeight = box.m_maxs.y - box.m_mins.y;
	Vec2 boxDimensions = Vec2( boxLength, boxHeight );

	Vec2 textMins = GetTextMins( linesOfText, box, alignment, cellHeight, cellAspectScale );	

	if( mode == TextDrawMode::OVERRUN )
	{
		for( int linesIndex = 0; linesIndex < linesOfText.size(); linesIndex++ )
		{
			// Left Alignment
			if( alignment.x <= 0.f )
			{
				AddVertsForText2D( verts, textMins, cellHeight, linesOfText[ linesIndex ], tint, cellAspectScale);
			}
			// Right Alignment
			else if( alignment.x >= 1.f )
			{
				reverse( linesOfText[ linesIndex ].begin(), linesOfText[ linesIndex ].end() );
				AddVertsForText2D( verts, textMins, cellHeight, linesOfText[ linesIndex ], tint, -cellAspectScale);
			}
			// Center Alignment
			else
			{
				// Split String in Half
				int textLength = static_cast<int>( linesOfText[ linesIndex ].size() );
				std::string leftText = linesOfText[ linesIndex ].substr( 0, textLength / 2 );
				int restLength = static_cast<int>( linesOfText[ linesIndex ].size() ) - ( textLength / 2 );
				std::string rightText = linesOfText[ linesIndex ].substr( textLength / 2, restLength );

				// Add Verts for Left Half
				reverse( leftText.begin(), leftText.end() );
				AddVertsForText2D( verts, textMins, cellHeight, leftText, tint, -cellAspectScale);

				// Add Verts for Right Half
				Vec2 newMins = Vec2( textMins.x + ( cellHeight * cellAspectScale ), textMins.y );
				AddVertsForText2D( verts, newMins, cellHeight, rightText, tint, cellAspectScale);
			}
			textMins.y -= cellHeight * cellAspectScale;
		}
	}
	else if( mode == TextDrawMode::SHRINK_TO_FIT )
	{
		// Shrink Vertically
		float textHeight = cellHeight * cellAspectScale * static_cast<float>( linesOfText.size() );

		//int longestLineIndex = GetLongestLineIndex( linesOfText );	
	}
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetTextWidth( float cellHeight, std::string const& text, float cellAspectScale /*= 1.f */ )
{
	// tier 1
	return text.size() * cellHeight * cellAspectScale;
}

//-----------------------------------------------------------------------------------------------
int BitmapFont::GetLongestLineIndex( std::vector< std::string > const& linesOfText )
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

	return longestLengthIndex;
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetGlyphAspect( [[maybe_unused]] int glyphUnicode ) const
{
	// tier 1
	return m_fontDefaultAspect;
}

//-----------------------------------------------------------------------------------------------
Vec2 BitmapFont::GetTextMins( Strings& linesOfText, AABB2 const& box, Vec2 alignment, float cellHeight, float cellAspectScale  )
{
	float textMinX = 0;
	float textMinY = 0;
	float boxLength = box.m_maxs.x - box.m_mins.x;
	float boxHeight = box.m_maxs.y - box.m_mins.y;

	// Left Aligned X
	if( alignment.x <= 0.f )
	{
		textMinX = box.m_mins.x + ( boxLength * alignment.x );
	}
	// Right Aligned X
	else if( alignment.x >= 1.f )
	{
		textMinX = box.m_mins.x + ( boxLength * alignment.x );
		textMinX -= cellHeight * cellAspectScale;
	}
	// Center Aligned X
	else
	{
		textMinX = box.m_mins.x + ( boxLength * alignment.x );
		textMinX -= ( cellHeight * cellAspectScale ) * ( ( static_cast<float>( linesOfText[ 0 ].size() ) * 0.5f ) - 1.f );

	}

	// Bottom Aligned
	if( alignment.y < 0.5f )
	{
		textMinY = box.m_mins.y + ( boxHeight * alignment.y );
		textMinY += static_cast<float>( linesOfText.size() - 1 ) * cellHeight * cellAspectScale;
	}

	return Vec2( textMinX, textMinY );
}
