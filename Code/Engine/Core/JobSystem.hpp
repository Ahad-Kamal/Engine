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
	virtual ~Job() = default;
	virtual void Execute() = 0;
};

//-----------------------------------------------------------------------------------------------
class JobWorkerThread
{
public:
	JobWorkerThread( JobSystem* jobSystem );
	~JobWorkerThread();

	void ThreadMain();

public:
	JobSystem* m_owner;
	std::thread* m_thread;
};

//-----------------------------------------------------------------------------------------------
class JobSystem
{
	friend JobWorkerThread;

public:
	JobSystem( JobSystemConfig const config );
	~JobSystem();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	static int GetNumCores();

	void AddJob( Job* pendingJob );
	Job* RetreiveNextCompletedJob();

	bool HasPendingJobs();
	bool HasExecutingJobs();
	bool HasCompletedJobs();

	void WaitForPendingJobs();
	void WaitForExecutingJobs();
	bool IsQuitting();

private:
	Job* MoveNextJobFromPendingToExecuting();
	void MoveJobFromExecutingToCompleted( Job* executingJob );

public:
	std::vector<JobWorkerThread*> m_workerThreads;

	std::deque<Job*> m_pendingJobs;
	std::mutex m_pendingJobsMutex;

	std::deque<Job*> m_executingJobs;
	std::mutex m_executingJobsMutex;

	std::deque<Job*> m_completedJobs;
	std::mutex m_completedJobsMutex;

	std::mutex m_jobAvailableMutex;
	std::condition_variable m_jobAvailableCV;

	JobSystemConfig m_config;
	bool m_isQuiting;
};