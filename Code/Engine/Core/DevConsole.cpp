#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Renderer/Camera.hpp"


//-----------------------------------------------------------------------------------------------
DevConsole::DevConsole( DevConsoleConfig const& config )
	: m_config( config )
{
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Startup()
{
	m_commandHistory.reserve( m_config.m_maxCommandHistory );

	SubscribeEventCallbackFunction( "KeyPressed", Event_KeyPressed );
	SubscribeEventCallbackFunction( "CharPressed", Event_CharInput );
	SubscribeEventCallbackFunction( "Clear", Command_Clear );
	SubscribeEventCallbackFunction( "Help", Command_Help );
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Shutdown()
{

}

//-----------------------------------------------------------------------------------------------
void DevConsole::BeginFrame()
{
	m_frameNumber++;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::EndFrame()
{

}

//-----------------------------------------------------------------------------------------------
void DevConsole::Execute( std::string const& consoleCommandText, [[maybe_unused]] bool echoCommand )
{
	Strings commands = SplitStringOnDelimiter( consoleCommandText, '\n' );
	for( unsigned int commandIndex = 0; commandIndex < commands.size(); commandIndex++ )
	{
		EventArgs args;
		Strings nameKeyPairs = SplitStringOnDelimiter( commands[ commandIndex ], ' ' );
		std::string commandName = nameKeyPairs[ 0 ];

		for( unsigned int pairIndex = 1; pairIndex < nameKeyPairs.size(); pairIndex++ )
		{
			Strings keyAndValue = SplitStringOnDelimiter( nameKeyPairs[ pairIndex ], '=' );
			args.SetValue( keyAndValue[ 0 ], keyAndValue[ 1 ] );
		}

		FireEvent( commandName, args );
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
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ToggleMode( DevConsoleMode mode )
{
	m_mode = mode;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::IsOpen()
{
	return m_isOpen;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::RenderOpenFull( AABB2 const& bounds, BitmapFont& font, float fontAspect /*= 1.f */ ) const
{
	// Draw Bounds
	VertexList boundsVerts;
	AddVertsForAABB2D( boundsVerts, bounds, Rgba8( 0, 0, 0, 200 ) );

	g_engine->m_render->BindTexture( nullptr );
	g_engine->m_render->DrawVertexArray( boundsVerts );

	// Draw Text
	float diffInHeight = ( bounds.m_maxs.y / m_config.m_linesOnScreen );
	float height = diffInHeight;
	int lastIndex = static_cast<int>( m_lines.size() ) - 1;
	for( struct { int lineIndex; int lineCount; } line = { lastIndex, 0 }; line.lineIndex >= 0 && line.lineCount < 40; line.lineIndex--, line.lineCount++ )
	{
		VertexList textboxVerts;
		AABB2 textBox = AABB2( 0.f, height, bounds.m_maxs.x, height + diffInHeight );
		AddVertsForAABB2D( textboxVerts, textBox, Rgba8::TRANSPARENT_BLACK );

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
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Event_KeyPressed( EventArgs& args )
{
	return false;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Event_CharInput( EventArgs& args )
{
	if( !g_engine->m_devConsole->m_isOpen )
	{
		return false;
	}


}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Clear( EventArgs& args )
{
	return false;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Help( EventArgs& args )
{
	return false;
}

//-----------------------------------------------------------------------------------------------
const Rgba8 DevConsole::ERRORS = Rgba8( 255, 0, 0 );
const Rgba8 DevConsole::WARNING = Rgba8( 255, 255, 0 );
const Rgba8 DevConsole::INFO_MAJOR = Rgba8( 0, 102, 255 );
const Rgba8 DevConsole::INFO_MINOR = Rgba8( 51, 153, 255 );
const Rgba8 DevConsole::INPUT_TEXT = Rgba8();
const Rgba8 DevConsole::INPUT_INSERTION_POINT = Rgba8();


//-DevConsoleLine--------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
DevConsoleLine::DevConsoleLine( std::string const& text, Rgba8 color /*= Rgba8()*/, float time /*= -1.f*/, int frame /*= -1 */ )
	:	m_text( text )
	,	m_color( color )
	,	m_time( time )
	,	m_frame( frame )
{
}
