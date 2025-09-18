#pragma once

class InputSystem
{
public:
	InputSystem() {};
	~InputSystem() {};

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void HandleKeyPressed( unsigned char keyCode );
	void HandleKeyReleased( unsigned char keyCode );
	bool isKeyDown( unsigned char keyCode ) const;
	bool wasKeyJustPressed( unsigned char keyCode ) const;
	void UpdateFromKeyboard();

public:
	bool m_keyStates[ 256 ] = { false };
	bool m_wasPressedLastFrame[ 256 ] = { false };
};