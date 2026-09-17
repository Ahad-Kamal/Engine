#pragma once
#include <condition_variable>
#include <vector>
#include <deque>
#include <mutex>


//-----------------------------------------------------------------------------------------------
class JobSystem;

//-----------------------------------------------------------------------------------------------
struct JobSystemConfig
{
	bool m_isEnabled = false;
};

//-----------------------------------------------------------------------------------------------
class Job
{
public:
	virtual void Execute() = 0;
};

//-----------------------------------------------------------------------------------------------
class JobWorkerThread
{
public:
	JobWorkerThread( JobSystem* jobSystem, int id );
	~JobWorkerThread();

	void ThreadMain();
	void Execute();

public:
	JobSystem* m_owner;
	int m_threadID;

	std::condition_variable condition;
};

//-----------------------------------------------------------------------------------------------
class JobSystem
{
public:
	JobSystem( JobSystemConfig const config );
	~JobSystem();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

public:
	std::vector<JobWorkerThread> m_workerThreads;

	std::deque<Job*> m_pendingJobs;
	std::mutex m_pendingJobsMutex;

	std::deque<Job*> m_executingJobs;
	std::mutex m_executingJobsMutex;

	std::deque<Job*> m_completedJobs;
	std::mutex m_completedJobsMutex;

	JobSystemConfig m_config;
};