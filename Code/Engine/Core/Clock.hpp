#pragma once
#include <vector>


//-----------------------------------------------------------------------------------------------
class Clock
{
public:
	Clock();
	explicit Clock( Clock& parent );
	Clock( const Clock& copy ) = delete;
	~Clock();

	bool IsPaused() const;
	void Unpause();
	void Pause();
	void TogglePause();

	void Reset();
	void StepSingleFrame();

	void SetTimeScale( double timeScale );
	double GetTimeScale() const;
	void SetMaxFrameRate( double frameRate );

	double GetDeltaSeconds() const;
	double GetTotalSeconds() const;
	int GetFrameCount() const;

	void SetParent( Clock& parent );

	static Clock& GetSystemClock();
	static void TickSystemClock();

protected:
	void Advance( double deltaTimeSeconds );

	void AddChild( Clock* childClock );
	void RemoveChild( Clock* childClock );

protected:
	Clock* m_parent = nullptr;
	std::vector<Clock*> m_children;

	double m_lastUpdateTimeInSeconds = 0.0;
	double m_totalSeconds = 0.0;
	double m_deltaSeconds = 0.0;
	int m_frameCount = 0;

	double m_timeScale = 1.0;
	double m_maxDeltaSeconds = 0.1;
	double m_maxFrameRate = 1.0 / 120.0;
	bool m_isPaused = false;
	bool m_stepSingleFrame = false;
};