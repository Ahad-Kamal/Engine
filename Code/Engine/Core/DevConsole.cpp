#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Timer.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Renderer/Camera.hpp"


//-----------------------------------------------------------------------------------------------
DevConsole::DevConsole( DevConsoleConfig const& config )
	: m_config( config )
{
	m_insertionPointBlinkTimer = new Timer( 0.5, &Clock::GetSystemClock() );
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Startup()
{
	m_commandHistory.reserve( m_config.m_maxCommandHistory );

	SubscribeEventCallbackFunction( "KeyPressed", Event_KeyPressed );
	SubscribeEventCallbackFunction( "CharPressed", Event_CharInput );
	SubscribeEventCallbackFunction( "Clear", Command_Clear );
	SubscribeEventCallbackFunction( "Help", Command_Help );
	SubscribeEventCallbackFunction( "Echo", Command_Echo );

	m_validCommands = g_engine->m_eventSys->GetRegisteredEvents();
	for( unsigned int index = 0; index < m_validCommands.size(); )
	{
		if( m_validCommands[ index ] == "KeyPressed" ||	m_validCommands[ index ] == "CharPressed" )
		{
			m_validCommands.erase( m_validCommands.begin() + index );
		}
		else
		{
			++index;
		}
	}
	// Has to be added this way since Quit is subscribed to in App, which occurs after EventSystem and Dev Console are constructed
	m_validCommands.push_back( "Quit" );
	m_validCommands.push_back( "DebugClear" );
	m_validCommands.push_back( "DebugToggle" );

	m_insertionPointBlinkTimer->Start();
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Shutdown()
{
	m_insertionPointBlinkTimer->Stop();
}

//-----------------------------------------------------------------------------------------------
void DevConsole::BeginFrame()
{
 	m_frameNumber++;

	if ( m_insertionPointBlinkTimer->DecrementPeriodIfElapsed() )
	{
		m_insertionPointVisible = !m_insertionPointVisible;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::EndFrame()
{

}

//-----------------------------------------------------------------------------------------------
void DevConsole::Execute( std::string const& consoleCommandText, bool echoCommand /* = true */)
{
	Strings commands = SplitStringOnDelimiter( consoleCommandText, '\n' ); // commands should always be size = 1?
	for( unsigned int commandIndex = 0; commandIndex < commands.size(); commandIndex++ )
	{
		EventArgs args;
		Strings nameKeyPairs = SplitStringOnDelimiter( commands[ commandIndex ], ' ' );
		std::string commandName = nameKeyPairs[ 0 ];

		for( unsigned int pairIndex = 1; pairIndex < nameKeyPairs.size(); pairIndex++ )
		{
			Strings keyAndValue = SplitStringOnDelimiter( nameKeyPairs[ pairIndex ], '=' );

			if( keyAndValue.size() > 1 )
			{
				args.SetValue( keyAndValue[ 0 ], keyAndValue[ 1 ] );
			}
		}

		if( echoCommand )
		{
			if( IsValidCommand( commandName ) )
			{
				AddLine( INFO_MINOR, consoleCommandText );
			}
			else
			{
				std::string line = "ERROR, Unrecognized Command: " + consoleCommandText;
				AddLine( ERRORS, line );
			}
		}

		FireEvent( commandName, args );

		for( unsigned int cmdIndex = 0; cmdIndex < m_validCommands.size(); cmdIndex++ )
		{
			if( commandName == m_validCommands[ cmdIndex ] )
			{
				m_commandHistory.push_back( consoleCommandText );
				m_historyIndex = static_cast<int>( -1 );
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::AddLine( Rgba8 const& color, std::string const& text )
{
	float time = static_cast<float>( GetCurrentTimeSeconds() );
	DevConsoleLine newLine = DevConsoleLine( text, color, time, m_frameNumber );
	m_lines.push_back( newLine );
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ClearLog()
{
	m_lines.clear();
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render( AABB2 const& bounds ) const
{
	Shader* defaultShader = g_engine->m_render->CreateOrGetShader( "Default", VertexType::VERTEX_PCU );
	g_engine->m_render->BindShader( defaultShader );
	BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( m_config.m_fontName.c_str() );
	RenderOpenFull( bounds, *font );
}

//-----------------------------------------------------------------------------------------------
DevConsoleMode DevConsole::GetMode() const
{
	return m_mode;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::SetMode( DevConsoleMode mode )
{
	m_mode = mode;
	if( m_mode == DevConsoleMode::OPEN_FULL )
	{
		m_isOpen = true;
	}
	else
	{
		m_isOpen = false;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ToggleMode()
{
	if( m_mode == DevConsoleMode::HIDDEN )
	{
		m_mode = DevConsoleMode::OPEN_FULL;
		m_isOpen = true;
	}
	else
	{
		m_mode = DevConsoleMode::HIDDEN;
		m_isOpen = false;
	}
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::IsOpen()
{
	return m_isOpen;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::PrintCommandsToConsole()
{
	AddLine( INFO_MAJOR, "List of Commands" );
	for( unsigned int index = 0; index < m_validCommands.size(); index++ )
	{
		std::string line = " " + m_validCommands[ index ];
		AddLine( INFO_MINOR, line );
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::SearchCommandHistory( int increment )
{
	if( increment > 0 )
	{
		m_historyIndex++;
		if( m_historyIndex >= static_cast<int>( m_commandHistory.size() ) )
		{
			m_historyIndex = 0;
		}
	}
	else if( increment < 0 )
	{
		m_historyIndex--;
		if( m_historyIndex < 0 )
		{
			m_historyIndex = static_cast<int>( m_commandHistory.size() - 1 );
		}
	}
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::IsValidCommand( std::string const& command )
{
	for( unsigned int index = 0; index < m_validCommands.size(); index++ )
	{
		if( command == m_validCommands[ index ] )
		{
			return true;
		}
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::AddValidCommand( std::string const& command )
{
	m_validCommands.push_back( command );
}

//-----------------------------------------------------------------------------------------------
void DevConsole::RenderOpenFull( AABB2 const& bounds, BitmapFont& font, float fontAspect /*= 1.f */ ) const
{
	// Draw Bounds
	VertexList boundsVerts;
	AddVertsForAABB2D( boundsVerts, bounds, Rgba8::TRANSPARENT_BLACK );

	g_engine->m_render->BindTexture( nullptr );
	g_engine->m_render->DrawVertexArray( boundsVerts );

	// Draw Text
	float diffInHeight = ( bounds.m_maxs.y / m_config.m_linesOnScreen );
	float height = diffInHeight;
	int lastIndex = static_cast<int>( m_lines.size() ) - 1;
	for( struct { int lineIndex; int lineCount; } line = { lastIndex, 0 }; line.lineIndex >= 0 && line.lineCount < m_config.m_linesOnScreen; line.lineIndex--, line.lineCount++ )
	{
		VertexList textboxVerts;
		AABB2 textBox = AABB2( 0.f, height, bounds.m_maxs.x, height + diffInHeight );
		AddVertsForAABB2D( textboxVerts, textBox, Rgba8( 0, 0, 0, 0 ) );

		VertexList textInTextboxVerts;
		font.AddVertsForTextInBox2D( textInTextboxVerts, m_lines[ line.lineIndex ].m_text, textBox, 25.f,  m_lines[ line.lineIndex ].m_color, fontAspect, Vec2( 0.f, 0.f ) );

		g_engine->m_render->BindTexture( nullptr );
		g_engine->m_render->DrawVertexArray( textboxVerts );

		g_engine->m_render->BindTexture( &font.GetTexture() );
		g_engine->m_render->DrawVertexArray( textInTextboxVerts );

		height += diffInHeight;
	}

	// Draw Current Line
	VertexList textboxVerts;
	AABB2 textBox = AABB2( 0.f, 0.f, bounds.m_maxs.x, diffInHeight );
	AddVertsForAABB2D( textboxVerts, textBox, Rgba8::DARK_GREY );
	g_engine->m_render->BindTexture( nullptr );
	g_engine->m_render->DrawVertexArray( textboxVerts );

	VertexList textInTextboxVerts;
	font.AddVertsForTextInBox2D( textInTextboxVerts, m_inputText, textBox, 25.f, INPUT_TEXT, fontAspect, Vec2( 0.f, 0.f ) );
	g_engine->m_render->BindTexture( &font.GetTexture() );
	g_engine->m_render->DrawVertexArray( textInTextboxVerts );

	// Draw Insertion Point
	if( m_insertionPointVisible )
	{
		VertexList insertionVerts;
		float insertOffset;
		if( m_inputText.size() <= 80 )
		{
			insertOffset = 10.f;
		}
		else
		{
			insertOffset = static_cast<float>( 20 * ( m_inputText.size() - 80 ) ) + 10.f;
		}
		AABB2 insertBox = AABB2( ( m_insertionPointPosition * 20.f ) - insertOffset, 0.f, ( ( m_insertionPointPosition + 1 ) * 20.f ) - insertOffset, diffInHeight );
		font.AddVertsForTextInBox2D( insertionVerts, "|", insertBox, 25.f, INPUT_INSERTION_POINT, fontAspect );

		g_engine->m_render->BindTexture( &font.GetTexture() );
		g_engine->m_render->DrawVertexArray( insertionVerts );
	}
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Event_KeyPressed( EventArgs& args )
{
	if( !g_engine->m_devConsole->m_isOpen )
	{
		return false;
	}

	g_engine->m_devConsole->m_insertionPointBlinkTimer->Stop();

	unsigned char keyCode = (unsigned char) args.GetValue( "KeyCode", -1 );

	// Enter key
	if( keyCode == KEYCODE_ENTER && g_engine->m_devConsole->m_inputText.empty() )
	{
		g_engine->m_devConsole->SetMode( DevConsoleMode::HIDDEN );
	}
	else if( keyCode == KEYCODE_ENTER )
	{
		g_engine->m_devConsole->Execute( g_engine->m_devConsole->m_inputText );
		g_engine->m_devConsole->m_inputText.clear();
		g_engine->m_devConsole->m_insertionPointPosition = 0;
	}

	// Esc key
	if( keyCode == KEYCODE_ESC && g_engine->m_devConsole->m_inputText.empty() )
	{
		g_engine->m_devConsole->SetMode( DevConsoleMode::HIDDEN );
	}
	else if( keyCode == KEYCODE_ESC )
	{
		g_engine->m_devConsole->m_inputText.clear();
		g_engine->m_devConsole->m_insertionPointPosition = 0;
	}

	// Backspace key
	if( keyCode == KEYCODE_BACKSPACE && !g_engine->m_devConsole->m_inputText.empty() )
	{
		if( g_engine->m_devConsole->m_insertionPointPosition != 0 )
		{
			g_engine->m_devConsole->m_inputText.erase( g_engine->m_devConsole->m_insertionPointPosition - 1, 1 );
			g_engine->m_devConsole->m_insertionPointPosition--;
		}
	}

	// Delete key
	if( keyCode == KEYCODE_DELETE && !g_engine->m_devConsole->m_inputText.empty() )
	{
		if( g_engine->m_devConsole->m_insertionPointPosition < static_cast<int>( g_engine->m_devConsole->m_inputText.size() - 1 ) )
		{
			g_engine->m_devConsole->m_inputText.erase( g_engine->m_devConsole->m_insertionPointPosition, 1 );
		}
	}

	// Arrow keys
	if( keyCode == KEYCODE_UP_ARROW )
	{
		g_engine->m_devConsole->m_inputText.clear();

		if( !g_engine->m_devConsole->m_commandHistory.empty() )
		{
			g_engine->m_devConsole->SearchCommandHistory( 1 );
			g_engine->m_devConsole->m_inputText = g_engine->m_devConsole->m_commandHistory[ g_engine->m_devConsole->m_historyIndex ];
			g_engine->m_devConsole->m_insertionPointPosition = static_cast<int>( g_engine->m_devConsole->m_inputText.size() );
		}
		else
		{
			g_engine->m_devConsole->m_insertionPointPosition = 0;
		}
	}
	if( keyCode == KEYCODE_DOWN_ARROW )
	{
		g_engine->m_devConsole->m_inputText.clear();

		if( !g_engine->m_devConsole->m_commandHistory.empty() )
		{
			g_engine->m_devConsole->SearchCommandHistory( -1 );
			g_engine->m_devConsole->m_inputText = g_engine->m_devConsole->m_commandHistory[ g_engine->m_devConsole->m_historyIndex ];
			g_engine->m_devConsole->m_insertionPointPosition = static_cast<int>( g_engine->m_devConsole->m_inputText.size() );
		}
		else
		{
			g_engine->m_devConsole->m_insertionPointPosition = 0;
		}
	}
	if( keyCode == KEYCODE_LEFT_ARROW )
	{
		g_engine->m_devConsole->m_insertionPointPosition--;
		if( g_engine->m_devConsole->m_insertionPointPosition < 0 )
		{
			g_engine->m_devConsole->m_insertionPointPosition = 0;
		}
	}
	if( keyCode == KEYCODE_RIGHT_ARROW )
	{
		g_engine->m_devConsole->m_insertionPointPosition++;
		if( g_engine->m_devConsole->m_insertionPointPosition >= static_cast<int>( g_engine->m_devConsole->m_inputText.size() ) )
		{
			g_engine->m_devConsole->m_insertionPointPosition = static_cast<int>( g_engine->m_devConsole->m_inputText.size() );
		}
	}

	// Home Key
	if( keyCode == KEYCODE_HOME )
	{
		g_engine->m_devConsole->m_insertionPointPosition = 0;
	}

	// End Key
	if( keyCode == KEYCODE_END )
	{
		g_engine->m_devConsole->m_insertionPointPosition = static_cast<int>( g_engine->m_devConsole->m_inputText.size() );
	}


	g_engine->m_devConsole->m_insertionPointBlinkTimer->Start();
	g_engine->m_devConsole->m_insertionPointVisible = true;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Event_CharInput( EventArgs& args )
{
	if( !g_engine->m_devConsole->m_isOpen )
	{
		return false;
	}

	g_engine->m_devConsole->m_insertionPointBlinkTimer->Stop();

	unsigned char keyCode = (unsigned char) args.GetValue( "KeyCode", -1 );
	int keyValue = static_cast<int>( keyCode );
	if( keyValue >= 32 && keyValue <= 126 && keyCode != '`' && keyCode != '~' )
	{
		if( g_engine->m_devConsole->m_insertionPointPosition == static_cast<int>( g_engine->m_devConsole->m_inputText.size() ) )
		{
			g_engine->m_devConsole->m_inputText.push_back( keyCode );
		}
		else
		{
			g_engine->m_devConsole->m_inputText.insert( g_engine->m_devConsole->m_insertionPointPosition, 1, keyCode );
		}
		g_engine->m_devConsole->m_insertionPointPosition++;
	}
	else if( keyCode == '`' || keyCode == '~' )
	{
		g_engine->m_devConsole->SetMode( DevConsoleMode::HIDDEN );
	}

	g_engine->m_devConsole->m_insertionPointBlinkTimer->Start();
	g_engine->m_devConsole->m_insertionPointVisible = true;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Clear( [[maybe_unused]] EventArgs& args )
{
	if( !g_engine->m_devConsole->m_isOpen )
	{
		return false;
	}

	g_engine->m_devConsole->m_lines.clear();
	g_engine->m_devConsole->AddLine( INFO_MINOR, "Clear" );

	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Help( [[maybe_unused]] EventArgs& args )
{
	if( !g_engine->m_devConsole->m_isOpen )
	{
		return false;
	}

	g_engine->m_devConsole->PrintCommandsToConsole();

	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Echo( EventArgs& args )
{
	std::string text = args.GetValue( "text", "" );
	g_engine->m_devConsole->AddLine( INPUT_TEXT, text );

	return true;
}

//-----------------------------------------------------------------------------------------------
const Rgba8 DevConsole::ERRORS = Rgba8( 255, 0, 0 );
const Rgba8 DevConsole::WARNING = Rgba8( 255, 255, 0 );
const Rgba8 DevConsole::INFO_MAJOR = Rgba8( 0, 102, 255 );
const Rgba8 DevConsole::INFO_MINOR = Rgba8( 51, 153, 255 );
const Rgba8 DevConsole::INPUT_TEXT = Rgba8();
const Rgba8 DevConsole::INPUT_INSERTION_POINT = Rgba8( 200, 200, 200 );


//-DevConsoleLine--------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
DevConsoleLine::DevConsoleLine( std::string const& text, Rgba8 color /*= Rgba8()*/, float time /*= -1.f*/, int frame /*= -1 */ )
	:	m_text( text )
	,	m_color( color )
	,	m_time( time )
	,	m_frame( frame )
{
}
