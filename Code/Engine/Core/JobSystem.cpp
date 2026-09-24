#include "JobSystem.hpp"


//-----------------------------------------------------------------------------------------------
JobSystem::JobSystem( JobSystemConfig const config )
	: m_config( config )
{

}

//-----------------------------------------------------------------------------------------------
JobSystem::~JobSystem()
{
	WaitForPendingJobs();
	WaitForExecutingJobs();

	/*for( unsigned int threadIndex = 0; threadIndex < m_workerThreads.size(); threadIndex++ )
	{
		m_workerThreads[ threadIndex ]->m_thread->join();
	}*/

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
	m_isQuiting = true;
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
	return !m_pendingJobs.empty();
}

//-----------------------------------------------------------------------------------------------
bool JobSystem::HasExecutingJobs()
{
	return !m_executingJobs.empty();
}

//-----------------------------------------------------------------------------------------------
bool JobSystem::HasCompletedJobs()
{
	return !m_completedJobs.empty();
}

//-----------------------------------------------------------------------------------------------
void JobSystem::WaitForPendingJobs()
{
	bool doneWaiting = false;

	while( !doneWaiting )
	{
		m_pendingJobsMutex.lock();
		bool jobsPending = HasPendingJobs();
		m_pendingJobsMutex.unlock();

		if( jobsPending )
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
		m_executingJobsMutex.lock();
		bool jobsExecuting = HasExecutingJobs();
		m_executingJobsMutex.unlock();

		if( jobsExecuting )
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
		}

		Job* jobToExecute = m_owner->MoveNextJobFromPendingToExecuting();

		jobToExecute->Execute();

		m_owner->MoveJobFromExecutingToCompleted( jobToExecute );

		std::this_thread::yield();
	}
}