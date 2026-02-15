#pragma once
#include <vector>
#include <string>
#include <map>


//-----------------------------------------------------------------------------------------------
class NamedStrings;

//-----------------------------------------------------------------------------------------------
typedef NamedStrings EventArgs;
typedef bool (*EventCallbackFunction)( EventArgs& args );
// typedef int (*MathCallbackFunctionWithTwoInts)( int, int );
typedef std::vector<EventCallbackFunction> SubscriptionList;

//-----------------------------------------------------------------------------------------------
struct EventSystemConfig
{
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
class EventSystem
{
public:
	EventSystem( EventSystemConfig const& config );
	~EventSystem() = default;

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void SubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr );
	void UnsubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr );

	void FireEvent( std::string const& eventName, EventArgs& args );
	void FireEvent( std::string const& eventName );

	std::vector<std::string> GetRegisteredEvents();

protected:
	EventSystemConfig							m_config;
	std::map< std::string, SubscriptionList >	m_subscriptionListsByEventName;
};

//-----------------------------------------------------------------------------------------------
// Standalone global-namespace helper functions
void SubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr );
void UnsubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction funtionPtr );

void FireEvent( std::string const& eventName, EventArgs& args );
void FireEvent( std::string const& eventName );