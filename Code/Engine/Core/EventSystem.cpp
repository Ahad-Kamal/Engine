#include "EventSystem.hpp"


//-----------------------------------------------------------------------------------------------
void EventSystem::SubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr )
{
	m_subscriptionListsByEventName[ eventName ].push_back( funtionPtr );
}

//-----------------------------------------------------------------------------------------------
void EventSystem::UnsubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr )
{
	
}

//-----------------------------------------------------------------------------------------------
//void EventSystem::FireEvent( std::string const& eventName, EventArgs& args )
//{
//
//}

//-----------------------------------------------------------------------------------------------
void EventSystem::FireEvent( std::string const& eventName )
{
	SubscriptionList& subscribers = m_subscriptionListsByEventName[ eventName ];
	for( int subIndex = 0; subIndex < subscribers.size(); subIndex++ )
	{
		if( subscribers[ subIndex ] != nullptr )
		{
			subscribers[ subIndex ]();
		}
	}
}

