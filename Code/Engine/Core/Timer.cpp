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
double Timer::GetElaspedTime() const
{
	if( m_startTime == -1.0 )
	{
		return 0.0;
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
	if( m_startTime != -1.0 )
	{
		m_startTime = m_clock->GetTotalSeconds() - m_period;
	}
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
bool Timer::HasPeriodElapsed() const
{
	if( !IsStopped() && ( GetElaspedTime() >= m_period ) )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool Timer::DecrementPeriodIfElapsed()
{
	if( GetElaspedTime() >= m_period )
	{
		m_startTime += m_period;
		return true;
	}
	return false;
	/*bool didElapse = false;

	while( GetElaspedTime() >= m_period )
	{
		m_startTime += m_period;
		didElapse = true;
	}

	return didElapse;*/
}

