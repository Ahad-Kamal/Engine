#pragma once
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Engine/Core/Image.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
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
struct Vertex;
struct IntVec2;
class Camera;
class Texture;

#if defined( ENGINE_FBX_ENABLED )
namespace fbxsdk
{
	class FbxManager;
	class FbxScene;
}
#endif

//-----------------------------------------------------------------------------------------------
struct ID3D11RasterizerState;
struct ID3D11RenderTargetView;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;
struct ID3D11BlendState;
struct ID3D11SamplerState;
struct ID3D11Texture2D;
struct ID3D11DepthStencilView;
struct ID3D11DepthStencilState;

//-----------------------------------------------------------------------------------------------
struct RenderConfig
{
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
struct LightSettings
{
	LightSettings() = default;
	LightSettings( Vec3 sunDirection, float sunIntensity, float ambientIntesity );

	Vec3 m_sunDirection = Vec3();
	float m_sunIntensity = 0.f;
	float m_ambientIntensity = 1.f;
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
enum class SamplerMode
{
	POINT_CLAMP,
	BILINEAR_WRAP,
	COUNT
};

//-----------------------------------------------------------------------------------------------
enum class RasterizerMode
{
	SOLID_CULL_NONE,
	SOLID_CULL_BACK,
	WIREFRAME_CULL_NONE,
	WIREFRAME_CULL_BACK,
	COUNT
};

//-----------------------------------------------------------------------------------------------
enum class DepthMode
{
	DISABLED,
	READ_ONLY_ALWAYS,
	READ_ONLY_LESS_EQUAL,
	READ_WRITE_LESS_EQUAL,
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

#if defined( ENGINE_FBX_ENABLED )
	void FbxStartup();
	void FbxShutdown();
#endif

	void CreateRenderingContext();
	void ClearScreen( Rgba8 const& clearColor );
	void BeginCamera( Camera const& camera );
	void BeginCamera( Camera const& camera, Vec2 topLeft, float width, float height );
	void EndCamera( Camera const& camera );

	void RenderSetup( Texture* texture = nullptr, BlendMode blendMode = BlendMode::OPAQUE, Mat44 const& modelToWorld = Mat44(), Rgba8 const& color = Rgba8::WHITE,
					LightSettings const& lightConstants = LightSettings() );
	void RenderSetup( Texture* diffuseTexture, Texture* normalTexture, BlendMode blendMode = BlendMode::OPAQUE, Mat44 const& modelToWorld = Mat44(), 
					Rgba8 const& color = Rgba8::WHITE, LightSettings const& lightConstants = LightSettings() );

	void DrawVertexArray( int numVertexes, Vertex const* vertexes );	
	void DrawVertexArray( std::vector<Vertex> const& verts );

	void DrawVertexArray( std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes );
	void DrawVertexArray( int numVertexes, int numIndexes, Vertex const* vertexes, unsigned int const* indexes );

	void DrawVertexArray( std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes, VertexBuffer* vbo, IndexBuffer* ibo );
	// TO-DO: Get rid of the CPU to GPU calls or make another version that doesn't do that
	void DrawVertexArray( int numVertexes, int numIndexes, Vertex const* vertexes, unsigned int const* indexes, VertexBuffer* vbo, IndexBuffer* ibo );

	void DrawVertexBuffer( VertexBuffer* vbo, unsigned int vertexCount );
	void DrawIndexedVertexBuffer( VertexBuffer* vbo, IndexBuffer* ibo, unsigned int indexCount );

	Texture* CreateOrGetTextureFromFile( char const* imageFilePath );
	BitmapFont* CreateOrGetBitmapFont( char const* bitmapFontFilePathWithNoExtension );
	void BindTexture( Texture* texture, int slot = 0 );

	void SetBlendMode( BlendMode blendMode );
	void SetBlendStateIfChanged();
	void SetSamplerMode( SamplerMode samplerMode );
	void SetSamplerStateIfChanged();
	void SetPerFrameConstants( int debugID );
	void SetLightConstants( const Vec3& sunDirection, float sunIntensity, float ambientIntensity );
	void SetModelConstants( const Mat44& modelToWorldTransform = Mat44(), const Rgba8& modelColor = Rgba8::WHITE );
	void SetRasterizerState( RasterizerMode rasterizerMode );
	void SetRasterizerStateIfChanged();
	void SetDepthMode( DepthMode depthMode );
	void SetDepthStateIfChanged();

	void ChangeBlendMode( BlendMode blendMode );
	void ChangeSamplerMode( SamplerMode samplerMode );
	void ChangeRasterizerState( RasterizerMode rasterizerMode );
	void ChangeDepthMode( DepthMode depthMode );

	Shader* CreateOrGetShader( const char* shaderName, VertexType vertexType = VertexType::VERTEX_PCU );
	Shader* CreateShader( char const* shaderName, VertexType vertexType = VertexType::VERTEX_PCU );
	Shader* CreateShader( char const* shaderName, char const* shaderSource, VertexType = VertexType::VERTEX_PCU  );
	bool CompileShaderToByteCode( std::vector<unsigned char>& outByteCode, char const* name,
		char const* source, char const* entryPoint, char const* target );
	void BindShader( Shader* shader );

	VertexBuffer* CreateVertexBuffer( const unsigned int size, unsigned int stride );
	IndexBuffer* CreateIndexBuffer( const unsigned int size );
	void CopyCPUToGPU( const void* data, unsigned int size, VertexBuffer* vbo );
	void CopyCPUToGPU( const void* data, unsigned int size, IndexBuffer* ibo );
	void BindVertexBuffer( VertexBuffer* vbo );
	void BindIndexBuffer( IndexBuffer* ibo );

	ConstantBuffer* CreateConstantBuffer( const unsigned int size );
	void CopyCPUToGPU( const void* data, unsigned int size, ConstantBuffer* cbo );
	void BindConstantBuffer( int slot, ConstantBuffer* cbo );

#if defined( ENGINE_FBX_ENABLED )
	fbxsdk::FbxScene* CreateOrGetFbxScene( const char* fbxSceneFilePath );
#endif

	ID3D11Device* GetDevice();
	Texture* GetDefaultDiffuseTexture();

private:
	Texture* GetTextureFromFileName( char const* imageFilePath );
	Texture* CreateTextureFromFile( char const* imageFilePath );
	Texture* CreateTextureFromData( char const* name, IntVec2 dimensions, int bytesPerTexel = 0, uint8_t* texelData = 0 );
	Image	 CreateImageFromFile( char const* imageFilePath );
	Texture* CreateTextureFromImage( const Image& image, const char* name );
	BitmapFont* GetBitmapFontFromFileName( char const* bitmapFontFilePathWithNoExtension );
	BitmapFont* CreateBitmapFontFromFile( char const* bitmapFontFilePathWithNoExtension );
	Shader* GetShaderFromFileName( char const* imageFilePath );

#if defined( ENGINE_FBX_ENABLED )
	fbxsdk::FbxScene* CreateFbxSceneFromFile( char const* fbxSceneFilePath );
	fbxsdk::FbxScene* GetFbxSceneFromFile( char const* fbxSceneFilePath );
#endif

	void CreateBlendStates();
	void CreateSamplerStates();
	void CreateRasterizerStates();
	void CreateDepthStencilStates();

public:
	RenderConfig m_config;

protected:
	Shader* m_defaultShader = nullptr;
	Shader* m_currentShader = nullptr;
	Texture* m_defaultDiffuseTexture = nullptr;
	Texture* m_defaultNormalTexture = nullptr;
	VertexBuffer* m_immediateVBO = nullptr;
	IndexBuffer* m_immediateIBO = nullptr;

	ConstantBuffer* m_perFrameCBO = nullptr;
	ConstantBuffer* m_lightCBO = nullptr;
	ConstantBuffer* m_cameraCBO = nullptr;
	ConstantBuffer* m_modelCBO = nullptr;

	ID3D11Device* m_device = nullptr;
	ID3D11DeviceContext* m_deviceContext = nullptr;
	IDXGISwapChain* m_swapChain = nullptr;
	ID3D11RenderTargetView* m_renderTargetView = nullptr;

	ID3D11RasterizerState* m_rasterizerState = nullptr;
	RasterizerMode m_desiredRasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	ID3D11RasterizerState* m_rasterizerStates[ (int) ( RasterizerMode::COUNT ) ];

	ID3D11BlendState* m_blendState = nullptr;
	BlendMode m_desiredBlendMode = BlendMode::ALPHA;
	ID3D11BlendState* m_blendStates[ (int) ( BlendMode::COUNT ) ];

	ID3D11SamplerState* m_samplerState = nullptr;
	SamplerMode m_desiredSamplerMode = SamplerMode::POINT_CLAMP;
	ID3D11SamplerState* m_samplerStates[ (int) ( SamplerMode::COUNT ) ];

	ID3D11Texture2D* m_depthStencilTexture = nullptr;
	ID3D11DepthStencilView* m_depthStencilDSV= nullptr;

	ID3D11DepthStencilState* m_depthStencilState = nullptr;
	DepthMode m_desiredDepthMode = DepthMode::READ_WRITE_LESS_EQUAL;
	ID3D11DepthStencilState* m_depthStencilStates[ (int) ( DepthMode::COUNT ) ];

#if defined( ENGINE_FBX_ENABLED )
	fbxsdk::FbxManager* m_fbxManager;
#endif

private:
	std::vector<Texture*> m_loadedTextures;
	std::vector<BitmapFont*> m_loadedFonts;
	std::vector<Shader*> m_loadedShaders;

#if defined( ENGINE_FBX_ENABLED )
	std::vector<fbxsdk::FbxScene*> m_loadedFbxScenes;
#endif
};