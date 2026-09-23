#pragma once
#include <vector>
#include <deque>
#include <thread>
#include <mutex>
#include <condition_variable>


//-----------------------------------------------------------------------------------------------
class JobSystem;

//-----------------------------------------------------------------------------------------------
struct JobSystemConfig
{
	bool m_isEnabled = false;
	int m_numThreads = 0;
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
	JobWorkerThread( JobSystem* jobSystem );
	~JobWorkerThread();

	void ThreadMain();
	void Execute();

public:
	JobSystem* m_owner;
	std::thread* m_thread;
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

	int GetNumCores();

	void AddJob( Job* pendingJob );
	Job* RetreiveNextCompletedJob();

	bool HasPendingJobs();
	bool HasExecutingJobs();
	bool HasCompletedJobs();

	void CompleteAllPendingJobs();
	void WaitForExecutingJobs();
	bool IsQuitting();

private:
	Job* MoveNextJobFromPendingToExecuting();
	void MoveJobFromExecutingToCompleted();

public:
	std::vector<JobWorkerThread*> m_workerThreads;

	std::deque<Job*> m_pendingJobs;
	std::mutex m_pendingJobsMutex;

	std::deque<Job*> m_executingJobs;
	std::mutex m_executingJobsMutex;

	std::deque<Job*> m_completedJobs;
	std::mutex m_completedJobsMutex;

	std::mutex m_jobAvailableMutex;
	std::condition_variable m_jobAvailabelCV;

	JobSystemConfig m_config;
};