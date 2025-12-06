#include "Engine/Renderer/SpriteAnimDefinition.hpp"
#include "SpriteDefinition.hpp"


//-----------------------------------------------------------------------------------------------
SpriteAnimDefinition::SpriteAnimDefinition( SpriteSheet const& sheet, int startSpriteIndex, int endSpriteIndex, float framesPerSecond, SpriteAnimPlaybackType playbackType /*= SpriteAnimPlaybackType::LOOP */ )
	:	m_spriteSheet( sheet )
	,	m_startSpriteIndex( startSpriteIndex )
	,	m_endSpriteIndex( endSpriteIndex )
	,	m_framesPerSecond( framesPerSecond )
	,	m_playbackType( playbackType )
{
}

//-----------------------------------------------------------------------------------------------
SpriteDefinition const& SpriteAnimDefinition::GetSpriteDefAtTime( float seconds ) const
{
	if( m_playbackType == SpriteAnimPlaybackType::ONCE )
	{
		float fpsFraction = 1 / m_framesPerSecond;
		int numFramesIn = floorf( seconds / fpsFraction );
		int currentSpriteIndex = m_startSpriteIndex + numFramesIn;

		if( currentSpriteIndex > m_endSpriteIndex )
		{
			currentSpriteIndex = m_endSpriteIndex;
		}
		
		return m_spriteSheet.GetSpriteDef( currentSpriteIndex );
	}

	if( m_playbackType == SpriteAnimPlaybackType::LOOP )
	{

	}

	if( m_playbackType == SpriteAnimPlaybackType::PINGPONG )
	{

	}
}

