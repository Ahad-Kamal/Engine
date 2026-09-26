#include "JobSystem.hpp"


//-----------------------------------------------------------------------------------------------
JobSystem::JobSystem( JobSystemConfig const config )
	: m_config( config )
{

}

//-----------------------------------------------------------------------------------------------
JobSystem::~JobSystem()
{
	if( this )
	{
		WaitForPendingJobs();
		WaitForExecutingJobs();

		for( unsigned int threadIndex = 0; threadIndex < m_workerThreads.size(); threadIndex++ )
		{
			m_workerThreads[ threadIndex ]->m_thread->join();
			delete m_workerThreads[ threadIndex ]->m_thread;
			m_workerThreads[ threadIndex ]->m_thread = nullptr;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void JobSystem::Startup()
{
 	for( int threadIndex = 0; threadIndex < m_config.m_numThreads; threadIndex++ )
	{
		JobWorkerThread* newThread = new JobWorkerThread( this );
		m_workerThreads.push_back( newThread );
	}
}

//-----------------------------------------------------------------------------------------------
void JobSystem::Shutdown()
{
	if( this )
	{
		m_isQuiting = true;
		m_jobAvailableCV.notify_all();
	}
}

//-----------------------------------------------------------------------------------------------
void JobSystem::BeginFrame()
{

}

//-----------------------------------------------------------------------------------------------
void JobSystem::EndFrame()
{

}

//-----------------------------------------------------------------------------------------------
int JobSystem::GetNumCores()
{
	return std::thread::hardware_concurrency();
}

//-----------------------------------------------------------------------------------------------
void JobSystem::AddJob( Job* pendingJob )
{
	std::unique_lock lock( m_jobAvailableMutex );
	m_pendingJobsMutex.lock();

	m_pendingJobs.push_back( pendingJob );
	m_jobAvailableCV.notify_all();

	m_pendingJobsMutex.unlock();
	lock.unlock();
}

//-----------------------------------------------------------------------------------------------
Job* JobSystem::RetreiveNextCompletedJob()
{
	m_completedJobsMutex.lock();

	if( m_completedJobs.empty() )
	{
		m_completedJobsMutex.unlock();
		return nullptr;
	}

	Job* jobToReturn = m_completedJobs[ 0 ];
	m_completedJobs.pop_front();

	m_completedJobsMutex.unlock();

	return jobToReturn;
}

//-----------------------------------------------------------------------------------------------
bool JobSystem::HasPendingJobs()
{
	m_pendingJobsMutex.lock();
	bool hasPending = !m_pendingJobs.empty();
	m_pendingJobsMutex.unlock();

	return hasPending;
}

//-----------------------------------------------------------------------------------------------
bool JobSystem::HasExecutingJobs()
{
	m_executingJobsMutex.lock();
	bool hasExecuting = !m_executingJobs.empty();
	m_executingJobsMutex.unlock();

	return hasExecuting;
}

//-----------------------------------------------------------------------------------------------
bool JobSystem::HasCompletedJobs()
{
	m_completedJobsMutex.lock();
	bool hasCompleted = !m_completedJobs.empty();
	m_completedJobsMutex.unlock();

	return hasCompleted;
}

//-----------------------------------------------------------------------------------------------
void JobSystem::WaitForPendingJobs()
{
	bool doneWaiting = false;

	while( !doneWaiting )
	{
		if( HasPendingJobs() )
		{
			std::this_thread::yield();
		}
		else
		{
			doneWaiting = true;
		}
	}	
}

//-----------------------------------------------------------------------------------------------
void JobSystem::WaitForExecutingJobs()
{
	bool doneWaiting = false;

	while( !doneWaiting )
	{
		if( HasExecutingJobs() )
		{
			std::this_thread::yield();
		}
		else
		{
			doneWaiting = true;
		}
	}
}

//-----------------------------------------------------------------------------------------------
bool JobSystem::IsQuitting()
{
	return m_isQuiting;
}

//-----------------------------------------------------------------------------------------------
Job* JobSystem::MoveNextJobFromPendingToExecuting()
{
	m_executingJobsMutex.lock();
	m_pendingJobsMutex.lock();

	if( m_pendingJobs.empty() )
	{
		m_pendingJobsMutex.unlock();
		m_executingJobsMutex.unlock();

		return nullptr;
	}

	Job* jobToMove = m_pendingJobs[ 0 ];
	m_pendingJobs.pop_front();
	m_executingJobs.push_back( jobToMove );

	m_pendingJobsMutex.unlock();
	m_executingJobsMutex.unlock();

	return jobToMove;
}

//-----------------------------------------------------------------------------------------------
void JobSystem::MoveJobFromExecutingToCompleted( Job* executingJob )
{
	m_completedJobsMutex.lock();
	m_executingJobsMutex.lock();

	if( m_executingJobs.empty() || executingJob == nullptr )
	{
		m_executingJobsMutex.unlock();
		m_completedJobsMutex.unlock();

		return;
	}

	m_executingJobs.pop_front();
	m_completedJobs.push_back( executingJob );

	m_executingJobsMutex.unlock();
	m_completedJobsMutex.unlock();
}

// Job Worker Thread
//-----------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
JobWorkerThread::JobWorkerThread( JobSystem* jobSystem )
	: m_owner( jobSystem )
{
	m_thread = new std::thread( &JobWorkerThread::ThreadMain, this );
}

//-----------------------------------------------------------------------------------------------
JobWorkerThread::~JobWorkerThread()
{
	m_thread->join();
}

//-----------------------------------------------------------------------------------------------
void JobWorkerThread::ThreadMain()
{
	while( !m_owner->IsQuitting() )
	{
		{
			std::unique_lock lock( m_owner->m_jobAvailableMutex );
			m_owner->m_jobAvailableCV.wait( lock );

			if( m_owner->IsQuitting() )
			{
				continue;
			}
		}

		Job* jobToExecute = m_owner->MoveNextJobFromPendingToExecuting();

		if( jobToExecute )
		{
			jobToExecute->Execute();
			m_owner->MoveJobFromExecutingToCompleted( jobToExecute );
		}

		std::this_thread::yield();
	}
}