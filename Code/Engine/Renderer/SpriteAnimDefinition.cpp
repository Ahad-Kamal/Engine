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
	int currentSpriteIndex = 0;

	if( m_playbackType == SpriteAnimPlaybackType::ONCE )
	{
		float fpsFraction = 1 / m_framesPerSecond;
		int numFramesIn = static_cast<int>( floorf( seconds / fpsFraction ) );
		currentSpriteIndex = m_startSpriteIndex + numFramesIn;

		if( currentSpriteIndex > m_endSpriteIndex )
		{
			currentSpriteIndex = m_endSpriteIndex;
		}
	}
	else if( m_playbackType == SpriteAnimPlaybackType::LOOP )
	{
		float fpsFraction = 1 / m_framesPerSecond;
		int numFramesIn = static_cast<int>( floorf( seconds / fpsFraction ) );
		if( m_endSpriteIndex - m_startSpriteIndex != 0 )
		{
			numFramesIn = numFramesIn % ( m_endSpriteIndex - m_startSpriteIndex );
		}
		else
		{
			numFramesIn = 0;
		}
		currentSpriteIndex = m_startSpriteIndex + numFramesIn;
	}
	else if( m_playbackType == SpriteAnimPlaybackType::PINGPONG )
	{
		int numFrames = m_endSpriteIndex - m_startSpriteIndex;
		int framesInFullLoop = numFrames * 2;
		
		float fpsFraction = 1 / m_framesPerSecond;
		int numFramesIn = static_cast<int>( floorf( seconds / fpsFraction ) );
		numFramesIn = numFramesIn % framesInFullLoop;

		int frameOffset = numFrames - abs( numFramesIn -  numFrames );		
		currentSpriteIndex = m_startSpriteIndex + frameOffset;
	}

	return m_spriteSheet.GetSpriteDef( currentSpriteIndex );
}

//-----------------------------------------------------------------------------------------------
int SpriteAnimDefinition::GetStartIndex()
{
	return m_startSpriteIndex;
}

//-----------------------------------------------------------------------------------------------
int SpriteAnimDefinition::GetEndIndex()
{
	return m_endSpriteIndex;
}

//-----------------------------------------------------------------------------------------------
SpriteAnimPlaybackType GetPlaybackTypeFromString( std::string playbackType )
{
	if( playbackType == "ONCE" || playbackType == "Once" || playbackType == "once" )
	{
		return SpriteAnimPlaybackType::ONCE;
	}
	if( playbackType == "PINGPONG" || playbackType == "PingPong" || playbackType == "Pingpong" || playbackType == "pingpong" )
	{
		return SpriteAnimPlaybackType::PINGPONG;
	}

	return SpriteAnimPlaybackType::LOOP;
}
