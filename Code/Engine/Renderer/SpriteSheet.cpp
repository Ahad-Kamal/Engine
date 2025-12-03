#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/SpriteDefinition.hpp"


SpriteSheet::SpriteSheet( Texture& texture, IntVec2 const& spriteGridLayout )
	:	m_texture( texture )
{
	for( int spriteY = 0; spriteY < spriteGridLayout.y; spriteY++ )
	{
		for( int spriteX = 0; spriteX < spriteGridLayout.x; spriteX++ )
		{
			float uvMinX = static_cast<float>( spriteX ) / static_cast<float>( spriteGridLayout.x );
			float uvMaxX = static_cast<float>( spriteX + 1 ) / static_cast<float>( spriteGridLayout.x );
			float uSamplingCorrection = 1 / ( static_cast<float>( spriteGridLayout.x ) * 128.f );
			uvMinX += uSamplingCorrection;
			uvMaxX -= uSamplingCorrection;

			float uvMinY = static_cast<float>( spriteGridLayout.y - spriteY - 1 ) / static_cast<float>( spriteGridLayout.y );
			float uvMaxY = static_cast<float>( spriteGridLayout.y - spriteY ) / static_cast<float>( spriteGridLayout.y );
			float vSamplingCorrection = 1 / ( static_cast<float>( spriteGridLayout.y ) * 128.f );
			uvMinY += vSamplingCorrection;
			uvMaxY -= vSamplingCorrection;

			int spriteIndex = spriteX + ( spriteY * spriteGridLayout.x );
			m_spriteDefs.emplace_back( *this, spriteIndex, Vec2( uvMinX, uvMinY ), Vec2( uvMaxX, uvMaxY ) ) ;
		}
	}
}

Texture& SpriteSheet::GetTexture() const
{
	return m_texture;
}

int SpriteSheet::GetNumSprites() const
{
	return static_cast<int>( m_spriteDefs.size() );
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

