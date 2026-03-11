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
	bool m_isVisible = true;
	bool m_isHidden = false;
	float m_duration;
	Rgba8 m_startColor = Rgba8::WHITE;
	Rgba8 m_endColor = Rgba8::WHITE;
	DebugRenderMode m_renderMode = DebugRenderMode::USE_DEPTH;
	RasterizerMode m_rasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	bool m_isText = false;
	bool m_isBillboard = false;
	Mat44 m_lookAtTransform = Mat44();
	Timer m_timer;

	DebugShape( Vec3 position, EulerAngles orientation, float duration, Rgba8 startColor, Rgba8 endColor, DebugRenderMode renderMode = DebugRenderMode::USE_DEPTH, RasterizerMode rasterizerMode = RasterizerMode::SOLID_CULL_BACK, bool isText = false, Mat44 lookAtTransform = Mat44() );
};
static Clock* debugClock = new Clock();

//-----------------------------------------------------------------------------------------------
DebugShape::DebugShape( Vec3 position, EulerAngles orientation, float duration, Rgba8 startColor, Rgba8 endColor, DebugRenderMode renderMode /*= DebugRenderMode::USE_DEPTH*/, RasterizerMode rasterizerMode /*= RasterizerMode::SOLID_CULL_BACK */, bool isText /*= false */, Mat44 lookAtTransform /*= Mat44() */ )
	:	m_position( position )
	,	m_orientation( orientation )
	,	m_duration( duration )
	,	m_startColor( startColor )
	,	m_endColor( endColor )
	,	m_renderMode( renderMode )
	,	m_rasterizerMode( rasterizerMode )
	,	m_isText( isText )
	,	m_lookAtTransform( lookAtTransform )
	,	m_timer( static_cast<double>( duration ), debugClock )
{
}

//-----------------------------------------------------------------------------------------------
struct DebugConfig
{
	DebugRenderConfig debugConfig;
};

//-----------------------------------------------------------------------------------------------
static DebugConfig debugConfig;
static std::vector<DebugShape*> debugShapes;

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemStartup( const DebugRenderConfig& config )
{
	debugConfig.debugConfig = config;
	debugClock->SetParent( Clock::GetSystemClock() );
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemShutdown()
{
	debugShapes.clear();
	for( unsigned int debugIndex = 0; debugIndex < debugShapes.size(); debugIndex++ )
	{
		debugShapes[ debugIndex ] = nullptr;
	}
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetVisible()
{
	for( unsigned int debugIndex = 0; debugIndex < debugShapes.size(); debugIndex++ )
	{
		debugShapes[ debugIndex ]->m_isVisible = true;
		debugShapes[ debugIndex ]->m_isHidden = false;
	}
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetHidden()
{
	for( unsigned int debugIndex = 0; debugIndex < debugShapes.size(); debugIndex++ )
	{
		debugShapes[ debugIndex ]->m_isVisible = false;
		debugShapes[ debugIndex ]->m_isHidden = true;
	}
}

//-----------------------------------------------------------------------------------------------
void DebugRenderClear()
{
	debugShapes.clear();
	for( unsigned int debugIndex = 0; debugIndex < debugShapes.size(); debugIndex++ )
	{
		debugShapes[ debugIndex ] = nullptr;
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
					BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Images/SquirrelFixedFont" );

					std::vector<Vertex> tempVerts = debugShapes[ debugIndex ]->m_verts;
					Mat44 transform = GetBillboardTransform( BillboardType::FULL_OPPOSING, camera.GetCameraToWorldTransform(), debugShapes[ debugIndex ]->m_position );
					TransformVertexArray3D( tempVerts, transform );

					g_engine->m_render->RenderSetup( &font->GetTexture(), BlendMode::OPAQUE, Mat44() );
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
					BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Images/SquirrelFixedFont" );

					std::vector<Vertex> tempVerts = debugShapes[ debugIndex ]->m_verts;

					Mat44 transform = GetBillboardTransform( BillboardType::FULL_OPPOSING, camera.GetCameraToWorldTransform(), debugShapes[ debugIndex ]->m_position );
					TransformVertexArray3D( tempVerts, transform );	

					g_engine->m_render->RenderSetup( &font->GetTexture(), BlendMode::OPAQUE, Mat44() );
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
					BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Images/SquirrelFixedFont" );

					std::vector<Vertex> tempVerts = debugShapes[ debugIndex ]->m_verts;
					Mat44 transform = GetBillboardTransform( BillboardType::FULL_OPPOSING, camera.GetCameraToWorldTransform(), debugShapes[ debugIndex ]->m_position );
					TransformVertexArray3D( tempVerts, transform );

					g_engine->m_render->RenderSetup( &font->GetTexture(), BlendMode::OPAQUE, Mat44() );
					g_engine->m_render->DrawVertexArray( tempVerts );
				}
				else
				{
					std::vector<Vertex> fadedVerts = debugShapes[ debugIndex ]->m_verts;

					for( Vertex& vert : fadedVerts )
					{
						vert.m_color.r = static_cast<unsigned char>( (float) vert.m_color.r * 0.7f );
						vert.m_color.g = static_cast<unsigned char>( (float) vert.m_color.g * 0.7f );
						vert.m_color.b = static_cast<unsigned char>( (float) vert.m_color.b * 0.7f );
						vert.m_color.a = 60; 
					}

					g_engine->m_render->RenderSetup( nullptr, BlendMode::ALPHA, modelMatrix );
					g_engine->m_render->DrawVertexArray( fadedVerts );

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

}

//-----------------------------------------------------------------------------------------------
void DebugRenderEndFrame()
{
	for( unsigned int debugIndex = 0; debugIndex < debugShapes.size(); debugIndex++ )
	{
		if( debugShapes[ debugIndex ] == nullptr )
		{
			continue;
		}

		if( debugShapes[ debugIndex ]->m_timer.HasPeriodElapsed() )
		{
			debugShapes.erase( debugShapes.begin() + debugIndex);
		}
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldSphere( const Vec3& center, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* sphere = new DebugShape( center, EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::SOLID_CULL_BACK );
	AddVertsForSphere( sphere->m_verts, center, radius , 32, 16, startColor );
	debugShapes.push_back( sphere );
	if( duration >= 0 )
	{
		sphere->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireSphere( const Vec3& center, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* wireSphere = new DebugShape( center, EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::WIREFRAME_CULL_NONE );
	AddVertsForSphere( wireSphere->m_verts, center, radius, 32, 16, startColor );
	debugShapes.push_back( wireSphere );
	if( duration >= 0 )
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
	if( duration >= 0 )
	{ 
		wireCylinder->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldArrow( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* arrow = new DebugShape( Vec3(), EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::SOLID_CULL_BACK);
	AddVertsForArrow3D( arrow->m_verts, start, end, radius, 32, startColor );
	debugShapes.push_back( arrow );
	if( duration >= 0 )
	{
		arrow->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireArrow( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* arrow = new DebugShape( Vec3(), EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::WIREFRAME_CULL_NONE );
	AddVertsForArrow3D( arrow->m_verts, start, end, radius, 32, startColor );
	debugShapes.push_back( arrow );
	if( duration >= 0 )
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
void DebugAddWorldBasis( const Mat44& transform, float duration, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	Vec3 start = transform.GetTranslation3D();
	Vec3 iEnd = start + Vec3( 1.5f, 0.f, 0.f );
	Rgba8 iColor = Rgba8::RED;
	DebugAddWorldArrow( start, iEnd, 0.25f, duration, iColor, iColor, mode );

	Vec3 jEnd = start + Vec3( 0.f, 1.5f, 0.f );
	Rgba8 jColor = Rgba8::GREEN;
	DebugAddWorldArrow( start, jEnd, 0.25f, duration, jColor, jColor, mode );

	Vec3 kEnd = start + Vec3( 0.f, 0.f, 1.5f );
	Rgba8 kColor = Rgba8::BLUE;
	DebugAddWorldArrow( start, kEnd, 0.25f, duration, kColor, kColor, mode );
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldText( const std::string& text, const Mat44& transform, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	DebugShape* worldText = new DebugShape( transform.GetTranslation3D(), EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::SOLID_CULL_BACK, true, transform);
	BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Images/SquirrelFixedFont" );
	font->AddVertsForText3DAtOriginXForward( worldText->m_verts, Vec3(), textHeight, text, startColor, 1.f, alignment);
	debugShapes.push_back( worldText );
	if( duration >= 0 )
	{
		worldText->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldBillboardText( const std::string& text, const Vec3& origin, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{
	Vec3 center = origin;
	DebugShape* worldText = new DebugShape( center, EulerAngles(), duration, startColor, endColor, mode, RasterizerMode::SOLID_CULL_BACK, true );
	BitmapFont* font = g_engine->m_render->CreateOrGetBitmapFont( "Data/Images/SquirrelFixedFont" );
	font->AddVertsForText3DAtOriginXForward( worldText->m_verts, Vec3(), textHeight, text, startColor, 1.f, alignment );
	debugShapes.push_back( worldText );
	if( duration >= 0 )
	{
		worldText->m_timer.Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddScreenText( const std::string& text, const AABB2& box, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddMessage( const std::string& text, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE */ )
{

}

//-----------------------------------------------------------------------------------------------
bool Command_DebugRenderClear( EventArgs& args )
{
	return false;
}

//-----------------------------------------------------------------------------------------------
bool Command_DebugRenderToggle( EventArgs& args )
{
	return false;
}

