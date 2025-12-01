#pragma once
#include <vector>
#include <string>
#include <map>


//-----------------------------------------------------------------------------------------------
typedef void (*EventCallbackFunction)();
typedef std::vector<EventCallbackFunction> SubscriptionList;

//-----------------------------------------------------------------------------------------------
class EventSystem
{
public:
	EventSystem() = default;
	~EventSystem() = default;

	void Startup() {}
	void Shutdown() {}
	void BeginFrame() {}
	void EndFrame() {}

	void SubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr );
	void UnsubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr );

	//void FireEvent( std::string const& eventName, EventArgs& args );
	void FireEvent( std::string const& eventName );

protected:
	//EventSystemConfig							m_config;
	std::map< std::string, SubscriptionList >	m_subscriptionListsByEventName;
};