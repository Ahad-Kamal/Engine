#include "Engine/Core/DebugRender.hpp"
#include "Engine/Core/Vertex.hpp"
#include <vector>


//-----------------------------------------------------------------------------------------------
struct RenderInfo 
{
	DebugRenderConfig debugConfig;
	std::vector<Vertex> verts;
	bool isVisible = true;
	bool isHidden = false;
};
static RenderInfo renderInfo;

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemStartup( const DebugRenderConfig& config )
{
	renderInfo.debugConfig = config;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemShutdown()
{

}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetVisible()
{
	renderInfo.isVisible = true;
	renderInfo.isHidden = false;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetHidden()
{
	renderInfo.isVisible = false;
	renderInfo.isHidden = true;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderClear()
{
	renderInfo.verts.clear();
}

//-----------------------------------------------------------------------------------------------
void DebugRenderBeginFrame()
{

}

//-----------------------------------------------------------------------------------------------
void DebugRenderWorld( const Camera& camera )
{

}

//-----------------------------------------------------------------------------------------------
void DebugRenderScreen( const Camera& camera )
{

}

//-----------------------------------------------------------------------------------------------
void DebugRenderEndFrame()
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldSphere( const Vec3& center, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireSphere( const Vec3& center, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldCylinder( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireCylinder( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldArrow( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireArrow( const Vec3& start, const Vec3& end, float radius, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddBasis( const Mat44& transform, float duration, float length, float radius, float colorScale /*= 1.f*/, float alphaScale /*= 1.f*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldBasis( const Mat44& transform, float duration, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldText( const std::string& text, const Mat44& transform, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldBillboardText( const std::string& text, const Vec3& origin, float textHeight, const Vec2& alignment, float duration, const Rgba8& startColor /*= Rgba8::WHITE*/, const Rgba8& endColor /*= Rgba8::WHITE*/, DebugRenderMode mode /*= DebugRenderMode::USE_DEPTH */ )
{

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

