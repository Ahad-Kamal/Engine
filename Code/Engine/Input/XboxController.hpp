#pragma once
#include "Engine/Input/AnalogJoystick.hpp"
#include "Engine/Input/KeyButtonState.hpp"

constexpr float INNER_DEAD_ZONE = 10000.f;
constexpr float OUTER_DEAD_ZONE = 31250.f;

enum class XboxButtonID
{
	INVALID = -1,
	D_PAD_UP,			// = 0
	D_PAD_DOWN,			// = 1
	D_PAD_LEFT,			// = 2
	D_PAD_RIGHT,		// = 3
	START,				// = 4
	SELECT,				// = 5
	LEFT_STICK_PRESS,	// = 6
	RIGHT_STICK_PRESS,	// = 7
	LEFT_BUMPER,		// = 8
	RIGHT_BUMPER,		// = 9
	A,					// = 10
	B,					// = 11
	X,					// = 12
	Y,					// = 13
	NUM_BUTTONS			// = 14
};

class XboxController
{
	friend class InputSystem;

public:
	XboxController( int controllerID );
	~XboxController();

	void BeginFrame();
	void EndFrame();

	bool					IsConnected() const;
	int						GetControllerID() const;
	AnalogJoystick const&	GetLeftStick() const;
	AnalogJoystick const&	GetRightStick() const;
	float					GetLeftTrigger() const;
	float					GetRightTrigger() const;
	KeyButtonState const&	GetButton( XboxButtonID buttonID ) const;
	bool					IsButtonDown( XboxButtonID buttonID ) const;
	bool					WasButtonJustPressed( XboxButtonID buttonID ) const;
	bool					WasButtonJustReleased( XboxButtonID buttonID ) const;

private:
	void RefreshStatus();
	void ResetStatus();
	void UpdateJoystick( AnalogJoystick& outJoystick, short rawX, short rawY );
	void UpdateTrigger( float& outTriggerValue, unsigned char rawValue );
	void UpdateButton( XboxButtonID buttonID, unsigned short buttonFlags, unsigned short buttonFlag );

private:
	int				m_id			= -1;
	bool			m_isConnected	= false;
	float			m_leftTrigger	= 0.f;
	float			m_rightTrigger  = 0.f;
	KeyButtonState	m_buttons[ static_cast<int>( XboxButtonID::NUM_BUTTONS ) ];
	AnalogJoystick	m_leftStick;
	AnalogJoystick	m_rightStick;
};