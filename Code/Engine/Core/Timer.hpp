#pragma once


//-----------------------------------------------------------------------------------------------
class Clock;

//-----------------------------------------------------------------------------------------------
class Timer
{
public:
	explicit Timer( double period, const Clock* clock = nullptr );

	void Start();
	void Stop();

	double GetElaspedTime() const;
	double GetElaspedFraction() const;

	void ElaspePeriod();

	bool IsStopped() const;
	bool HasPeriodElapsed() const;
	bool DecrementPeriodIfElapsed();

public:
	const Clock* m_clock = nullptr;
	double m_startTime = -1.0;
	double m_period = 0.0;
};