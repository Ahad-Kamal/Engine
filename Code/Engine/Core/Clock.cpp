#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Time.hpp"


//-----------------------------------------------------------------------------------------------
static Clock* s_systemClock = new Clock();

//-----------------------------------------------------------------------------------------------
Clock::Clock()
{
}

//-----------------------------------------------------------------------------------------------
Clock::Clock( Clock& parent )
{
	parent.AddChild( this );
}

//-----------------------------------------------------------------------------------------------
Clock::~Clock()
{
	for( unsigned int index = 0; index < m_children.size(); index++ )
	{
		m_children[ index ]->m_parent = m_parent;
	}

	m_parent->RemoveChild( this );
	m_parent = nullptr;
}

//-----------------------------------------------------------------------------------------------
bool Clock::IsPaused() const
{
	return m_isPaused;
}

//-----------------------------------------------------------------------------------------------
void Clock::Unpause()
{
	m_isPaused = false;
}

//-----------------------------------------------------------------------------------------------
void Clock::Pause()
{
	m_isPaused = true;
}

//-----------------------------------------------------------------------------------------------
void Clock::TogglePause()
{
	m_isPaused = !m_isPaused;
}

//-----------------------------------------------------------------------------------------------
void Clock::Reset()
{
	m_totalSeconds = 0.0;
	m_deltaSeconds = 0.0;
	m_frameCount = 0;
	m_lastUpdateTimeInSeconds = GetSystemClock().m_lastUpdateTimeInSeconds;
}

//-----------------------------------------------------------------------------------------------
void Clock::StepSingleFrame()
{
	if( m_isPaused )
	{
		m_isPaused = false;
	}
	Advance( GetSystemClock().GetDeltaSeconds() );
	m_isPaused = true;
}

//-----------------------------------------------------------------------------------------------
void Clock::SetTimeScale( double timeScale )
{
	m_timeScale = timeScale;
}

//-----------------------------------------------------------------------------------------------
double Clock::GetTimeScale() const
{
	return m_timeScale;
}

//-----------------------------------------------------------------------------------------------
void Clock::SetMaxFrameRate( double frameRate )
{
	m_maxFrameRate = 1 / frameRate;
}

//-----------------------------------------------------------------------------------------------
double Clock::GetDeltaSeconds() const
{
	return m_deltaSeconds;
}

//-----------------------------------------------------------------------------------------------
double Clock::GetTotalSeconds() const
{
	return m_totalSeconds;
}

//-----------------------------------------------------------------------------------------------
int Clock::GetFrameCount() const
{
	return m_frameCount;
}

//-----------------------------------------------------------------------------------------------
void Clock::SetParent( Clock& parent )
{
	m_parent = &parent;
	parent.AddChild( this );
}

//-----------------------------------------------------------------------------------------------
Clock& Clock::GetSystemClock()
{
	return *s_systemClock;
}

//-----------------------------------------------------------------------------------------------
void Clock::TickSystemClock()
{
	double currentTime = GetCurrentTimeSeconds();
	double deltaSeconds = currentTime - s_systemClock->m_lastUpdateTimeInSeconds;

	while( deltaSeconds < s_systemClock->m_maxFrameRate )
	{
		currentTime = GetCurrentTimeSeconds();
		deltaSeconds = currentTime - s_systemClock->m_lastUpdateTimeInSeconds;
	}

	s_systemClock->m_deltaSeconds = deltaSeconds;
	s_systemClock->m_lastUpdateTimeInSeconds = currentTime;

	s_systemClock->Advance( s_systemClock->m_deltaSeconds );
}

//-----------------------------------------------------------------------------------------------
void Clock::Advance( double deltaTimeSeconds )
{
	if( m_isPaused )
	{
		m_deltaSeconds = 0.0;
	}
	else
	{
		if( deltaTimeSeconds > m_maxDeltaSeconds )
		{
			m_totalSeconds += m_maxDeltaSeconds * m_timeScale;
			m_deltaSeconds = m_maxDeltaSeconds * m_timeScale;
		}
		else
		{
			m_totalSeconds += deltaTimeSeconds * m_timeScale;
			m_deltaSeconds = deltaTimeSeconds * m_timeScale;
		}

		m_frameCount++;
	}

	for( unsigned int index = 0; index < m_children.size(); index++ )
	{
		if( m_children[ index ] )
		{
			m_children[ index ]->Advance( m_deltaSeconds );
		}
	}
}

//-----------------------------------------------------------------------------------------------
void Clock::AddChild( Clock* childClock )
{
	for( unsigned int index = 0; index < m_children.size(); index++ )
	{
		if( m_children[ index ] == nullptr )
		{
			m_children[ index ] = childClock;
			childClock->m_parent = this;
			return;
		}
	}

	m_children.push_back( childClock );
	childClock->m_parent = this;
}

//-----------------------------------------------------------------------------------------------
void Clock::RemoveChild( Clock* childClock )
{
	for( unsigned int index = 0; index < m_children.size(); index++ )
	{
		if( m_children[ index ] == childClock )
		{
			m_children[ index ] = nullptr;
		}
	}
}

