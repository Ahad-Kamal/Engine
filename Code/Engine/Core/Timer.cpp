#include "Engine/Core/Timer.hpp"
#include "Engine/Core/Clock.hpp"


//-----------------------------------------------------------------------------------------------
Timer::Timer( double period, const Clock* clock /*= nullptr */ )
	:	m_period( period )
	,	m_clock( clock )
{
}

//-----------------------------------------------------------------------------------------------
void Timer::Start()
{
	m_startTime = m_clock->GetTotalSeconds();
}

//-----------------------------------------------------------------------------------------------
void Timer::Stop()
{
	m_startTime = -1.0;
}

//-----------------------------------------------------------------------------------------------
void Timer::Pause()
{
	if( m_isPaused )
	{
		return;
	}

	m_pauseTime = GetElaspedTime();
	m_isPaused = true;
}

//-----------------------------------------------------------------------------------------------
void Timer::Unpause()
{
	if( !m_isPaused )
	{
		return;
	}

	m_startTime = m_clock->GetTotalSeconds() - m_pauseTime;
	m_isPaused = false;
	m_pauseTime = 0.0;
}

//-----------------------------------------------------------------------------------------------
double Timer::GetElaspedTime() const
{
	if( IsStopped() )
	{
		return 0.0;
	}
	if( IsPaused() )
	{
		return m_pauseTime;
	}

	return m_clock->GetTotalSeconds() - m_startTime;
}

//-----------------------------------------------------------------------------------------------
double Timer::GetElaspedFraction() const
{
	return GetElaspedTime() / m_period;
}

//-----------------------------------------------------------------------------------------------
void Timer::ElaspePeriod()
{
	if( !IsStopped() && !IsPaused() )
	{
		m_startTime = m_clock->GetTotalSeconds() - m_period;
	}
}

//-----------------------------------------------------------------------------------------------
void Timer::SetPeriod( double newPeriod )
{
	m_period = newPeriod;
}

//-----------------------------------------------------------------------------------------------
bool Timer::IsStopped() const
{
	if( m_startTime < 0 )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool Timer::IsPaused() const
{
	return m_isPaused;
}

//-----------------------------------------------------------------------------------------------
bool Timer::HasPeriodElapsed() const
{
	if( !IsStopped() && !IsPaused() && GetElaspedTime() >= m_period )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool Timer::DecrementPeriodIfElapsed()
{
	if( !IsPaused() && GetElaspedTime() >= m_period )
	{
		m_startTime += m_period;
		return true;
	}
	return false;
}

