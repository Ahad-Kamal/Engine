#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/AABB2.hpp"
#include <string>
#include <vector>


//-----------------------------------------------------------------------------------------------
struct Rgba8;
class BitmapFont;

//-----------------------------------------------------------------------------------------------
struct DevConsoleConfig
{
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

	void Execute( std::string const& consoleCommandText );
	void AddLine( Rgba8 const& color, std::string const& text );
	void ClearLog();
	void Render( AABB2 const& bounds ) const;

	DevConsoleMode GetMode() const;
	void SetMode( DevConsoleMode mode );
	void ToggleMode( DevConsoleMode mode );

	static const Rgba8 ERRORS;
	static const Rgba8 WARNING;
	static const Rgba8 INFO_MAJOR;
	static const Rgba8 INFO_MINOR;

protected:
	void RenderOpenFull( AABB2 const& bounds, BitmapFont& font, float fontAspect = 1.f ) const;

protected:
	DevConsoleConfig			m_config;
	DevConsoleMode				m_mode = DevConsoleMode::HIDDEN;
	std::vector<DevConsoleLine>	m_lines;
	int							m_frameNumber = 0;
};