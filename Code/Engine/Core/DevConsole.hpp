#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Math/AABB2.hpp"
#include <string>
#include <vector>


//-----------------------------------------------------------------------------------------------
class Camera;
class BitmapFont;
class Timer;
struct AABB2;

//-----------------------------------------------------------------------------------------------
struct DevConsoleConfig
{
	std::string m_fontName = "Data/Fonts/SquirrelFixedFont";
	float m_fontAspect = 0.7f;
	int m_linesOnScreen = 40;
	int m_maxCommandHistory = 128;
	bool m_startOpen = false;
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
enum class DevConsoleMode
{
	HIDDEN,
	OPEN_FULL
};

//-----------------------------------------------------------------------------------------------
struct DevConsoleLine
{
	std::string m_text;
	Rgba8 m_color;
	float m_time;
	int m_frame;

	explicit DevConsoleLine( std::string const& text, Rgba8 color = Rgba8(), float time = -1.f, int frame = -1 );
};

//-----------------------------------------------------------------------------------------------
class DevConsole
{
public:
	DevConsole( DevConsoleConfig const& config );
	~DevConsole() = default;

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void Execute( std::string const& consoleCommandText, bool echoCommand = true );
	void AddLine( Rgba8 const& color, std::string const& text );
	void ClearLog();
	void Render( AABB2 const& bounds ) const;

	DevConsoleMode GetMode() const;
	void SetMode( DevConsoleMode mode );
	void ToggleMode();
	bool IsOpen();

	void PrintCommandsToConsole();
	void SearchCommandHistory( int increment );
	bool IsValidCommand( std::string const& command );
	void AddValidCommand( std::string const& command );

	static const Rgba8 ERRORS;
	static const Rgba8 WARNING;
	static const Rgba8 INFO_MAJOR;
	static const Rgba8 INFO_MINOR;
	static const Rgba8 INPUT_TEXT;
	static const Rgba8 INPUT_INSERTION_POINT;

	static bool Event_KeyPressed( EventArgs& args );
	static bool Event_CharInput( EventArgs& args );
	static bool Command_Clear( EventArgs& args );
	static bool Command_Help( EventArgs& args );
	static bool Command_Echo( EventArgs& args );

public:
	std::vector<std::string>	m_validCommands;

protected:
	void RenderOpenFull( AABB2 const& bounds, BitmapFont& font, float fontAspect = 1.f ) const;

protected:
	DevConsoleConfig			m_config;
	DevConsoleMode				m_mode = DevConsoleMode::HIDDEN;
	std::string					m_inputText;
	std::vector<DevConsoleLine>	m_lines;
	std::vector<std::string>	m_commandHistory;

	int m_insertionPointPosition = 0;
	bool m_insertionPointVisible = true;
	Timer* m_insertionPointBlinkTimer;

	int							m_historyIndex = -1;
	int							m_frameNumber = 0;
	bool						m_isOpen = false;
};