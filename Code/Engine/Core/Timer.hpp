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
	void Pause();
	void Unpause();

	double GetElaspedTime() const;
	double GetElaspedFraction() const;

	void ElaspePeriod();
	void SetPeriod( double newPeriod );

	bool IsStopped() const;
	bool IsPaused() const;

	bool HasPeriodElapsed() const;
	bool DecrementPeriodIfElapsed();

public:
	const Clock* m_clock = nullptr;
	double m_startTime = -1.0;
	double m_period = 0.0;
	double m_pauseTime = 0.0;
	bool m_isPaused = false;
};