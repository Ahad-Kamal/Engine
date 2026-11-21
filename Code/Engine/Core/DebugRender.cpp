#include "Engine/Core/DebugRender.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Timer.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Math/MathUtils.hpp"
#include <vector>


//-----------------------------------------------------------------------------------------------
struct DebugShape
{
	std::vector<Vertex> m_verts;
	Vec3 m_position = Vec3();
	EulerAngles m_orientation = EulerAngles();
	float m_duration;
	Rgba8 m_startColor = Rgba8::WHITE;
	Rgba8 m_endColor = Rgba8::WHITE;
	DebugRenderMode m_renderMode = DebugRenderMode::USE_DEPTH;
	RasterizerMode m_rasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	bool m_isText = false;
	bool m_isBillboard = false;
	Mat44 m_lookAtTransform = Mat44();
	Timer m_timer;

	DebugShape( Vec3 position, EulerAngles orientation, float duration, Rgba8 startColor, Rgba8 endColor, DebugRenderMode renderMode = DebugRenderMode::USE_DEPTH, RasterizerMode rasterizerMode = RasterizerMode::SOLID_CULL_BACK, bool isText = false, bool isBillbaord = false, Mat44 lookAtTransform = Mat44() );
};
static Clock* debugClock = new Clock();

//-----------------------------------------------------------------------------------------------
DebugShape::DebugShape( Vec3 position, EulerAngles orientation, float duration, Rgba8 startColor, Rgba8 endColor, DebugRenderMode renderMode /*= DebugRenderMode::USE_DEPTH*/, RasterizerMode rasterizerMode /*= RasterizerMode::SOLID_CULL_BACK */, bool isText /*= false */, bool isBillboard /*= false */, Mat44 lookAtTransform /*= Mat44() */ )
	:	m_position( position )
	,	m_orientation( orientation )
	,	m_duration( duration )
	,	m_startColor( startColor )
	,	m_endColor( endColor )
	,	m_renderMode( renderMode )
	,	m_rasterizerMode( rasterizerMode )
	,	m_isText( isText )
	,	m_isBillboard( isBillboard )
	,	m_lookAtTransform( lookAtTransform )
	,	m_timer( static_cast<double>( duration ), debugClock )
{
}

//-----------------------------------------------------------------------------------------------
struct DebugConfig
{
	DebugRenderConfig m_debugConfig;
	bool m_isVisible = true;
};

//-----------------------------------------------------------------------------------------------
static DebugConfig debugConfig;
static std::vector<DebugShape*> debugShapes;
static std::vector<DebugShape*> debugScreenText;
static std::vector<DebugShape*> debugScreenTextPerm;
static std::vector<DebugShape*> debugScreenTextTemp;

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemStartup( const DebugRenderConfig& config )
{
	debugConfig.m_debugConfig = config;
	debugClock->SetParent( Clock::GetSystemClock() );

	SubscribeEventCallbackFunction( "DebugClear", Command_DebugRenderClear );
	SubscribeEventCallbackFunction( "DebugToggle", Command_DebugRenderToggle );
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemShutdown()
{
	debugShapes.clear();
	for( unsigned int debugIndex = 0; debugIndex < debugShapes.size(); debugIndex++ )
	{
		debugShapes[ debugIndex ] = nullptr;
	}

	debugScreenTextPerm.clear();
	for( unsigned int debugIndex = 0; debugIndex < debugScreenTextPerm.size(); debugIndex++ )
	{
		debugScreenTextPerm[ debugIndex ] = nullptr;
	}

	debugScreenTextTemp.clear();
	for( unsigned int debugIndex = 0; debugIndex < debugScreenTextTemp.size(); debugIndex++ )
	{
		debugScreenTextTemp[ debugIndex ] = nullptr;
	}
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetVisible()
{
	debugConfig.m_isVisible = true;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetHidden()
{
	debugConfig.m_isVisible = false;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderClear()
{
	debugShapes.clear();
	for( unsigned int debugIndex = 0; debugIndex < debugShapes.size(); debugIndex++ )
	{
		debugShapes[ debugIndex ] = nullptr;
	}

	debugScreenTextPerm.clear();
	for( unsigned int debugIndex = 0; debugIndex < debugScreenTextPerm.size(); debugIndex++ )
	{
		debugScreenTextPerm[ debugIndex ] = nullptr;
	}

	debugScreenTextTemp.clear();
	for( unsigned int debugIndex = 0; debugIndex < debugScreenTextTemp.size(); debugIndex++ )
	{
		debugScreenTextTemp[ debugIndex ] = nullptr;
	}
}

//-----------------------------------------------------------------------------------------------
void DebugRenderBeginFrame()
{
	for( unsigned int debugIndex = 0; debugIndex < debugShapes.size(); debugIndex++ )
	{
		if( debugShapes[ debugIndex ] == nullptr )
		{
			continue;
		}

		Rgba8 currentColor = Rgba8::InterpolateValues( debugShapes[ debugIndex ]->m_startColor, debugShapes[ debugIndex ]->m_endColor, (float) debugShapes[ debugIndex ]->m_timer.GetElaspedFraction() );

		for( unsigned int vertIndex = 0; vertIndex < debugShapes[ debugIndex ]->m_verts.size(); vertIndex++ )
		{
			debugShapes[ debugIndex ]->m_verts[ vertIndex ].m_color = currentColor;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void DebugRenderWorld( [[maybe_unused]] const Camera& camera )
{
  	if( !debugConfig.m_isVisible )
	{
		return;
	}
	g_engine->m_render->BeginCamera( camera );
	g_engine->m_render->BindShader( g_engine->m_render->GetDefaultShader() );

	for( unsigned int debugIndex = 0; debugIndex < debugShapes.size(); debugIndex++ )
	{
		if( debugShapes[ debugIndex ] == nullptr )
		{
			continue;
		}

		Mat44 modelMatrix;
		switch( debugShapes[ debugIndex ]->m_renderMode )
		{
			case DebugRenderMode::ALWAYS:
				g_engine->m_render->SetDepthMode( DepthMode::READ_ONLY_ALWAYS );
				g_engine->m_render->SetDepthStateIfChanged();

				g_engine->m_render->SetRasterizerState( debugShapes[ debugIndex ]->m_rasterizerMode );
				g_engine->m_render->SetRasterizerStateIfChanged();

				modelMatrix.AppendTranslation3D( debugShapes[ debugIndex ]->m_position );
				modelMatrix.Append( debugShapes[ debugIndex ]->m_orientation.GetAsMatrix_IFwd_JLeft_KUp() );

				if( debugShapes[ debugIndex ]->m_isText )
				{
					BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Fonts/SquirrelFixedFont" );

					std::vector<Vertex> tempVerts = debugShapes[ debugIndex ]->m_verts;

					if( debugShapes[ debugIndex ]->m_isBillboard )
					{
						Mat44 transform = GetBillboardTransform( BillboardType::FULL_OPPOSING, camera.GetCameraToWorldTransform(), debugShapes[ debugIndex ]->m_position );
						TransformVertexArray3D( tempVerts, transform );
						g_engine->m_render->RenderSetup( &font->GetTexture(), BlendMode::OPAQUE, Mat44() );
					}
					else
					{
						g_engine->m_render->RenderSetup( &font->GetTexture(), BlendMode::OPAQUE, modelMatrix );
					}

					g_engine->m_render->DrawVertexArray( tempVerts );
				}
				else
				{
					g_engine->m_render->RenderSetup( nullptr, BlendMode::OPAQUE, modelMatrix );
					g_engine->m_render->DrawVertexArray( debugShapes[ debugIndex ]->m_verts );
				}

				g_engine->m_render->DrawVertexArray( debugShapes[ debugIndex ]->m_verts );

				break;

			case DebugRenderMode::USE_DEPTH:
				g_engine->m_render->SetDepthMode( DepthMode::READ_WRITE_LESS_EQUAL );
				g_engine->m_render->SetDepthStateIfChanged();
				
				g_engine->m_render->SetRasterizerState( debugShapes[ debugIndex ]->m_rasterizerMode );
				g_engine->m_render->SetRasterizerStateIfChanged();

				modelMatrix.AppendTranslation3D( debugShapes[ debugIndex ]->m_position );
				modelMatrix.Append( debugShapes[ debugIndex ]->m_orientation.GetAsMatrix_IFwd_JLeft_KUp() );

				if( debugShapes[ debugIndex ]->m_isText )
				{
					BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Fonts/SquirrelFixedFont" );

					std::vector<Vertex> tempVerts = debugShapes[ debugIndex ]->m_verts;

					if( debugShapes[ debugIndex ]->m_isBillboard )
					{
						Mat44 transform = GetBillboardTransform( BillboardType::FULL_OPPOSING, camera.GetCameraToWorldTransform(), debugShapes[ debugIndex ]->m_position );
						TransformVertexArray3D( tempVerts, transform );	
						g_engine->m_render->RenderSetup( &font->GetTexture(), BlendMode::OPAQUE, Mat44() );
					}
					else
					{
						g_engine->m_render->RenderSetup( &font->GetTexture(), BlendMode::OPAQUE, modelMatrix );
					}

					g_engine->m_render->DrawVertexArray( tempVerts );
				}
				else
				{
					g_engine->m_render->RenderSetup( nullptr, BlendMode::OPAQUE, modelMatrix );
					g_engine->m_render->DrawVertexArray( debugShapes[ debugIndex ]->m_verts );
				}

				break;

			case DebugRenderMode::X_RAY:
				g_engine->m_render->SetDepthMode( DepthMode::READ_ONLY_ALWAYS  );
				g_engine->m_render->SetDepthStateIfChanged();

				g_engine->m_render->SetRasterizerState( debugShapes[ debugIndex ]->m_rasterizerMode );
				g_engine->m_render->SetRasterizerStateIfChanged();

				modelMatrix.AppendTranslation3D( debugShapes[ debugIndex ]->m_position );
				modelMatrix.Append( debugShapes[ debugIndex ]->m_orientation.GetAsMatrix_IFwd_JLeft_KUp() );
				
				if( debugShapes[ debugIndex ]->m_isText )
				{
					BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Fonts/SquirrelFixedFont" );

					std::vector<Vertex> tempVerts = debugShapes[ debugIndex ]->m_verts;

					if( debugShapes[ debugIndex ]->m_isBillboard )
					{
						Mat44 transform = GetBillboardTransform( BillboardType::FULL_OPPOSING, camera.GetCameraToWorldTransform(), debugShapes[ debugIndex ]->m_position );
						TransformVertexArray3D( tempVerts, transform );
						g_engine->m_render->RenderSetup( &font->GetTexture(), BlendMode::OPAQUE, Mat44() );
					}
					else
					{
						g_engine->m_render->RenderSetup( &font->GetTexture(), BlendMode::OPAQUE, modelMatrix );
					}

					g_engine->m_render->DrawVertexArray( tempVerts );
				}
				else
				{
					std::vector<Vertex> transparentVerts = debugShapes[ debugIndex ]->m_verts;

					for( Vertex& vert : transparentVerts )
					{
						vert.m_color.r = static_cast<unsigned char>( (float) vert.m_color.r * 0.7f );
						vert.m_color.g = static_cast<unsigned char>( (float) vert.m_color.g * 0.7f );
						vert.m_color.b = static_cast<unsigned char>( (float) vert.m_color.b * 0.7f );
						vert.m_color.a = 150; 
					}

					g_engine->m_render->RenderSetup( nullptr, BlendMode::ALPHA, modelMatrix );
					g_engine->m_render->DrawVertexArray( transparentVerts );

					// PASS 2 — visible part
					g_engine->m_render->SetDepthMode( DepthMode::READ_WRITE_LESS_EQUAL );
					g_engine->m_render->SetDepthStateIfChanged();

					g_engine->m_render->RenderSetup( nullptr, BlendMode::OPAQUE, modelMatrix );
					g_engine->m_render->DrawVertexArray( debugShapes[ debugIndex ]->m_verts );
				}

				break;
		}
	}

	g_engine->m_render->SetDepthMode( DepthMode::READ_WRITE_LESS_EQUAL );
	g_engine->m_render->SetDepthStateIfChanged();
	g_engine->m_render->SetRasterizerState( RasterizerMode::SOLID_CULL_BACK );
	g_engine->m_render->SetRasterizerStateIfChanged();
}

//-----------------------------------------------------------------------------------------------
void DebugRenderScreen( const Camera& camera )
{
	if( !debugConfig.m_isVisible )
	{
		return;
	}

	g_engine->m_render->BeginCamera( camera );
	BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Fonts/SquirrelFixedFont" );
	g_engine->m_render->BindShader( g_engine->m_render->GetDefaultShader() );

	for( unsigned int debugIndex = 0; debugIndex < debugScreenText.size(); debugIndex++ )
	{
		if( debugScreenText[ debugIndex ] == nullptr )
		{
			continue;
		}

		std::vector<Vertex> tempVerts = debugScreenText[ debugIndex ]->m_verts;

		g_engine->m_render->RenderSetup( &font->GetTexture(), nullptr, BlendMode::OPAQUE, Mat44() );
		g_engine->m_render->DrawVertexArray( tempVerts );
	}

	for( unsigned int debugIndex = 0; debugIndex < debugScreenTextPerm.size(); debugIndex++ )
	{
		if( debugScreenTextPerm[ debugIndex ] == nullptr )
		{
			continue;
		}

		std::vector<Vertex> tempVerts = debugScreenTextPerm[ debugIndex ]->m_verts;

		g_engine->m_render->RenderSetup( &font->GetTexture(), nullptr, BlendMode::OPAQUE, Mat44() );
		g_engine->m_render->DrawVertexArray( tempVerts );
	}

	for( unsigned int debugIndex = 0; debugIndex < debugScreenTextTemp.size(); debugIndex++ )
	{
		if( debugScreenTextTemp[ debugIndex ] == nullptr )
		{
			continue;
		}

		std::vector<Vertex> tempVerts = debugScreenTextTemp[ debugIndex ]->m_verts;

		g_engine->m_render->RenderSetup( &font->GetTexture(), nullptr, BlendMode::OPAQUE, Mat44() );
		g_engine->m_render->DrawVertexArray( tempVerts );
	}
}

//-----------------------------------------------------------------------------------------------
void DebugRenderEndFrame()
{
	for( int debugIndex = static_cast<int>( debugShapes.size() - 1 ); debugIndex >= 0; debugIndex-- )
	{
		if( debugShapes[ debugIndex ] == nullptr )
		{
			continue;
		}

		if( debugShapes[ debugIndex ]->m_timer.HasPeriodElapsed() )
		{
			debugShapes.erase( debugShapes.begin() + debugIndex );
		}
	}

	for( int debugIndex = static_cast<int>( debugScreenTextTemp.size() - 1 ); debugIndex >= 0; debugIndex-- )
	{
		if( debugScreenTextTemp[ debugIndex ] == nullptr )
		{
			continue;
		}

		if( debugScreenTextTemp[ debugIndex ]->m_timer.HasPeriodElapsed() )
		{
			debugScreenTextTemp.erase( debugScreenTextTemp.begin() + debugIndex );
		}
	}

	for( int debugIndex = static_cast<int>( debugScreenText.size() - 1 ); debugIndex >= 0; debugIndex-- )
	{
		if( debugScreenText[ debugIndex ] == nullptr )
		{
			continue;
		}

		if( debugScreenText[ debugIndex ]->m_timer.HasPeriodElapsed() )
		{
			debugScreenText.erase( debugScreenText.begin() + debugIndex );
		}
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldSphere( const Vec3& center, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* sphere = new DebugShape( center, EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::SOLID_CULL_BACK );
	AddVertsForSphere( sphere->m_verts, Vec3(), radius, 32, 16, startColor);
	debugShapes.push_back( sphere );
	if( duration >= 0.f )
	{
		sphere->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireSphere( const Vec3& center, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* wireSphere = new DebugShape( center, EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::WIREFRAME_CULL_NONE );
	AddVertsForSphere( wireSphere->m_verts, Vec3(), radius, 32, 16, startColor);
	debugShapes.push_back( wireSphere );
	if( duration >= 0.f )
	{
		wireSphere->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldCylinder( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* cylinder = new DebugShape( Vec3(), EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::SOLID_CULL_BACK);
	AddVertsForCylinder3D( cylinder->m_verts, start, end, radius, 32, startColor );
	debugShapes.push_back( cylinder );
	if( duration >= 0 )
	{
		cylinder->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireCylinder( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* wireCylinder = new DebugShape( Vec3(), EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::WIREFRAME_CULL_NONE);
	AddVertsForCylinder3D( wireCylinder->m_verts, start, end, radius, 32, startColor );
	debugShapes.push_back( wireCylinder );
	if( duration >= 0.f )
	{ 
		wireCylinder->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldArrow( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* arrow = new DebugShape( Vec3(), EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::SOLID_CULL_BACK);
	Vec3 midpoint = start + ( ( end - start ).GetNormalized() * ( ( end - start ).GetLength() * 0.8f ) );
	AddVertsForArrow3D( arrow->m_verts, start, midpoint, end, radius, 32, startColor, startColor );
	debugShapes.push_back( arrow );
	if( duration >= 0.f )
	{
		arrow->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireArrow( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* arrow = new DebugShape( Vec3(), EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::WIREFRAME_CULL_NONE );
	Vec3 midpoint = start + ( ( end - start ).GetNormalized() * ( ( end - start ).GetLength() * 0.8f ) );
	AddVertsForArrow3D( arrow->m_verts, start, midpoint, end, radius, 32, startColor, startColor );
	debugShapes.push_back( arrow );
	if( duration >= 0.f )
	{
		arrow->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddBasis( const Mat44& transform, float duration, float length, float radius, float colorScale /*= 1.f*/, float alphaScale /*= 1.f*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	Vec3 start = transform.GetTranslation3D();
	Vec3 iEnd = start + ( transform.GetIBasis3D() * length );
	Rgba8 iColor = Rgba8::RED;
	iColor.ScaleColor( colorScale );
	iColor.ScaleAlpha( alphaScale );
	DebugAddWorldArrow( start, iEnd, radius, duration, iColor, iColor, mode );

	Vec3 jEnd = start + ( transform.GetJBasis3D() * length );
	Rgba8 jColor = Rgba8::GREEN;
	jColor.ScaleColor( colorScale );
	jColor.ScaleAlpha( alphaScale );
	DebugAddWorldArrow( start, jEnd, radius, duration, jColor, jColor, mode );

	Vec3 kEnd = start + ( transform.GetKBasis3D() * length );
	Rgba8 kColor = Rgba8::BLUE;
	kColor.ScaleColor( colorScale );
	kColor.ScaleAlpha( alphaScale );
	DebugAddWorldArrow( start, kEnd, radius, duration, kColor, kColor, mode );
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldBasis( const Mat44& transform, float duration, float thickness /*= 0.25f*/, float length /*= 3.f*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */)
{
	Vec3 start = transform.GetTranslation3D();
	Vec3 iEnd = start + Vec3( length, 0.f, 0.f );
	Rgba8 iColor = Rgba8::RED;
	DebugAddWorldArrow( start, iEnd, thickness, duration, iColor, iColor, mode );

	Vec3 jEnd = start + Vec3( 0.f, length, 0.f );
	Rgba8 jColor = Rgba8::GREEN;
	DebugAddWorldArrow( start, jEnd, thickness, duration, jColor, jColor, mode );

	Vec3 kEnd = start + Vec3( 0.f, 0.f, length );
	Rgba8 kColor = Rgba8::BLUE;
	DebugAddWorldArrow( start, kEnd, thickness, duration, kColor, kColor, mode );
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldText( const std::string& text, const Mat44& transform, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	EulerAngles orientation = transform.GetEulerAngles();
	DebugShape* worldText = new DebugShape( transform.GetTranslation3D(), orientation, duration, startColor, endColor, mode, RasterizerMode::SOLID_CULL_NONE, true );
	BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Fonts/SquirrelFixedFont" );
	font->AddVertsForText3DAtOriginXForward( worldText->m_verts, Vec3(), textHeight, text, startColor, 1.f, alignment);
	debugShapes.push_back( worldText );
	if( duration >= 0.f )
	{
		worldText->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldBillboardText( const std::string& text, const Vec3& origin, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	Vec3 center = origin;
	DebugShape* worldText = new DebugShape( center, EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::SOLID_CULL_NONE, true, true );
	BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Fonts/SquirrelFixedFont" );
	font->AddVertsForText3DAtOriginXForward( worldText->m_verts, Vec3(), textHeight, text, startColor, 1.f, alignment );
	debugShapes.push_back( worldText );
	if( duration >= 0.f )
	{
		worldText->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddScreenText( const std::string& text, const AABB2& box, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE */ )
{
	BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Fonts/SquirrelFixedFont" );
	DebugShape* screenText = new DebugShape( Vec3(), EulerAngles(), duration, startColor, endColor );

	if( duration != 0.f )
	{
		int lineIndex = (int)debugScreenTextPerm.size() + (int)debugScreenTextTemp.size();
		AABB2 shiftedBox = box;
		float offset = textHeight * lineIndex;
		shiftedBox.Translate( Vec2( 0.f, -offset ) );
		font->AddVertsForTextInBox2D( screenText->m_verts, text, shiftedBox, textHeight, startColor, 1.f, alignment );
	}
	else
	{
		font->AddVertsForTextInBox2D( screenText->m_verts, text, box, textHeight, startColor, 1.f, alignment );
	}

	if( duration > 0.f )
	{
		debugScreenTextTemp.push_back( screenText );
		screenText->m_timer.Start();
	}
	else if( duration < 0.f )
	{
		debugScreenTextPerm.push_back( screenText );
	}
	else
	{
		debugScreenText.push_back( screenText );
		screenText->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddMessage( const std::string& text, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE */ )
{
	BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Fonts/SquirrelFixedFont" );
	DebugShape* screenText = new DebugShape( Vec3(), EulerAngles(), duration, startColor, endColor );

	font->AddVertsForText2D( screenText->m_verts, Vec2(), 10.f, text, startColor, 1.f );

	if( duration >= 0 )
	{
		debugScreenTextTemp.push_back( screenText );
		screenText->m_timer.Start();
	}
	else
	{
		debugScreenTextPerm.push_back( screenText );
	}
}

//-----------------------------------------------------------------------------------------------
bool Command_DebugRenderClear( [[maybe_unused]] EventArgs& args )
{
	DebugRenderClear();

	return true;
}

//-----------------------------------------------------------------------------------------------
bool Command_DebugRenderToggle( [[maybe_unused]] EventArgs& args )
{
	if( debugConfig.m_isVisible )
	{
		DebugRenderSetHidden();
	}
	else
	{
		DebugRenderSetVisible();
	}

	return true;
}

