#pragma once
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Engine/Renderer/RenderTarget.hpp"
#include "Engine/Core/Image.hpp"
#include "Engine/Core/SkinnedVertex.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Window/DearImGui.hpp"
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
class StructuredBuffer;
struct RenderTexture;
struct ShadowMap;

#if defined( ENGINE_FBX_ENABLED )
namespace fbxsdk
{
	class FbxManager;
	class FbxScene;
}
class Mesh;
class Skeleton;
class Model;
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
enum class TopologyMode
{
	POINT_LIST,
	LINE_LIST,
	TRIANGLE_LIST,
	COUNT
};

//-----------------------------------------------------------------------------------------------
class Renderer
{
	friend class DearImGui;

public:
	Renderer( RenderConfig const& config );
	~Renderer() ;
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void DirectX11Startup();
	void DirectX11Shutdown();

	void ClearScreen( Rgba8 const& clearColor );
	void BeginCamera( Camera const& camera );
	void BeginCamera( Camera const& camera, Vec2 topLeft, float width, float height, bool createConstants = true );
	void EndCamera( Camera const& camera );

	void RenderSetup( Texture* texture = nullptr, BlendMode blendMode = BlendMode::OPAQUE, Mat44 const& modelToWorld = Mat44(), Rgba8 const& color = Rgba8::WHITE );
	void RenderSetup( Texture* diffuseTexture, Texture* normalTexture, BlendMode blendMode = BlendMode::OPAQUE, Mat44 const& modelToWorld = Mat44(), Rgba8 const& color = Rgba8::WHITE );

	//-----------------------------------------------------------------------------------------------
	// Draw Functions
	// Just Vertices
	void DrawVertexArray( int numVertexes, Vertex const* vertexes );	
	void DrawVertexArray( std::vector<Vertex> const& verts );

	// Vertices and Indices
	void DrawVertexArray( std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes );
	void DrawVertexArray( int numVertexes, int numIndexes, Vertex const* vertexes, unsigned int const* indexes );

	// With VBO and IBO
	void DrawVertexArray( std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes, VertexBuffer* vbo, IndexBuffer* ibo );
	void DrawVertexArray( int numVertexes, int numIndexes, Vertex const* vertexes, unsigned int const* indexes, VertexBuffer* vbo, IndexBuffer* ibo );

	// Skinned Vertices
	void DrawVertexArray( std::vector<SkinnedVertex> const& verts, std::vector<unsigned int> const& indexes, VertexBuffer* vbo, IndexBuffer* ibo );
	void DrawVertexArray( int numVertexes, int numIndexes, SkinnedVertex const* vertexes, unsigned int const* indexes, VertexBuffer* vbo, IndexBuffer* ibo );

	// Bypass CopyToGPU
	void DrawVertexArrayNoCopy( unsigned int numIndices, VertexBuffer* vbo, IndexBuffer* ibo );	

	// With Topology
	void DrawVertexArrayTopology( std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes, VertexBuffer* vbo, IndexBuffer* ibo, TopologyMode topology );
	void DrawVertexArrayTopology( int numVertexes, int numIndexes, Vertex const* vertexes, unsigned int const* indexes, VertexBuffer* vbo, IndexBuffer* ibo, TopologyMode topology );

	// With Topology (Skinned)
	void DrawVertexArrayTopology( std::vector<SkinnedVertex> const& verts, std::vector<unsigned int> const& indexes, VertexBuffer* vbo, IndexBuffer* ibo, TopologyMode topology );
	void DrawVertexArrayTopology( int numVertexes, int numIndexes, SkinnedVertex const* vertexes, unsigned int const* indexes, VertexBuffer* vbo, IndexBuffer* ibo, TopologyMode topology );

	// Draw Buffers
	void DrawVertexBuffer( VertexBuffer* vbo, unsigned int vertexCount, TopologyMode topology = TopologyMode::TRIANGLE_LIST );
	void DrawIndexedVertexBuffer( VertexBuffer* vbo, IndexBuffer* ibo, unsigned int indexCount, TopologyMode topology = TopologyMode::TRIANGLE_LIST );

	//-----------------------------------------------------------------------------------------------
	// Textures
	Texture* CreateOrGetTextureFromFile( char const* imageFilePath );
	BitmapFont* CreateOrGetBitmapFont( char const* bitmapFontFilePathWithNoExtension );
	void BindTexture( Texture* texture, int slot = 0 );
	void BindDefaultTextureToAll();

	// Constants
	void SetPerFrameConstants( int debugID, Vec3 const& cameraPosition );
	void SetModelConstants( const Mat44& modelToWorldTransform = Mat44(), const Rgba8& modelColor = Rgba8::WHITE );
	void SetBlurConstants( Vec2 texelSize, float t, unsigned int sampleCount, Vec2 smallerTexelSize = Vec2() );

	// Rendering Modes
	void SetBlendMode( BlendMode blendMode );
	void SetBlendStateIfChanged();
	void SetSamplerMode( SamplerMode samplerMode );
	void SetSamplerStateIfChanged();
	void SetRasterizerState( RasterizerMode rasterizerMode );
	void SetRasterizerStateIfChanged();
	void SetDepthMode( DepthMode depthMode );
	void SetDepthStateIfChanged();

	void ChangeBlendMode( BlendMode blendMode );
	void ChangeSamplerMode( SamplerMode samplerMode );
	void ChangeRasterizerState( RasterizerMode rasterizerMode );
	void ChangeDepthMode( DepthMode depthMode );

	// Shader
	Shader* GetDefaultShader();
	void	BindDefaultShader();
	Shader* CreateOrGetShader( const char* shaderName, VertexType vertexType = VertexType::VERTEX_PCU, bool makeGeoShader = false, bool makePixelShader = true );
	Shader* CreateShader( char const* shaderName, VertexType vertexType = VertexType::VERTEX_PCU, bool makeGeoShader = false, bool makePixelShader = true );
	Shader* CreateShader( char const* shaderName, char const* shaderSource, VertexType = VertexType::VERTEX_PCU, bool makeGeoShader = false, bool makePixelShader = true );
	bool CompileShaderToByteCode( std::vector<unsigned char>& outByteCode, char const* name,
		char const* source, char const* entryPoint, char const* target );
	void BindShader( Shader* shader );

	// Buffers
	VertexBuffer* CreateVertexBuffer( const unsigned int size, unsigned int stride );
	IndexBuffer* CreateIndexBuffer( const unsigned int size );
	void CopyCPUToGPU( const void* data, unsigned int size, VertexBuffer* vbo );
	void CopyCPUToGPU( const void* data, unsigned int size, IndexBuffer* ibo );
	void BindVertexBuffer( VertexBuffer* vbo, TopologyMode topology = TopologyMode::TRIANGLE_LIST );
	void BindIndexBuffer( IndexBuffer* ibo );

	ConstantBuffer* CreateConstantBuffer( const unsigned int size );
	void CopyCPUToGPU( const void* data, unsigned int size, ConstantBuffer* cbo );
	void BindConstantBuffer( int slot, ConstantBuffer* cbo );
	void BindStructuredBuffer( int slot, StructuredBuffer* sbo );

	// Post Processing
	void RenderEmissive( Camera* screenCamera ); // Currently Not Working

	Texture* CreateTextureFromShadowMap( ShadowMap* shadowMap );
	void BindShadowMap( ShadowMap* shadowMap );
	void UnbindShadowMap();
	void BindShadowMapTexture( ShadowMap* shadowMap, int slot );
	ShadowMap* CreateShadowMap( unsigned int width, unsigned int height );

	// Misc
	ID3D11Device* GetDevice();
	Texture* GetDefaultDiffuseTexture();
	void CreateMissingTexture();
	Texture* GetMissingTexure();

private:
	Texture* GetTextureFromFileName( char const* imageFilePath );
	Texture* CreateTextureFromFile( char const* imageFilePath );
	Texture* CreateTextureFromData( char const* name, IntVec2 dimensions, int bytesPerTexel = 0, uint8_t* texelData = 0 );
	Image	 CreateImageFromFile( char const* imageFilePath );
	Texture* CreateTextureFromImage( const Image& image, const char* name, unsigned int mipLevels = 1 );
	BitmapFont* GetBitmapFontFromFileName( char const* bitmapFontFilePathWithNoExtension );
	BitmapFont* CreateBitmapFontFromFile( char const* bitmapFontFilePathWithNoExtension );
	Shader* GetShaderFromFileName( char const* imageFilePath );

	void CreateBlendStates();
	void CreateSamplerStates();
	void CreateRasterizerStates();
	void CreateDepthStencilStates();

#if defined( ENGINE_FBX_ENABLED )
public:
	fbxsdk::FbxScene* CreateOrGetFbxScene( const char* fbxSceneFilePath );
	Mesh* CreateOrGetMesh( const char* fbxMeshFilePath, Skeleton* skeleton );
	Skeleton* CreateOrGetSkeleton( const char* fbxSkelFilePath );
	Model* CreateOrGetModel( const char* fbxModelFilePath );
	fbxsdk::FbxManager* GetFbxManager();

private:
	void FbxStartup();
	void FbxShutdown();

	fbxsdk::FbxScene* CreateFbxSceneFromFile( char const* fbxSceneFilePath );
	fbxsdk::FbxScene* GetFbxSceneFromFile( char const* fbxSceneFilePath );
	Mesh* CreateMeshFromFile( std::string const& fbxModelFilePath, Skeleton* skeleton );
	Mesh* GetMeshFromFile( std::string const& fbxModelFilePath );
	Skeleton* CreateSkeletonFromFile( std::string const& fbxSkelFilePath );
	Skeleton* GetSkeletonFromFile( std::string const& fbxSkelFilePath );
#endif

public:
	RenderConfig m_config;

protected:
	Shader* m_defaultShader = nullptr;
	Shader* m_currentShader = nullptr;

	Texture* m_defaultDiffuseTexture = nullptr;
	Texture* m_defaultNormalTexture = nullptr;
	Texture* m_defaultSpecGlossEmitTexture = nullptr;
	Texture* m_defaultMetallicTexture = nullptr;
	Texture* m_defaultRoughnessTexture = nullptr;
	Texture* m_missingTexture = nullptr;

	VertexBuffer* m_immediateVBO = nullptr;
	IndexBuffer* m_immediateIBO = nullptr;

	ConstantBuffer* m_perFrameCBO = nullptr;
	ConstantBuffer* m_cameraCBO = nullptr;
	ConstantBuffer* m_modelCBO = nullptr;
	ConstantBuffer* m_blurCBO = nullptr;

	ID3D11Device* m_device = nullptr;
	ID3D11DeviceContext* m_deviceContext = nullptr;
	IDXGISwapChain* m_swapChain = nullptr;
	ID3D11RenderTargetView* m_backBufferRTV = nullptr;

	RasterizerMode m_desiredRasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	BlendMode m_desiredBlendMode = BlendMode::ALPHA;
	SamplerMode m_desiredSamplerMode = SamplerMode::POINT_CLAMP;
	DepthMode m_desiredDepthMode = DepthMode::READ_WRITE_LESS_EQUAL;

	ID3D11RasterizerState* m_rasterizerState = nullptr;
	ID3D11RasterizerState* m_rasterizerStates[ (int) ( RasterizerMode::COUNT ) ];

	ID3D11BlendState* m_blendState = nullptr;
	ID3D11BlendState* m_blendStates[ (int) ( BlendMode::COUNT ) ];

	ID3D11SamplerState* m_samplerState = nullptr;
	ID3D11SamplerState* m_samplerStates[ (int) ( SamplerMode::COUNT ) ];

	ID3D11Texture2D* m_depthStencilTexture = nullptr;
	ID3D11DepthStencilView* m_depthStencilDSV= nullptr;

	ID3D11DepthStencilState* m_depthStencilState = nullptr;
	ID3D11DepthStencilState* m_depthStencilStates[ (int) ( DepthMode::COUNT ) ];

	std::vector<ShadowMap*> m_shadowMaps;

	RenderTexture* m_emissiveTexture = nullptr;
	RenderTexture* m_blurredEmissiveTexture = nullptr;

private:
#if defined( ENGINE_FBX_ENABLED )

	fbxsdk::FbxManager* m_fbxManager;
	std::vector<fbxsdk::FbxScene*> m_loadedFbxScenes;

#endif

	std::vector<Texture*> m_loadedTextures;
	std::vector<BitmapFont*> m_loadedFonts;
	std::vector<Shader*> m_loadedShaders;
	RenderTextures m_blurDownTextures;
	RenderTextures m_blurUpTextures;
};