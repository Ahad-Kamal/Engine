#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/Engine.hpp"


//-----------------------------------------------------------------------------------------------
EventSystem::EventSystem( EventSystemConfig const& config )
	:	m_config( config )
{

}

//-----------------------------------------------------------------------------------------------
void EventSystem::Startup()
{

}

//-----------------------------------------------------------------------------------------------
void EventSystem::Shutdown()
{

}

//-----------------------------------------------------------------------------------------------
void EventSystem::BeginFrame()
{

}

//-----------------------------------------------------------------------------------------------
void EventSystem::EndFrame()
{

}

//-----------------------------------------------------------------------------------------------
void EventSystem::SubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr )
{
	m_subscriptionListsByEventName[ eventName ].push_back( funtionPtr );
}

//-----------------------------------------------------------------------------------------------
void EventSystem::UnsubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr )
{
	auto foundEvent = m_subscriptionListsByEventName.find( eventName );
	if( foundEvent == m_subscriptionListsByEventName.end() ) // Event not found
	{
		return;
	}

	SubscriptionList& subscriptions = foundEvent->second;

	for( auto currentFunction = subscriptions.begin(); currentFunction != subscriptions.end(); )
	{
		if( *currentFunction == funtionPtr )
		{
			currentFunction = subscriptions.erase( currentFunction );
		}
		else
		{
			++currentFunction;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void EventSystem::FireEvent( std::string const& eventName, EventArgs& args )
{
	SubscriptionList& subscribers = m_subscriptionListsByEventName[ eventName ];
	for( unsigned int subIndex = 0; subIndex < subscribers.size(); subIndex++ )
	{
		if( subscribers[ subIndex ] != nullptr )
		{
			bool wasConsumed = subscribers[ subIndex ]( args );
			if( wasConsumed )
			{
				break; // Event was consumed, no more callbacks
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------
void EventSystem::FireEvent( std::string const& eventName )
{
	EventArgs args;
	FireEvent( eventName, args );
}

//-----------------------------------------------------------------------------------------------
std::vector<std::string> EventSystem::GetRegisteredEvents()
{
	std::vector<std::string> events;

	for( auto pair = m_subscriptionListsByEventName.begin(); pair != m_subscriptionListsByEventName.end(); pair++ )
	{
		// Add the key to the vector
		events.push_back( pair->first );
	}

	return events;
}

//-----------------------------------------------------------------------------------------------
void SubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr )
{
	if( g_engine && g_engine->m_eventSys )
	{
		return g_engine->m_eventSys->SubscribeEventCallbackFunction( eventName, funtionPtr );
	}
}

//-----------------------------------------------------------------------------------------------
void UnsubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr )
{
	if( g_engine && g_engine->m_eventSys )
	{
		return g_engine->m_eventSys->UnsubscribeEventCallbackFunction( eventName, funtionPtr );
	}
}

//-----------------------------------------------------------------------------------------------
void FireEvent( std::string const& eventName, EventArgs& args )
{
	if( g_engine && g_engine->m_eventSys )
	{
		return g_engine->m_eventSys->FireEvent( eventName, args );
	}
}

//-----------------------------------------------------------------------------------------------
void FireEvent( std::string const& eventName )
{
	if( g_engine && g_engine->m_eventSys )
	{
		return g_engine->m_eventSys->FireEvent( eventName );
	}
}
