#pragma once
#include "Engine/Renderer/BitmapFont.hpp"
#include <vector>


//-----------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
struct IntVec2;
class Camera;
class Texture;


//-----------------------------------------------------------------------------------------------
struct RenderConfig
{
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
enum class BlendMode
{
	ALPHA,
	ADDITIVE,
};

//-----------------------------------------------------------------------------------------------
class Renderer
{
public:
	Renderer( RenderConfig const& config );
	~Renderer() ;
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void CreateRenderingContext();
	void ClearScreen( Rgba8 const& clearColor );
	void BeginCamera( Camera const& camera );
	void EndCamera( Camera const& camera );
	void DrawVertexArray( int numVertexes, Vertex const* vertexes );	
	void DrawVertexArray( std::vector<Vertex> const& verts );

	Texture* CreateOrGetTextureFromFile( char const* imageFilePath );
	BitmapFont* CreateOrGetBitmapFont( char const* bitmapFontFilePathWithNoExtension );
	void BindTexture( Texture* texture );
	void SetBlendMode( BlendMode blendMode );

private:
	Texture* GetTextureFromFileName( char const* imageFilePath );
	Texture* CreateTextureFromFile( char const* imageFilePath );
	Texture* CreateTextureFromData( char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData );
	BitmapFont* GetBitmapFontFromFileName( char const* bitmapFontFilePathWithNoExtension );
	BitmapFont* CreateBitmapFontFromFile( char const* bitmapFontFilePathWithNoExtension );

public:
	RenderConfig m_config;

private:
	std::vector<Texture*> m_loadedTextures;
	std::vector<BitmapFont*> m_loadedFonts;
};