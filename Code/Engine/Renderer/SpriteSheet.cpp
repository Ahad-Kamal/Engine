#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/SpriteDefinition.hpp"


SpriteSheet::SpriteSheet( Texture& texture, IntVec2 const& spriteGridLayout )
	:	m_texture( texture )
{
	int numSprites = spriteGridLayout.x * spriteGridLayout.y;
	m_spriteDefs.resize( numSprites );

	for( int spriteY = 0; spriteY < spriteGridLayout.y; spriteY++ )
	{
		for( int spriteX = 0; spriteX < spriteGridLayout.x; spriteX++ )
		{
			int spriteIndex = spriteX + ( spriteY * spriteGridLayout.x );
			SpriteDefinition& spriteDef = m_spriteDefs[ spriteIndex ];
			float uvMinsX = static_cast<float>( spriteX ) / static_cast<float>( spriteGridLayout.x );
			float uvMaxX = static_cast<float>( spriteX + 1 ) / static_cast<float>( spriteGridLayout.x );
			
		}
	}
}

Texture& SpriteSheet::GetTexture() const
{
	return m_texture;
}

int SpriteSheet::GetNumSprites() const
{
	return m_spriteDefs.size();
}

SpriteDefinition const& SpriteSheet::GetSpriteDef( int spriteIndex ) const
{
	return m_spriteDefs[ spriteIndex ];
}

void SpriteSheet::GetSpriteUVs( Vec2& out_uvAtMins, Vec2& out_uvAtMaxs, int spriteIndex ) const
{
	m_spriteDefs[ spriteIndex ].GetUVs( out_uvAtMins, out_uvAtMaxs );
}

AABB2 SpriteSheet::GetSpriteUVs( int spriteIndex ) const
{
	return GetSpriteDef( spriteIndex ).GetUVs();
}

