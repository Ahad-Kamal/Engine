#pragma once
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Game/Framework/EngineBuildPreferences.hpp"
#include <vector>


//-----------------------------------------------------------------------------------------------
#define DX_SAFE_RELEASE( dxObject )	\
{									\
	if( ( dxObject ) != nullptr )	\
	{								\
		( dxObject )->Release();	\
		( dxObject ) = nullptr;		\
	}								\
}

//-----------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
struct IntVec2;
class Camera;
class Texture;

//-----------------------------------------------------------------------------------------------
struct ID3D11RasterizerState;
struct ID3D11RenderTargetView;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;
struct ID3D11BlendState;

//-----------------------------------------------------------------------------------------------
struct RenderConfig
{
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
#undef OPAQUE
enum class BlendMode
{
	ALPHA,
	ADDITIVE,
	OPAQUE,
	COUNT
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

	void DirectX11Startup();
	void DirectX11Shutdown();

	void CreateRenderingContext();
	void ClearScreen( Rgba8 const& clearColor );
	void BeginCamera( Camera const& camera );
	void EndCamera( Camera const& camera );
	void DrawVertexArray( int numVertexes, Vertex const* vertexes );	
	void DrawVertexArray( std::vector<Vertex> const& verts );
	void DrawVertexBuffer( VertexBuffer* vbo, unsigned int vertexCount );

	Texture* CreateOrGetTextureFromFile( char const* imageFilePath );
	BitmapFont* CreateOrGetBitmapFont( char const* bitmapFontFilePathWithNoExtension );
	void BindTexture( Texture* texture );
	void SetBlendMode( BlendMode blendMode );
	void SetStatesIfChanged();

	Shader* CreateShader( char const* shaderName );
	Shader* CreateShader( char const* shaderName, char const* shaderSource );
	bool CompileShaderToByteCode( std::vector<unsigned char>& outByteCode, char const* name,
		char const* source, char const* entryPoint, char const* target );
	void BindShader( Shader* shader );

	VertexBuffer* CreateVertexBuffer( const unsigned int size, unsigned int stride );
	void CopyCPUToGPU( const void* data, unsigned int size, VertexBuffer* vbo );
	void BindVertexBuffer( VertexBuffer* vbo );

	ConstantBuffer* CreateConstantBuffer( const unsigned int size );
	void CopyCPUToGPU( const void* data, unsigned int size, ConstantBuffer* cbo );
	void BindConstantBuffer( int slot, ConstantBuffer* cbo );

private:
	Texture* GetTextureFromFileName( char const* imageFilePath );
	Texture* CreateTextureFromFile( char const* imageFilePath );
	Texture* CreateTextureFromData( char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData );
	BitmapFont* GetBitmapFontFromFileName( char const* bitmapFontFilePathWithNoExtension );
	BitmapFont* CreateBitmapFontFromFile( char const* bitmapFontFilePathWithNoExtension );

public:
	RenderConfig m_config;

protected:
	std::vector<Shader*> m_loadedShaders;
	Shader* m_defaultShader = nullptr;
	Shader* m_currentShader = nullptr;
	VertexBuffer* m_immediateVBO = nullptr;
	ConstantBuffer* m_cameraCBO = nullptr;

	ID3D11Device* m_device = nullptr;
	ID3D11DeviceContext* m_deviceContext = nullptr;
	IDXGISwapChain* m_swapChain = nullptr;
	ID3D11RenderTargetView* m_renderTargetView = nullptr;
	ID3D11RasterizerState* m_rasterizerState = nullptr;

	ID3D11BlendState* m_blendState = nullptr;
	BlendMode m_desiredBlendMode = BlendMode::ALPHA;
	ID3D11BlendState* m_blendStates[ (int) ( BlendMode::COUNT ) ];

private:
	std::vector<Texture*> m_loadedTextures;
	std::vector<BitmapFont*> m_loadedFonts;
};