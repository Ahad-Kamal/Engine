#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/DefaultShader.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Image.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/3DAnimation/FbxUtills.hpp"
#include "ThirdParty/stb/stb_image.h"
#include <cstdint>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
//#include <gl/gl.h> 
//#pragma comment( lib, "opengl32" ) 
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

#if defined(_DEBUG)
#define ENGINE_DEBUG_RENDER
#endif

#if defined(ENGINE_DEBUG_RENDER)
#include <dxgidebug.h>
#pragma comment(lib, "dxguid.lib")
#endif

#if defined(ENGINE_DEBUG_RENDER)
void* m_dxgiDebug = nullptr;
void* m_dxgiDebugModule = nullptr;
#endif

#if defined(OPAQUE)
#undef OPAQUE
#endif

#if defined( ENGINE_FBX_ENABLED )
#include "Engine/3DAnimation/FbxUtills.hpp"
#include "Engine/3DAnimation/Mesh.hpp"
#include "Engine/3DAnimation/Skeleton.hpp"
#include "Engine/3DAnimation/Model.hpp"
#endif


//-----------------------------------------------------------------------------------------------
HGLRC m_apiRenderingContext = nullptr;

//	register(b0) = Engine/System-Level constants (e.g. debug)	-- updated rarely
//	register(b1) = Per-Frame constants (e.g. time)				-- updated once per frame, maybe in Renderer::BeginFrame
//	register(b2) = Camera constants (e.g. view/proj matrices)	-- updated once in each Renderer::CameraBegin
//	register(b3) = Model constants (e.g. model matrix & tint)	-- updated once before each Renderer::DrawVertexBuffer call
//	b4-b7 = Other Engine-reserved slots
//	b8-b13 = Other Game-specific slots
//-----------------------------------------------------------------------------------------------
struct PerFrameConstants
{
	float c_time;
	Vec3 c_cameraPosition = Vec3();
	int c_debugID = 0;
	float PER_FRAME_EMPTY_PADDING[ 3 ];
};
static const int k_perFrameConstantSlot = 1;

//-----------------------------------------------------------------------------------------------
struct CameraConstants
{
	Mat44 c_worldToCameraTransform;	// View Transform
	Mat44 c_cameraToRenderTransform;	// Non-standard transform from game to DirectX conventions
	Mat44 c_renderToClipTransform;	// Projection transform
};
static const int k_cameraConstantSlot = 2;

//-----------------------------------------------------------------------------------------------
struct ModelConstants
{
	Mat44 c_modelToWorldTransform;
	float c_modelColor[ 4 ];
};
static const int k_modelConstantsSlot = 3;

//-----------------------------------------------------------------------------------------------
struct BlurConstants
{
	Vec2 c_texelSize;
	Vec2 c_smallerTexelSize;
	float c_lerpT;
	unsigned int c_sampleCount;
	Vec2 BLUR_EMPTY_PADDING;
};
static const int k_blurConstantsSlot = 5;

//-----------------------------------------------------------------------------------------------
Renderer::Renderer( RenderConfig const& config )
	: m_config( config )
{

}

//-----------------------------------------------------------------------------------------------
Renderer::~Renderer()
{

}

//-----------------------------------------------------------------------------------------------
void Renderer::Startup()
{
	DirectX11Startup();
#if defined( ENGINE_FBX_ENABLED )
	FbxStartup();
#endif
	CreateRenderingContext();
	SetBlendMode( BlendMode::ALPHA );
}

//-----------------------------------------------------------------------------------------------
void Renderer::Shutdown()
{
#if defined( ENGINE_FBX_ENABLED )
	FbxShutdown();
#endif
	DirectX11Shutdown();
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginFrame()
{
	// Update States
	SetBlendStateIfChanged();
	SetSamplerStateIfChanged();

	// Set render targets
	ID3D11RenderTargetView* RTVs[] = { m_backBufferRTV, m_emissiveTexture->m_renderTargetView };
	m_deviceContext->OMSetRenderTargets( 2, RTVs, m_depthStencilDSV );
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndFrame()
{
	// "Present" the back buffer by swapping the front (visible) and back (working) screen buffers
	//HDC displayDeviceContext = static_cast<HDC>( g_engine->m_window->m_displayDeviceContext );
	//SwapBuffers( displayDeviceContext ); // Noe: call this only once at the very end of each frame

	// Present
	HRESULT hr;
	hr = m_swapChain->Present( 0, 0 );
	if( hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET )
	{
		ERROR_AND_DIE( "Device has been lost, application will now terminate" );
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::DirectX11Startup()
{
	// Create debug module
#if defined(ENGINE_DEBUG_RENDER)
	m_dxgiDebugModule = ( void* )::LoadLibraryA( "dxgidebug.dll" );
	if( m_dxgiDebugModule == nullptr )
	{
		ERROR_AND_DIE( "Could not load dxgidebug.dll." );
	}

	typedef HRESULT( WINAPI* GetDebugModuleCB )( REFIID, void** );
	( ( GetDebugModuleCB )::GetProcAddress( (HMODULE)m_dxgiDebugModule, "DXGIGetDebugInterface" ) )
		( __uuidof( IDXGIDebug ), &m_dxgiDebug );

	if( m_dxgiDebug == nullptr )
	{
		ERROR_AND_DIE( "Could not load debug module." );
	}
#endif

	unsigned int deviceFlags = 0;
#if defined(ENGINE_DEBUG_RENDER)
	deviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	// Create device and swap chain
	DXGI_SWAP_CHAIN_DESC swapChainDesc = { };
	swapChainDesc.BufferDesc.Width = g_engine->m_window->GetClientDimensions().x;
	swapChainDesc.BufferDesc.Height = g_engine->m_window->GetClientDimensions().y;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.BufferCount = 2;
	swapChainDesc.OutputWindow = static_cast<HWND>( g_engine->m_window->GetHwnd() );
	swapChainDesc.Windowed = true;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	HRESULT hr;
	hr = D3D11CreateDeviceAndSwapChain(
		nullptr, D3D_DRIVER_TYPE_HARDWARE, NULL, deviceFlags,
		nullptr, 0, D3D11_SDK_VERSION, &swapChainDesc,
		&m_swapChain, &m_device, nullptr, &m_deviceContext
	);
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Could not Create D3D 11 device and swap chain" )
	}

	// Get back buffer texture
	ID3D11Texture2D* backBuffer;
	hr = m_swapChain->GetBuffer( 0, __uuidof( ID3D11Texture2D ), (void**)&backBuffer );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Could not get swap chain buffer" );
	}

	hr = m_device->CreateRenderTargetView( backBuffer, NULL, &m_backBufferRTV );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Could create render target view for swap chain buffer" )
	}

	backBuffer->Release();

	IntVec2 clientDimensions = g_engine->m_window->GetClientDimensions();
	m_emissiveTexture = RenderTexture::CreateRenderTexture( clientDimensions.x, clientDimensions.y );
	m_blurredEmissiveTexture = RenderTexture::CreateRenderTexture( clientDimensions.x, clientDimensions.y );
	RenderTexture::CreateBlurTextures( m_blurUpTextures, m_blurDownTextures, clientDimensions.x, clientDimensions.y );

	// Create shader
	m_defaultShader = CreateShader( "Default", g_defaultShaderSource );
	m_loadedShaders.push_back( m_defaultShader );
	m_currentShader = m_defaultShader;

	// Bind shader
	BindShader( m_currentShader );

	// Create Vertex Buffer
	unsigned int vertexSize = sizeof( Vertex );
	m_immediateVBO = CreateVertexBuffer( 1, vertexSize );

	// Create Index Buffer
	m_immediateIBO = CreateIndexBuffer( 1 );

	// Create Constant Buffers
	m_perFrameCBO = CreateConstantBuffer( sizeof( PerFrameConstants ) );
	m_cameraCBO = CreateConstantBuffer( sizeof( CameraConstants ) );
	m_modelCBO = CreateConstantBuffer( sizeof( ModelConstants ) );
	m_blurCBO = CreateConstantBuffer( sizeof( BlurConstants ) );

	// Set rasterizer state
	CreateRasterizerStates();
	m_deviceContext->RSSetState( m_rasterizerStates[ (int) RasterizerMode::SOLID_CULL_BACK ] );

	// Create blend states
	CreateBlendStates();

	// Set default blend mode
	SetBlendMode( BlendMode::ALPHA );
	SetBlendStateIfChanged();

	// Create default textures
	Image defaultDiffuseImage = Image( IntVec2( 2, 2 ), Rgba8::WHITE );
	m_defaultDiffuseTexture = CreateTextureFromImage( defaultDiffuseImage, defaultDiffuseImage.GetImageFilePath().c_str() );
	Image defaultNormalImage = Image( IntVec2( 2, 2 ), Rgba8::NORMAL );
	m_defaultNormalTexture = CreateTextureFromImage( defaultNormalImage, defaultNormalImage.GetImageFilePath().c_str() );
	Image defaultSpecGlossEmitImage = Image( IntVec2( 2, 2 ), Rgba8( 127, 127, 0 ) );
	m_defaultSpecGlossEmitTexture = CreateTextureFromImage( defaultSpecGlossEmitImage, defaultSpecGlossEmitImage.GetImageFilePath().c_str() );
	Image defaultMetallicTexture = Image( IntVec2( 2, 2 ), Rgba8::BLACK );
	m_defaultMetallicTexture = CreateTextureFromImage( defaultMetallicTexture, defaultMetallicTexture.GetImageFilePath().c_str() );
	Image defaultRoughnessTexture = Image( IntVec2( 2, 2 ), Rgba8::GREY );
	m_defaultRoughnessTexture = CreateTextureFromImage( defaultRoughnessTexture, defaultRoughnessTexture.GetImageFilePath().c_str() );
	Image missingTextureImage = Image( "Data/Images/MissingTexture.png" );
	m_missingTexture = CreateTextureFromImage( missingTextureImage, missingTextureImage.GetImageFilePath().c_str() );

	// Bind default texture
	BindDefaultTextureToAll();

	// Create Sampler Modes
	CreateSamplerStates();

	// Set default sampler mode
	SetSamplerMode( SamplerMode::POINT_CLAMP );
	SetSamplerStateIfChanged();

	// Create Depth Stencil
	D3D11_TEXTURE2D_DESC depthTextureDesc = {};
	depthTextureDesc.Width = g_engine->m_window->GetClientDimensions().x;
	depthTextureDesc.Height = g_engine->m_window->GetClientDimensions().y;
	depthTextureDesc.MipLevels = 1;
	depthTextureDesc.ArraySize = 1;
	depthTextureDesc.Usage = D3D11_USAGE_DEFAULT;
	depthTextureDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthTextureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	depthTextureDesc.SampleDesc.Count = 1;

	hr = m_device->CreateTexture2D( &depthTextureDesc, nullptr, &m_depthStencilTexture );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Could not create texture for depth stencil" );
	}

	hr = m_device->CreateDepthStencilView( m_depthStencilTexture, nullptr, &m_depthStencilDSV );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Could not create depth stencil view" );
	}

	// Create Depth Stencil Modes
	CreateDepthStencilStates();
	
	SetDepthMode( DepthMode::READ_WRITE_LESS_EQUAL );
	SetDepthStateIfChanged();
}

//-----------------------------------------------------------------------------------------------
void Renderer::DirectX11Shutdown()
{
	for( unsigned int index = 0; index < m_loadedFonts.size(); index++ )
	{
		delete m_loadedFonts[ index ];
		m_loadedFonts[ index ] = nullptr;
	}
	m_loadedFonts.clear();

	for( unsigned int index = 0; index < m_loadedTextures.size(); index++ )
	{
		delete m_loadedTextures[ index ];
		m_loadedTextures[ index ] = nullptr;
	}
	m_loadedTextures.clear();

	delete m_defaultDiffuseTexture;
	m_defaultDiffuseTexture = nullptr;
	delete m_defaultNormalTexture;
	m_defaultNormalTexture = nullptr;
	delete m_defaultSpecGlossEmitTexture;
	m_defaultSpecGlossEmitTexture = nullptr;
	delete m_defaultMetallicTexture;
	m_defaultMetallicTexture = nullptr;
	delete m_defaultRoughnessTexture;
	m_defaultRoughnessTexture = nullptr;
	delete m_missingTexture;
	m_missingTexture = nullptr;

	for( unsigned int index = 0; index < m_blurDownTextures.size(); index++ )
	{
		delete m_blurDownTextures[ index ];
		m_blurDownTextures[ index ] = nullptr;
	}
	for( unsigned int index = 0; index < m_blurUpTextures.size(); index++ )
	{
		delete m_blurUpTextures[ index ];
		m_blurUpTextures[ index ] = nullptr;
	}
	delete m_emissiveTexture;
	m_emissiveTexture = nullptr;
	delete m_blurredEmissiveTexture;
	m_blurredEmissiveTexture = nullptr;

	for( int mode = 0; mode < (int)RasterizerMode::COUNT; mode++ )
	{
		DX_SAFE_RELEASE( m_rasterizerStates[ mode ] );
		m_rasterizerStates[ mode ] = nullptr;
	}
	m_rasterizerState = nullptr;

	delete m_immediateVBO;
	m_immediateVBO = nullptr;
	delete m_immediateIBO;
	m_immediateIBO = nullptr;

	delete m_perFrameCBO;
	m_perFrameCBO = nullptr;
	delete m_cameraCBO;
	m_cameraCBO = nullptr;
	delete m_modelCBO;
	m_modelCBO = nullptr;
	delete m_blurCBO;
	m_blurCBO = nullptr;

	DX_SAFE_RELEASE( m_depthStencilTexture );
	DX_SAFE_RELEASE( m_depthStencilDSV );

	for( unsigned int index = 0; index < m_loadedShaders.size(); index++ )
	{
		delete m_loadedShaders[ index ];
		m_loadedShaders[ index ] = nullptr;
	}
	m_currentShader = nullptr;

	for( int mode = 0; mode < (int)BlendMode::COUNT; mode++ )
	{
		DX_SAFE_RELEASE( m_blendStates[ mode ] );
		m_blendStates[ mode ] = nullptr;
	}
	m_blendState = nullptr;

	for( int mode = 0; mode < (int)SamplerMode::COUNT; mode++ )
	{
		DX_SAFE_RELEASE( m_samplerStates[ mode ] );
		m_samplerStates[ mode ] = nullptr;
	}
	m_samplerState = nullptr;

	for( int mode = 0; mode < (int)DepthMode::COUNT; mode++ )
	{
		DX_SAFE_RELEASE( m_depthStencilStates[ mode ] );
		m_depthStencilStates[ mode ] = nullptr;
	}
	m_depthStencilState = nullptr;

	DX_SAFE_RELEASE( m_backBufferRTV );
	DX_SAFE_RELEASE( m_swapChain );
	DX_SAFE_RELEASE( m_deviceContext );
	DX_SAFE_RELEASE( m_device );

	// Report error leaks and release debug module
#if defined(ENGINE_DEBUG_RENDER)
	( (IDXGIDebug*)m_dxgiDebug )->ReportLiveObjects(
		DXGI_DEBUG_ALL,
		(DXGI_DEBUG_RLO_FLAGS)( DXGI_DEBUG_RLO_DETAIL | DXGI_DEBUG_RLO_IGNORE_INTERNAL )
	);

	( (IDXGIDebug*)m_dxgiDebug )->Release();
	m_dxgiDebug = nullptr;

	::FreeLibrary( (HMODULE)m_dxgiDebugModule );
	m_dxgiDebugModule = nullptr;
#endif
}

#if defined( ENGINE_FBX_ENABLED )
//-----------------------------------------------------------------------------------------------
void Renderer::FbxStartup()
{
	InitializeFbxManager( m_fbxManager );
}

//-----------------------------------------------------------------------------------------------
void Renderer::FbxShutdown()
{
	for( unsigned int index = 0; index < m_loadedFbxScenes.size(); index++ )
	{
		m_loadedFbxScenes[ index ]->Destroy();
		m_loadedFbxScenes[ index ] = nullptr;
	}
	m_loadedFbxScenes.clear();

	m_fbxManager->Destroy();
	m_fbxManager = nullptr;
}
#endif

//-----------------------------------------------------------------------------------------------
void Renderer::CreateRenderingContext()
{
	//// Creates an OpenGL rendering context (RC) and binds it to the current window's device context (DC)
	//PIXELFORMATDESCRIPTOR pixelFormatDescriptor;
	//memset(&pixelFormatDescriptor, 0, sizeof(pixelFormatDescriptor));
	//pixelFormatDescriptor.nSize = sizeof(pixelFormatDescriptor);
	//pixelFormatDescriptor.nVersion = 1;
	//pixelFormatDescriptor.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	//pixelFormatDescriptor.iPixelType = PFD_TYPE_RGBA;
	//pixelFormatDescriptor.cColorBits = 24;
	//pixelFormatDescriptor.cDepthBits = 24;
	//pixelFormatDescriptor.cAccumBits = 0;
	//pixelFormatDescriptor.cStencilBits = 8;

	//HWND windowHandle = ::GetActiveWindow();
	//HDC displayDeviceContext = GetDC( windowHandle );

	//// These two OpenGL-like functions (wglCreateContext and wglMakeCurrent) will remain here for now.
	//int pixelFormatCode = ChoosePixelFormat(displayDeviceContext, &pixelFormatDescriptor);
	//SetPixelFormat(displayDeviceContext, pixelFormatCode, &pixelFormatDescriptor);
	//m_apiRenderingContext = wglCreateContext(displayDeviceContext);
	//wglMakeCurrent(displayDeviceContext, m_apiRenderingContext);

	//// #SD1ToDo: move all OpenGL functions (including those below) to Renderer.cpp (only!)
	//glEnable(GL_BLEND);
	//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

//-----------------------------------------------------------------------------------------------
void Renderer::ClearScreen( Rgba8 const& clearColor)
{
	//glClearColor( clearColor.r, clearColor.g, clearColor.b, clearColor.a ); // Note; glClearColor takes colors as floats in [0,1], not bytes in [0,255]
	//glClear( GL_COLOR_BUFFER_BIT ); // ALWAYS clear the screen at the top of each frame's Render()!
	//Rgba8 clearColor( 127, 127, 127 );

	// Clear the screen
	float colorAsFloats[ 4 ];
	clearColor.GetAsFloats( colorAsFloats );
	m_deviceContext->ClearRenderTargetView( m_backBufferRTV, colorAsFloats );

	float blackAsFloats[ 4 ] = { 0.f, 0.f, 0.f, 1.f };
	m_deviceContext->ClearRenderTargetView( m_emissiveTexture->m_renderTargetView, blackAsFloats );
	m_deviceContext->ClearRenderTargetView( m_blurredEmissiveTexture->m_renderTargetView, blackAsFloats );
	for( unsigned int index = 0; index < m_blurDownTextures.size(); index++ )
	{
		m_deviceContext->ClearRenderTargetView( m_blurDownTextures[ index ]->m_renderTargetView, blackAsFloats);
	}
	for( unsigned int index = 0; index < m_blurUpTextures.size(); index++ )
	{
		m_deviceContext->ClearRenderTargetView( m_blurUpTextures[ index ]->m_renderTargetView, blackAsFloats );
	}

	m_deviceContext->ClearDepthStencilView( m_depthStencilDSV, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0 );
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginCamera( Camera const& camera )
{
	//glLoadIdentity();
	//glOrtho( camera.GetOrthoBottomLeft().x , camera.GetOrthoTopRight().x, camera.GetOrthoBottomLeft().y, camera.GetOrthoTopRight().y, 0.f, 1.f); // arguments are: xLeft, xRight, yBottom, yTop, zNear, zFar
	
	// Set viewport
	D3D11_VIEWPORT viewport = { };
	viewport.TopLeftX = 0.f;
	viewport.TopLeftY = 0.f;
	viewport.Width = static_cast<float>( g_engine->m_window->GetClientDimensions().x );
	viewport.Height = static_cast<float>( g_engine->m_window->GetClientDimensions().y );
	viewport.MinDepth = 0.f;
	viewport.MaxDepth = 1.f;

	m_deviceContext->RSSetViewports( 1, &viewport );	

	// Create Camera Constants
	CameraConstants constantCamera;
	/*constantCamera.OrthoMinX = camera.GetOrthoBottomLeft().x;
	constantCamera.OrthoMinY = camera.GetOrthoBottomLeft().y;
	constantCamera.OrthoMinZ = 0.f;
	constantCamera.OrthoMaxX = camera.GetOrthoTopRight().x;
	constantCamera.OrthoMaxY = camera.GetOrthoTopRight().y;
	constantCamera.OrthoMaxZ = 1.f;*/
	constantCamera.c_worldToCameraTransform = camera.GetWorldToCameraTransform();
	constantCamera.c_cameraToRenderTransform = camera.GetCameraToRenderTransform();
	constantCamera.c_renderToClipTransform = camera.GetRenderToClipTransform();
	CopyCPUToGPU( &constantCamera, sizeof( CameraConstants ), m_cameraCBO );
	BindConstantBuffer( k_cameraConstantSlot, m_cameraCBO );
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginCamera( Camera const& camera, Vec2 topLeft, float width, float height )
{
	// Set viewport
	D3D11_VIEWPORT viewport = { };
	viewport.TopLeftX = topLeft.x;
	viewport.TopLeftY = topLeft.y;
	viewport.Width = width;
	viewport.Height = height;
	viewport.MinDepth = 0.f;
	viewport.MaxDepth = 1.f;

	m_deviceContext->RSSetViewports( 1, &viewport );

	// Create Camera Constants
	CameraConstants constantCamera;
	constantCamera.c_worldToCameraTransform = camera.GetWorldToCameraTransform();
	constantCamera.c_cameraToRenderTransform = camera.GetCameraToRenderTransform();
	constantCamera.c_renderToClipTransform = camera.GetRenderToClipTransform();
	CopyCPUToGPU( &constantCamera, sizeof( CameraConstants ), m_cameraCBO );
	BindConstantBuffer( k_cameraConstantSlot, m_cameraCBO );
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndCamera( [[maybe_unused]] Camera const& camera )
{

}

//-----------------------------------------------------------------------------------------------
void Renderer::RenderSetup( Texture* texture /*= nullptr*/, BlendMode blendMode /*= BlendMode::OPAQUE*/, Mat44 const& modelToWorld /*= Mat44()*/, Rgba8 const& color /*= Rgba8::WHITE */ )
{
 	SetModelConstants( modelToWorld, color );
	SetBlendMode( blendMode );
	SetBlendStateIfChanged();
	BindTexture( texture );
}

//-----------------------------------------------------------------------------------------------
void Renderer::RenderSetup( Texture* diffuseTexture, Texture* normalTexture, BlendMode blendMode /*= BlendMode::OPAQUE*/, Mat44 const& modelToWorld /*= Mat44()*/, Rgba8 const& color /*= Rgba8::WHITE*/ )
{
	SetModelConstants( modelToWorld, color );
	SetBlendMode( blendMode );
	SetBlendStateIfChanged();
	BindTexture( diffuseTexture, 0 );
	BindTexture( normalTexture, 1 );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray( int numVertexes, Vertex const* vertexes )
{
	//glBegin(GL_TRIANGLES);
	//for (int i = 0; i < numVertexes; ++i)
	//{
	//	Vertex const& vert = vertexes[i];
	//	glColor4ub(vert.m_color.r, vert.m_color.g, vert.m_color.b, vert.m_color.a);
	//	glTexCoord2f(vert.m_uvTexCoords.x, vert.m_uvTexCoords.y);
	//	glVertex2f(vert.m_pos.x, vert.m_pos.y);
	//}
	//glEnd(); // GL_TRIANGLES

	CopyCPUToGPU( vertexes, numVertexes * sizeof( Vertex ), m_immediateVBO );
	DrawVertexBuffer( m_immediateVBO, numVertexes );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray( std::vector<Vertex> const& verts )
{
	DrawVertexArray( static_cast<int>( verts.size() ), verts.data() );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray( int numVertexes, int numIndexes, Vertex const* vertexes, unsigned int const* indexes )
{
	CopyCPUToGPU( vertexes, numVertexes * sizeof( Vertex ), m_immediateVBO );
	CopyCPUToGPU( indexes, numIndexes * sizeof( unsigned int ), m_immediateIBO );
	DrawIndexedVertexBuffer( m_immediateVBO, m_immediateIBO, numIndexes );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray( std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes )
{
	DrawVertexArray( static_cast<int>( verts.size() ), static_cast<int>( indexes.size() ), verts.data(), indexes.data() );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray( int numVertexes, int numIndexes, Vertex const* vertexes, unsigned int const* indexes, VertexBuffer* vbo, IndexBuffer* ibo )
{
	CopyCPUToGPU( vertexes, numVertexes * sizeof( Vertex ), vbo );
	CopyCPUToGPU( indexes, numIndexes * sizeof( unsigned int ), ibo );
	DrawIndexedVertexBuffer( vbo, ibo, numIndexes );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray( int numVertexes, int numIndexes, SkinnedVertex const* vertexes, unsigned int const* indexes, VertexBuffer* vbo, IndexBuffer* ibo )
{
	CopyCPUToGPU( vertexes, numVertexes * sizeof( SkinnedVertex ), vbo );
	CopyCPUToGPU( indexes, numIndexes * sizeof( unsigned int ), ibo );
	DrawIndexedVertexBuffer( vbo, ibo, numIndexes );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray( std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes, VertexBuffer* vbo, IndexBuffer* ibo )
{
	DrawVertexArray( static_cast<int>( verts.size() ), static_cast<int>( indexes.size() ), verts.data(), indexes.data(), vbo, ibo );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray( std::vector<SkinnedVertex> const& verts, std::vector<unsigned int> const& indexes, VertexBuffer* vbo, IndexBuffer* ibo )
{
	DrawVertexArray( static_cast<int>( verts.size() ), static_cast<int>( indexes.size() ), verts.data(), indexes.data(), vbo, ibo );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArrayNoCopy( unsigned int numIndices, VertexBuffer* vbo, IndexBuffer* ibo )
{
	DrawIndexedVertexBuffer( vbo, ibo, numIndices );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArrayTopology( std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes, VertexBuffer* vbo, IndexBuffer* ibo, TopologyMode topology )
{
	DrawVertexArrayTopology( static_cast<int>( verts.size() ), static_cast<int>( indexes.size() ), verts.data(), indexes.data(), vbo, ibo, topology );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArrayTopology( int numVertexes, int numIndexes, Vertex const* vertexes, unsigned int const* indexes, VertexBuffer* vbo, IndexBuffer* ibo, TopologyMode topology )
{
	CopyCPUToGPU( vertexes, numVertexes * sizeof( Vertex ), vbo );
	CopyCPUToGPU( indexes, numIndexes * sizeof( unsigned int ), ibo );
	DrawIndexedVertexBuffer( vbo, ibo, numIndexes, topology );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArrayTopology( std::vector<SkinnedVertex> const& verts, std::vector<unsigned int> const& indexes, VertexBuffer* vbo, IndexBuffer* ibo, TopologyMode topology )
{
	DrawVertexArrayTopology( static_cast<int>( verts.size() ), static_cast<int>( indexes.size() ), verts.data(), indexes.data(), vbo, ibo, topology );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArrayTopology( int numVertexes, int numIndexes, SkinnedVertex const* vertexes, unsigned int const* indexes, VertexBuffer* vbo, IndexBuffer* ibo, TopologyMode topology )
{
	CopyCPUToGPU( vertexes, numVertexes * sizeof( SkinnedVertex ), vbo );
	CopyCPUToGPU( indexes, numIndexes * sizeof( unsigned int ), ibo );
	DrawIndexedVertexBuffer( vbo, ibo, numIndexes, topology );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexBuffer( VertexBuffer* vbo, unsigned int vertexCount, TopologyMode topology /*= TopologyMode::TRIANGLE_LIST*/ )
{
	// Draw
	BindVertexBuffer( vbo, topology );
	m_deviceContext->Draw( vertexCount, 0 );
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawIndexedVertexBuffer( VertexBuffer* vbo, IndexBuffer* ibo, unsigned int indexCount, TopologyMode topology /*= TopologyMode::TRIANGLE_LIST*/ )
{
	// Draw
	BindVertexBuffer( vbo, topology );
	BindIndexBuffer( ibo );
	m_deviceContext->DrawIndexed( indexCount, 0, 0 );
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::GetTextureFromFileName( char const* imageFilePath )
{
	for( unsigned int textureIndex = 0; textureIndex < m_loadedTextures.size(); textureIndex++ )
	{
		if( m_loadedTextures[ textureIndex ]->m_name == imageFilePath )
		{
			return m_loadedTextures[ textureIndex ];
		}
	}

	return nullptr;
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::CreateOrGetTextureFromFile( char const* imageFilePath )
{
	// See if we already have this texture previously loaded
	Texture* existingTexture = GetTextureFromFileName( imageFilePath ); // You need to write this
	if( existingTexture )
	{
		return existingTexture;
	}

	// Never seen this texture before!  Let's load it.
	Texture* newTexture = CreateTextureFromFile( imageFilePath );
	return newTexture;
}

//-----------------------------------------------------------------------------------------------
BitmapFont* Renderer::CreateOrGetBitmapFont( char const* bitmapFontFilePathWithNoExtension )
{
	BitmapFont* existingFont = GetBitmapFontFromFileName( bitmapFontFilePathWithNoExtension );
	if( existingFont )
	{
		return existingFont;
	}

	BitmapFont* newFont = CreateBitmapFontFromFile( bitmapFontFilePathWithNoExtension );
	return newFont;
}

//------------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromFile( char const* imageFilePath )
{
	IntVec2 dimensions = IntVec2( 0, 0 );		// This will be filled in for us to indicate image width & height
	//int bytesPerTexel = 0;					// ...and how many color components the image had (e.g. 3=RGB=24bit, 4=RGBA=32bit)

	// Load (and decompress) the image RGB(A) bytes from a file on disk into a memory buffer (array of bytes)
	//stbi_set_flip_vertically_on_load( 1 ); // We prefer uvTexCoords has origin (0,0) at BOTTOM LEFT
	//unsigned char* texelData = stbi_load( imageFilePath, &dimensions.x, &dimensions.y, &bytesPerTexel, 0 );

	//// Check if the load was successful
	//GUARANTEE_OR_DIE( texelData, Stringf( "Failed to load image \"%s\"", imageFilePath ) );

	Texture* newTexture = CreateTextureFromData( imageFilePath, dimensions );

	// Free the raw image texel data now that we've sent a copy of it down to the GPU to be stored in video memory
	//stbi_image_free( texelData );

	return newTexture;
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromData( char const* name, [[maybe_unused]] IntVec2 dimensions, [[maybe_unused]] int bytesPerTexel, [[maybe_unused]] uint8_t* texelData )
{
	// Check if the load was successful
	//GUARANTEE_OR_DIE( texelData, Stringf( "CreateTextureFromData failed for \"%s\" - texelData was null!", name ) );
	//GUARANTEE_OR_DIE( bytesPerTexel >= 3 && bytesPerTexel <= 4, Stringf( "CreateTextureFromData failed for \"%s\" - unsupported BPP=%i (must be 3 or 4)", name, bytesPerTexel ) );
	//GUARANTEE_OR_DIE( dimensions.x > 0 && dimensions.y > 0, Stringf( "CreateTextureFromData failed for \"%s\" - illegal texture dimensions (%i x %i)", name, dimensions.x, dimensions.y ) );

	Image newImage = CreateImageFromFile( name );
	IntVec2 imageDimension = newImage.GetDimensions();
	int mipLevels = 1;
	
	if( imageDimension.x <= imageDimension.y )
	{
		if( imageDimension.x == 32 )
		{
			mipLevels = 5;
		}
		else if( imageDimension.x > 32 )
		{
			mipLevels = 6;
		}
	}
	else
	{
		if( imageDimension.y == 32 )
		{
			mipLevels = 5;
		}
		else if( imageDimension.y > 32 )
		{
			mipLevels = 6;
		}
	}

	Texture* newTexture = CreateTextureFromImage( newImage, name, mipLevels );

	//// Enable OpenGL texturing
	//glEnable( GL_TEXTURE_2D );

	//// Tell OpenGL that our pixel data is single-byte aligned
	//glPixelStorei( GL_UNPACK_ALIGNMENT, 1 );

	//// Ask OpenGL for an unused texName (ID number) to use for this texture
	//glGenTextures( 1, (GLuint*)&newTexture->m_textureID );

	//// Tell OpenGL to bind (set) this as the currently active texture
	//glBindTexture( GL_TEXTURE_2D, newTexture->m_textureID );

	//// Set texture clamp vs. wrap (repeat) default settings
	//glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT ); // GL_CLAMP or GL_REPEAT
	//glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT ); // GL_CLAMP or GL_REPEAT

	//// Set magnification (texel > pixel) and minification (texel < pixel) filters
	//glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST ); // one of: GL_NEAREST, GL_LINEAR
	//glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST ); // one of: GL_NEAREST, GL_LINEAR, GL_NEAREST_MIPMAP_NEAREST, GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_LINEAR

	//// Pick the appropriate OpenGL format (RGB or RGBA) for this texel data
	//GLenum bufferFormat = GL_RGBA; // the format our source pixel data is in; any of: GL_RGB, GL_RGBA, GL_LUMINANCE, GL_LUMINANCE_ALPHA, ...
	//if( bytesPerTexel == 3 )
	//{
	//	bufferFormat = GL_RGB;
	//}
	//GLenum internalFormat = bufferFormat; // the format we want the texture to be on the card; technically allows us to translate into a different texture format as we upload to OpenGL

	//// Upload the image texel data (raw pixels bytes) to OpenGL under the currently-bound OpenGL texture ID
	//glTexImage2D(			// Upload this pixel data to our new OpenGL texture
	//	GL_TEXTURE_2D,		// Creating this as a 2d texture
	//	0,					// Which mipmap level to use as the "root" (0 = the highest-quality, full-res image), if mipmaps are enabled
	//	internalFormat,		// Type of texel format we want OpenGL to use for this texture internally on the video card
	//	dimensions.x,		// Texel-width of image; for maximum compatibility, use 2^N + 2^B, where N is some integer in the range [3,11], and B is the border thickness [0,1]
	//	dimensions.y,		// Texel-height of image; for maximum compatibility, use 2^M + 2^B, where M is some integer in the range [3,11], and B is the border thickness [0,1]
	//	0,					// Border size, in texels (must be 0 or 1, recommend 0)
	//	bufferFormat,		// Pixel format describing the composition of the pixel data in buffer
	//	GL_UNSIGNED_BYTE,	// Pixel color components are unsigned bytes (one byte per color channel/component)
	//	texelData );		// Address of the actual pixel data bytes/buffer in system memory

	m_loadedTextures.push_back( newTexture );
	return newTexture;
}

//-----------------------------------------------------------------------------------------------
Image Renderer::CreateImageFromFile( char const* imageFilePath )
{
	Image newImage = Image( imageFilePath );

	return newImage;
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromImage( const Image& image, const char* name, unsigned int mipLevels /*= 1*/ )
{
	Texture* newTexture = new Texture();
	newTexture->m_name = name;
	newTexture->m_dimensions = image.GetDimensions();

	int width = image.GetDimensions().x;
	int height = image.GetDimensions().y;

	// Mip mapping
	unsigned int maxMipLevel = 1;
	for( int w = width, h = height; w > 1 || h > 1; )
	{
		w = ( w > 1 ) ? w / 2 : 1;
		h = ( h > 1 ) ? h / 2 : 1;
		maxMipLevel++;
	}
	// Clamp the requested count to the maximum supported count.
	if( mipLevels > maxMipLevel ) {	mipLevels = maxMipLevel; }

	std::vector<std::vector<uint8_t>> mipData( mipLevels );
	std::vector<D3D11_SUBRESOURCE_DATA> textureData( mipLevels );

	size_t pixelCount = static_cast<size_t>( width ) * height * 4;
	mipData[ 0 ].resize( pixelCount );
	memcpy(	mipData[ 0 ].data(), image.GetRawData(), pixelCount	);

	int srcWidth = width;
	int srcHeight = height;

	// Generate each smaller mip level by averaging its source pixels.
	for( unsigned int mip = 1; mip < mipLevels; ++mip )
	{
		int dstWidth = ( srcWidth > 1 ) ? srcWidth / 2 : 1;
		int dstHeight = ( srcHeight > 1 ) ? srcHeight / 2 : 1;

		mipData[ mip ].resize(
			static_cast<size_t>( dstWidth ) * dstHeight * 4
		);

		for( int y = 0; y < dstHeight; ++y )
		{
			for( int x = 0; x < dstWidth; ++x )
			{
				int x0 = x * srcWidth / dstWidth;
				int x1 = ( x + 1 ) * srcWidth / dstWidth;
				int y0 = y * srcHeight / dstHeight;
				int y1 = ( y + 1 ) * srcHeight / dstHeight;

				unsigned int sums[ 4 ] = {};
				unsigned int samples = 0;

				for( int sy = y0; sy < y1; ++sy )
				{
					for( int sx = x0; sx < x1; ++sx )
					{
						size_t srcIndex =
							( static_cast<size_t>( sy ) * srcWidth + sx ) * 4;

						for( int c = 0; c < 4; ++c )
						{
							sums[ c ] += mipData[ mip - 1 ][ srcIndex + c ];
						}

						++samples;
					}
				}

				size_t dstIndex =
					( static_cast<size_t>( y ) * dstWidth + x ) * 4;

				for( int c = 0; c < 4; ++c )
				{
					mipData[ mip ][ dstIndex + c ] =
						static_cast<uint8_t>( sums[ c ] / samples );
				}
			}
		}

		srcWidth = dstWidth;
		srcHeight = dstHeight;
	}

	// Create Texture
	D3D11_TEXTURE2D_DESC textureDesc = { };
	textureDesc.Width = width;
	textureDesc.Height = height;
	textureDesc.MipLevels = mipLevels;
	textureDesc.ArraySize = 1;
	textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.Usage = D3D11_USAGE_IMMUTABLE;
	textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

	//D3D11_SUBRESOURCE_DATA textureData;
	//textureData.pSysMem = image.GetRawData();
	//textureData.SysMemPitch = 4 * image.GetDimensions().x;

	// Supply the pixel data for each mip level.
	int mipWidth = width;
	int mipHeight = height;

	for( unsigned int mip = 0; mip < mipLevels; ++mip )
	{
		textureData[ mip ].pSysMem = mipData[ mip ].data();
		textureData[ mip ].SysMemPitch = mipWidth * 4;
		textureData[ mip ].SysMemSlicePitch =
			static_cast<UINT>( mipData[ mip ].size() );

		mipWidth = ( mipWidth > 1 ) ? mipWidth / 2 : 1;
		mipHeight = ( mipHeight > 1 ) ? mipHeight / 2 : 1;
	}

	HRESULT hr;
	hr = m_device->CreateTexture2D( &textureDesc, textureData.data(), &newTexture->m_texture );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( Stringf( "CreateTextureFromImage failed for image file \"%s\".",
			image.GetImageFilePath().c_str() ) );
	}

	hr = m_device->CreateShaderResourceView( newTexture->m_texture, NULL, &newTexture->m_shaderResourceView );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( Stringf( "CreateTextureFromImage failed for image file \"%s\".",
			image.GetImageFilePath().c_str() ) );
	}

	//unsigned char* texelData = stbi_load( imageFilePath, &dimensions.x, &dimensions.y, &bytesPerTexel, 0 );

	// Check if the load was successful
	//GUARANTEE_OR_DIE( texelData, Stringf( "Failed to load image \"%s\"", imageFilePath ) );

	//Texture* newTexture = CreateTextureFromData( imageFilePath, dimensions, bytesPerTexel, imageDataBytes );

	// Free the raw image texel data now that we've sent a copy of it down to the GPU to be stored in video memory
	//stbi_image_free( texelData );

	return newTexture;
}

//-----------------------------------------------------------------------------------------------
BitmapFont* Renderer::GetBitmapFontFromFileName( char const* bitmapFontFilePathWithNoExtension )
{
	for( unsigned int fontIndex = 0; fontIndex < m_loadedFonts.size(); fontIndex++ )
	{
		if( m_loadedFonts[ fontIndex ]->m_fontFilePathNameWithNoExtension == bitmapFontFilePathWithNoExtension )
		{
			return m_loadedFonts[ fontIndex ];
		}
	}

	return nullptr;
}

//-----------------------------------------------------------------------------------------------
BitmapFont* Renderer::CreateBitmapFontFromFile( char const* bitmapFontFilePathWithNoExtension )
{
	std::string bitmapFontFileName = bitmapFontFilePathWithNoExtension;
	std::string fileExtension = ".png";
	std::string bitmapFontFilePath = bitmapFontFileName + fileExtension;

	Texture* newTexture = CreateOrGetTextureFromFile( bitmapFontFilePath.c_str() );
	BitmapFont* newFont = new BitmapFont( bitmapFontFilePathWithNoExtension, *newTexture );
	m_loadedFonts.push_back( newFont );

	return newFont;
}

//-----------------------------------------------------------------------------------------------
Shader* Renderer::GetShaderFromFileName( char const* imageFilePath )
{
	for( unsigned int shaderIndex = 0; shaderIndex < m_loadedShaders.size(); shaderIndex++ )
	{
		if( m_loadedShaders[ shaderIndex ]->GetName() == imageFilePath )
		{
			return m_loadedShaders[ shaderIndex ];
		}
	}

	return nullptr;
}

#if defined( ENGINE_FBX_ENABLED )
//-----------------------------------------------------------------------------------------------
FbxScene* Renderer::CreateOrGetFbxScene( const char* fbxSceneFilePath )
{
	FbxScene* existingScene = GetFbxSceneFromFile( fbxSceneFilePath );
	if( existingScene )
	{
		return existingScene;
	}

	FbxScene* newScene = CreateFbxSceneFromFile( fbxSceneFilePath );
	m_loadedFbxScenes.push_back( newScene );
	return newScene;
}

//-----------------------------------------------------------------------------------------------
Mesh* Renderer::CreateOrGetMesh( const char* fbxMeshFilePath, Skeleton* skeleton )
{
	Mesh* existingModel = GetMeshFromFile( fbxMeshFilePath );
	if( existingModel )
	{
		return existingModel;
	}

	Mesh* newModel = CreateMeshFromFile( fbxMeshFilePath, skeleton );
	return newModel;
}

//-----------------------------------------------------------------------------------------------
Skeleton* Renderer::CreateOrGetSkeleton( const char* fbxSkelFilePath )
{
	Skeleton* existingSkel = GetSkeletonFromFile( fbxSkelFilePath );
	if( existingSkel )
	{
		return existingSkel;
	}

	Skeleton* newSkel = CreateSkeletonFromFile( fbxSkelFilePath );
	return newSkel;
}

//-----------------------------------------------------------------------------------------------
Model* Renderer::CreateOrGetModel( const char* fbxModelFilePath )
{
	// Get
	//std::string fbxModelString = fbxModelFilePath;
	//std::string replacedString = "Models";
	//std::string replacingString = "TextFiles";
	//
	//size_t wordPosition = fbxModelString.find( replacedString );
	//fbxModelString.replace( wordPosition, replacedString.size(), replacingString );
	//
	//replacedString = ".fbx";
	//replacingString = ".model";
	//
	//wordPosition = fbxModelString.find( replacedString );
	//fbxModelString.replace( wordPosition, replacedString.size(), replacingString );
	//
	//Model* model = ImportModelDataFromFile( fbxModelString );
	//
	//if( model )
	//{
	//	return model;
	//}

	// Create
	FbxScene* scene = CreateOrGetFbxScene( fbxModelFilePath );
	Skeleton* skeleton = CreateOrGetSkeleton( fbxModelFilePath );
	Mesh* mesh = CreateOrGetMesh( fbxModelFilePath, skeleton );
	Animations animations = GetAnimations( scene, skeleton );

	Model* model = new Model( mesh, skeleton, animations );

	MeshList meshes = GetMeshesFromAScene( scene );
	CalculateBindPosesAndInverse( model, meshes[ 0 ] );

	return model;
}

//-----------------------------------------------------------------------------------------------
fbxsdk::FbxManager* Renderer::GetFbxManager()
{
	return m_fbxManager;
}

//-----------------------------------------------------------------------------------------------
FbxScene* Renderer::CreateFbxSceneFromFile( char const* fbxSceneFilePath )
{
	// Create Importer
	FbxImporter* fbxImporter = FbxImporter::Create( m_fbxManager, "" );
	// Read in file
	if( !( fbxImporter->Initialize( fbxSceneFilePath, -1, m_fbxManager->GetIOSettings() ) ) )
	{
		ERROR_AND_DIE( Stringf( "Error reading fbx file: %s", fbxImporter->GetStatus().GetErrorString() ) );
	}
	//// Detect file type
	//int fileFormat;
	//if( !( m_fbxManager->GetIOPluginRegistry()->DetectReaderFileFormat( fbxSceneFilePath, fileFormat ) ) )
	//{
	//	ERROR_AND_DIE( Stringf( "Error detecting fbx file type: %s", fbxImporter->GetStatus().GetErrorString() ) );
	//}

	FbxScene* scene = FbxScene::Create( m_fbxManager, fbxSceneFilePath );
	fbxImporter->Import( scene );
	fbxImporter->Destroy();

	return scene;
}

//-----------------------------------------------------------------------------------------------
FbxScene* Renderer::GetFbxSceneFromFile( char const* fbxSceneFilePath )
{
	for( unsigned int sceneIndex = 0; sceneIndex < m_loadedFbxScenes.size(); sceneIndex++ )
	{
		FbxString fbxStringFilePath = m_loadedFbxScenes[ sceneIndex ]->GetDocumentInfo()->Url.Get();
		std::string filePath = ConvertFbxStringToStdString( fbxStringFilePath );
		if( filePath == fbxSceneFilePath )
		{
			return m_loadedFbxScenes[ sceneIndex ];
		}
	}

	return nullptr;
}

//-----------------------------------------------------------------------------------------------
Mesh* Renderer::CreateMeshFromFile( std::string const& fbxModelFilePath, Skeleton* skeleton )
{
	FbxScene* scene = g_engine->m_render->CreateOrGetFbxScene( fbxModelFilePath.c_str() );
	MeshList meshes = GetMeshesFromAScene( scene );
	Mesh* newModel;
	if( meshes[ 0 ] )
	{
		newModel = new Mesh( meshes[ 0 ], fbxModelFilePath, skeleton );
	}
	else
	{
		return nullptr;
	}

	return newModel;
}

//-----------------------------------------------------------------------------------------------
Mesh* Renderer::GetMeshFromFile( std::string const& fbxModelFilePath )
{
	std::string fbxModelString = fbxModelFilePath;
	std::string replacedString = "Models";
	std::string replacingString = "TextFiles";

	size_t wordPosition = fbxModelString.find( replacedString );
	fbxModelString.replace( wordPosition, replacedString.size(), replacingString );

	replacedString = ".fbx";
	replacingString = ".model";

	wordPosition = fbxModelString.find( replacedString );
	fbxModelString.replace( wordPosition, replacedString.size(), replacingString );

	//return ImportModelDataFromFile( fbxModelString );
	return nullptr;
}

//-----------------------------------------------------------------------------------------------
Skeleton* Renderer::CreateSkeletonFromFile( std::string const& fbxSkelFilePath )
{
	FbxScene* scene = g_engine->m_render->CreateOrGetFbxScene( fbxSkelFilePath.c_str() );
	SkelList skeletons = GetSkeletonsFromAScene( scene );
	if( skeletons.empty() )
	{
		return nullptr;
	}

	Skeleton* skel;
	if( skeletons[ 0 ] )
	{
		skel = new Skeleton( skeletons, fbxSkelFilePath, scene );
	}
	else
	{
		return nullptr;
	}

	// TO-DO: Add skeleton export function
	return skel;
}

//-----------------------------------------------------------------------------------------------
Skeleton* Renderer::GetSkeletonFromFile( [[maybe_unused]] std::string const& fbxSkelFilePath )
{
	// TO-DO: Add skeleton import function
	return nullptr;
}

#endif

//-----------------------------------------------------------------------------------------------
void Renderer::BindTexture( Texture* texture, int slot /*= 0*/ )
{
	if( texture )
	{
		/*glEnable( GL_TEXTURE_2D );
		glBindTexture( GL_TEXTURE_2D, texture->m_textureID );*/

		m_deviceContext->PSSetShaderResources( slot, 1, &texture->m_shaderResourceView );
	}
	else
	{
		//glDisable( GL_TEXTURE_2D );

		if( slot == 0 )
		{
			m_deviceContext->PSSetShaderResources( 0, 1, &m_defaultDiffuseTexture->m_shaderResourceView );
		}
		else if( slot == 1 )
		{
			m_deviceContext->PSSetShaderResources( 1, 1, &m_defaultNormalTexture->m_shaderResourceView );
		}
		else if( slot == 2 )
		{
			m_deviceContext->PSSetShaderResources( 2, 1, &m_defaultSpecGlossEmitTexture->m_shaderResourceView );
		}
		else if( slot == 3 )
		{
			m_deviceContext->PSSetShaderResources( 3, 1, &m_defaultMetallicTexture->m_shaderResourceView );
		}
		else if( slot == 4 )
		{
			m_deviceContext->PSSetShaderResources( 4, 1, &m_defaultRoughnessTexture->m_shaderResourceView );
		}
		else if( slot == 5 )
		{
			m_deviceContext->PSSetShaderResources( 5, 1, &m_defaultDiffuseTexture->m_shaderResourceView );
		}
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindDefaultTextureToAll()
{
	m_deviceContext->PSSetShaderResources( 0, 1, &m_defaultDiffuseTexture->m_shaderResourceView );
	m_deviceContext->PSSetShaderResources( 1, 1, &m_defaultNormalTexture->m_shaderResourceView );
	m_deviceContext->PSSetShaderResources( 2, 1, &m_defaultSpecGlossEmitTexture->m_shaderResourceView );
	m_deviceContext->PSSetShaderResources( 3, 1, &m_defaultMetallicTexture->m_shaderResourceView );
	m_deviceContext->PSSetShaderResources( 5, 1, &m_defaultDiffuseTexture->m_shaderResourceView ); // default ambient occlusion == white, just like diffuse
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetBlendMode( BlendMode blendMode )
{
	//if( blendMode == BlendMode::ALPHA ) // enum class BlendMode, defined near top of Renderer.hpp
	//{
	//	//glBlendFunc( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA );
	//}
	//else if( blendMode == BlendMode::ADDITIVE )
	//{
	//	//glBlendFunc( GL_SRC_ALPHA, GL_ONE );
	//}
	//else
	//{
	//	ERROR_AND_DIE( Stringf( "Unknown / unsupported blend mode #%i", blendMode ) );
	//}

	m_desiredBlendMode = blendMode;
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetBlendStateIfChanged()
{
	if( m_blendState != m_blendStates[ (int) m_desiredBlendMode ] )
	{
		m_blendState = m_blendStates[ (int) m_desiredBlendMode ];
		float blendFactor[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
		UINT sampleMask = 0xffffffff;
		m_deviceContext->OMSetBlendState( m_blendState, blendFactor, sampleMask );
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetSamplerMode( SamplerMode samplerMode )
{
	m_desiredSamplerMode = samplerMode;
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetSamplerStateIfChanged()
{
	if( m_samplerState != m_samplerStates[ (int) m_desiredSamplerMode ] )
	{
		m_samplerState = m_samplerStates[ (int) m_desiredSamplerMode ];
		m_deviceContext->PSSetSamplers( 0, 1, &m_samplerState );
		m_deviceContext->PSSetSamplers( 1, 1, &m_samplerState );
		m_deviceContext->PSSetSamplers( 2, 1, &m_samplerState );
		m_deviceContext->PSSetSamplers( 3, 1, &m_samplerState );
		m_deviceContext->PSSetSamplers( 4, 1, &m_samplerState );
		m_deviceContext->PSSetSamplers( 5, 1, &m_samplerState );
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetPerFrameConstants( int debugID, Vec3 const& cameraPosition )
{
	PerFrameConstants perFrameConstants;
	perFrameConstants.c_time = static_cast<float>( GetCurrentTimeSeconds() );
	perFrameConstants.c_debugID = debugID;
	perFrameConstants.c_cameraPosition = cameraPosition;
	CopyCPUToGPU( &perFrameConstants, sizeof( PerFrameConstants ), m_perFrameCBO );
	BindConstantBuffer( k_perFrameConstantSlot, m_perFrameCBO );
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetModelConstants( const Mat44& modelToWorldTransform /*= Mat44()*/, const Rgba8& modelColor /*= Rgba8::WHITE */ )
{
	ModelConstants modelConstants;
	modelConstants.c_modelToWorldTransform = modelToWorldTransform;
	modelColor.GetAsFloats( modelConstants.c_modelColor );
	CopyCPUToGPU( &modelConstants, sizeof( ModelConstants ), m_modelCBO );
	BindConstantBuffer( k_modelConstantsSlot, m_modelCBO );
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetBlurConstants( Vec2 texelSize, float t, unsigned int sampleCount, Vec2 smallerTexelSize /*= Vec2()*/ )
{
	BlurConstants blurConstants;
	blurConstants.c_texelSize = texelSize;
	blurConstants.c_smallerTexelSize = ( smallerTexelSize == Vec2() ) ? texelSize : smallerTexelSize;
	blurConstants.c_lerpT = t;
	blurConstants.c_sampleCount = sampleCount;
	CopyCPUToGPU( &blurConstants, sizeof( BlurConstants ), m_blurCBO );
	BindConstantBuffer( k_blurConstantsSlot, m_blurCBO );
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetRasterizerState( RasterizerMode rasterizerMode )
{
	m_desiredRasterizerMode = rasterizerMode; 
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetRasterizerStateIfChanged()
{
	if( m_rasterizerState != m_rasterizerStates[ (int)m_desiredRasterizerMode ] )
	{
		m_rasterizerState = m_rasterizerStates[ (int)m_desiredRasterizerMode ];
		m_deviceContext->RSSetState( m_rasterizerStates[ (int) m_desiredRasterizerMode ] );
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetDepthMode( DepthMode depthMode )
{
	m_desiredDepthMode = depthMode;
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetDepthStateIfChanged()
{
	if( m_depthStencilState != m_depthStencilStates[ (int)m_desiredDepthMode ] )
	{
		m_depthStencilState = m_depthStencilStates[ (int)m_desiredDepthMode ];
		m_deviceContext->OMSetDepthStencilState( m_depthStencilState, 1 );
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::ChangeBlendMode( BlendMode blendMode )
{
	SetBlendMode( blendMode );
	SetBlendStateIfChanged();
}

//-----------------------------------------------------------------------------------------------
void Renderer::ChangeSamplerMode( SamplerMode samplerMode )
{
	SetSamplerMode( samplerMode );
	SetSamplerStateIfChanged();
}

//-----------------------------------------------------------------------------------------------
void Renderer::ChangeRasterizerState( RasterizerMode rasterizerMode )
{
	SetRasterizerState( rasterizerMode );
	SetRasterizerStateIfChanged();
}

//-----------------------------------------------------------------------------------------------
void Renderer::ChangeDepthMode( DepthMode depthMode )
{
	SetDepthMode( depthMode );
	SetDepthStateIfChanged();
}

//-----------------------------------------------------------------------------------------------
Shader* Renderer::GetDefaultShader()
{
	return m_defaultShader;
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindDefaultShader()
{
	BindShader( m_defaultShader );
}

//-----------------------------------------------------------------------------------------------
Shader* Renderer::CreateOrGetShader( const char* shaderName, VertexType vertexType /*= VertexType::VERTEX_PCU */, bool makeGeoShader /*= false*/ )
{
	Shader* existingShader = GetShaderFromFileName( shaderName );
	if( existingShader )
	{
		return existingShader;
	}
	
	Shader* newShader = CreateShader( shaderName, vertexType, makeGeoShader );
	m_loadedShaders.push_back( newShader );
	return newShader;
}

//-----------------------------------------------------------------------------------------------
Shader* Renderer::CreateShader( char const* shaderName, char const* shaderSource, VertexType vertexType /*= VertexType::Vertex_PCU*/, bool makeGeoShader /*= false*/ )
{
	ShaderConfig config;
	config.m_name = shaderName;

	Shader* shader = new Shader( config );
	shader->m_vertexType = vertexType;

	// Compile vertex shader
	std::vector<uint8_t> vertexShaderBytes;
	CompileShaderToByteCode( vertexShaderBytes, config.m_name.c_str(), shaderSource, config.m_vertexEntryPoint.c_str(), "vs_5_0" );
	
	// Create vertex shader
	HRESULT hr = m_device->CreateVertexShader(
		vertexShaderBytes.data(),
		vertexShaderBytes.size(),
		NULL, &shader->m_vertexShader
	);
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Could not create vertex shader." );
	}

	// Make geometry shader ONLY IF we're asked to, otherwise it is nullptr
	if( makeGeoShader )
	{
		// Compile geometry shader
		std::vector<uint8_t> geometryShaderBytes;
		CompileShaderToByteCode( geometryShaderBytes, config.m_name.c_str(), shaderSource, config.m_geometryEntryPoint.c_str(), "gs_5_0" );

		// Create geometry shader
		hr = m_device->CreateGeometryShader(
			geometryShaderBytes.data(),
			geometryShaderBytes.size(),
			NULL, &shader->m_geometryShader
		);
		if( !SUCCEEDED( hr ) )
		{
			ERROR_AND_DIE( "Could not create geometry shader." );
		}
	}

	// Compile pixel shader
	std::vector<uint8_t> pixelShaderBytes;
	CompileShaderToByteCode( pixelShaderBytes, config.m_name.c_str(), shaderSource, config.m_pixelEntryPoint.c_str(), "ps_5_0" );
	
	// Create pixel shader
	hr = m_device->CreatePixelShader(
		pixelShaderBytes.data(),
		pixelShaderBytes.size(),
		NULL, &shader->m_pixelShader
	);
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Could not create pixel shader." );
	}

	// Create Input Layout
	if( vertexType == VertexType::VERTEX_PCU )
	{
		D3D11_INPUT_ELEMENT_DESC inputElementDesc[] = {
			{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
		};

		UINT numElements = ARRAYSIZE( inputElementDesc );
		hr = m_device->CreateInputLayout(
			inputElementDesc, numElements,
			vertexShaderBytes.data(),
			vertexShaderBytes.size(),
			&shader->m_inputLayout
		);
		if( !SUCCEEDED( hr ) )
		{
			ERROR_AND_DIE( "Could not create vertex layout: Vertex_PCU." );
		}
	}
	else if( vertexType == VertexType::VERTEX_PCUTBN )
	{
		D3D11_INPUT_ELEMENT_DESC inputElementDesc[] = {
			{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"BITANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0}
		};

		UINT numElements = ARRAYSIZE( inputElementDesc );
		hr = m_device->CreateInputLayout(
			inputElementDesc, numElements,
			vertexShaderBytes.data(),
			vertexShaderBytes.size(),
			&shader->m_inputLayout
		);
		if( !SUCCEEDED( hr ) )
		{
			ERROR_AND_DIE( "Could not create vertex layout: Vertex_PCUTBN." );
		}
	}
	else if( vertexType == VertexType::VERTEX_SKINNED )
	{
		D3D11_INPUT_ELEMENT_DESC inputElementDesc[] = {
			{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"BITANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"JOINT_INDICES", 0, DXGI_FORMAT_R8G8B8A8_UINT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"JOINT_WEIGHTS", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0}
		};

		UINT numElements = ARRAYSIZE( inputElementDesc );
		hr = m_device->CreateInputLayout(
			inputElementDesc, numElements,
			vertexShaderBytes.data(),
			vertexShaderBytes.size(),
			&shader->m_inputLayout
		);
		if( !SUCCEEDED( hr ) )
		{
			ERROR_AND_DIE( "Could not create vertex layout: Vertex_Skinned." );
		}
	}
	else
	{
		ERROR_AND_DIE( "Create Shader: Invalid Vertex Type." );
	}

	return shader;
}

//-----------------------------------------------------------------------------------------------
Shader* Renderer::CreateShader( char const* shaderName, VertexType vertexType /*= VertexType::Vertex_PCU*/, bool makeGeoShader /*= false*/ )
{
	std::string fileName = shaderName;
	fileName.append( ".hlsl" );

	std::string shaderSource;
	FileReadToString( shaderSource, fileName );

	Shader* shader = CreateShader( shaderName, shaderSource.c_str(), vertexType, makeGeoShader );
	shader->m_vertexType = vertexType;
	return shader;
}

//-----------------------------------------------------------------------------------------------
bool Renderer::CompileShaderToByteCode( std::vector<unsigned char>& outByteCode, char const* name, char const* source, char const* entryPoint, char const* target )
{
	// Compile Shader
	DWORD shaderFlags = D3DCOMPILE_OPTIMIZATION_LEVEL3;
#if defined(ENGINE_DEBUG_RENDER)
	shaderFlags = D3DCOMPILE_DEBUG;
	shaderFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
	shaderFlags |= D3DCOMPILE_WARNINGS_ARE_ERRORS;
#endif
	ID3DBlob* shaderBlob = NULL;
	ID3DBlob* errorBlob = NULL;

	HRESULT hr = D3DCompile(
		source, strlen( source ),
		name, nullptr, nullptr,
		entryPoint, target, shaderFlags,
		0, &shaderBlob, &errorBlob
	);
	if( SUCCEEDED( hr ) )
	{
		outByteCode.resize( shaderBlob->GetBufferSize() );
		memcpy(
			outByteCode.data(),
			shaderBlob->GetBufferPointer(),
			shaderBlob->GetBufferSize() );
	}
	else
	{
		if( errorBlob != NULL )
		{
			DebuggerPrintf( (char*)errorBlob->GetBufferPointer() );
		}
		ERROR_AND_DIE( "Could not compile vertex shader." );
	}

	shaderBlob->Release();
	if( errorBlob != NULL )
	{
		errorBlob->Release();
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindShader( Shader* shader )
{
	if( shader == nullptr )
	{
		shader = m_defaultShader;
		m_currentShader = m_defaultShader;
	}
	
	m_deviceContext->VSSetShader( shader->m_vertexShader, nullptr, 0 );
	m_deviceContext->GSSetShader( shader->m_geometryShader, nullptr, 0 );
	m_deviceContext->PSSetShader( shader->m_pixelShader, nullptr, 0 );
	m_deviceContext->IASetInputLayout( shader->m_inputLayout );
	m_currentShader = shader;
}

//-----------------------------------------------------------------------------------------------
VertexBuffer* Renderer::CreateVertexBuffer( const unsigned int size, unsigned int stride )
{
	VertexBuffer* vertexBuffer = new VertexBuffer( m_device, size, stride );
	vertexBuffer->Create();

	return vertexBuffer;
}

//-----------------------------------------------------------------------------------------------
IndexBuffer* Renderer::CreateIndexBuffer( const unsigned int size )
{
	IndexBuffer* indexBuffer = new IndexBuffer( m_device, size );
	indexBuffer->Create();

	return indexBuffer;
}

//-----------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU( const void* data, unsigned int size, VertexBuffer* vbo )
{
	if( size > vbo->GetSize() )
	{
		vbo->Resize( size );
	}

	// Copy vertices
	D3D11_MAPPED_SUBRESOURCE resource;
	HRESULT hr = m_deviceContext->Map( vbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Failed to map vertex buffer" );
	}

	memcpy( resource.pData, data, size );
	m_deviceContext->Unmap( vbo->m_buffer, 0 );

}

//-----------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU( const void* data, unsigned int size, IndexBuffer* ibo )
{
	if( size > ibo->GetSize() )
	{
		ibo->Resize( size );
	}

	// Copy vertices
	D3D11_MAPPED_SUBRESOURCE resource;
	HRESULT hr = m_deviceContext->Map( ibo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Failed to map vertex buffer" );
	}

	memcpy( resource.pData, data, size );
	m_deviceContext->Unmap( ibo->m_buffer, 0 );
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindVertexBuffer( VertexBuffer* vbo, TopologyMode topology /*= TopologyMode::TRIANGLE_LIST*/ )
{
	UINT startOffset = 0;
	m_deviceContext->IASetVertexBuffers( 0, 1, &vbo->m_buffer, &vbo->m_stride, &startOffset );

	if( topology == TopologyMode::TRIANGLE_LIST )
	{
		m_deviceContext->IASetPrimitiveTopology( D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST );
	}
	else if( topology == TopologyMode::LINE_LIST )
	{
		m_deviceContext->IASetPrimitiveTopology( D3D11_PRIMITIVE_TOPOLOGY_LINELIST );
	}
	else if( topology == TopologyMode::POINT_LIST )
	{
		m_deviceContext->IASetPrimitiveTopology( D3D11_PRIMITIVE_TOPOLOGY_POINTLIST );
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindIndexBuffer( IndexBuffer* ibo )
{
	m_deviceContext->IASetIndexBuffer( ibo->m_buffer, DXGI_FORMAT_R32_UINT, 0 );
}

//-----------------------------------------------------------------------------------------------
ConstantBuffer* Renderer::CreateConstantBuffer( const unsigned int size )
{
	ConstantBuffer* constantBuffer = new ConstantBuffer( m_device, size );
	constantBuffer->Create();

	return constantBuffer;
}

//-----------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU( const void* data, unsigned int size, ConstantBuffer* cbo )
{
	// Copy vertices
	D3D11_MAPPED_SUBRESOURCE resource;
	HRESULT hr = m_deviceContext->Map( cbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Failed to map vertex buffer" );
	}

	memcpy( resource.pData, data, size );
	m_deviceContext->Unmap( cbo->m_buffer, 0 );
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindConstantBuffer( int slot, ConstantBuffer* cbo )
{
	m_deviceContext->VSSetConstantBuffers( slot, 1, &cbo->m_buffer );
	m_deviceContext->GSSetConstantBuffers( slot, 1, &cbo->m_buffer );
	m_deviceContext->PSSetConstantBuffers( slot, 1, &cbo->m_buffer );
}

//-----------------------------------------------------------------------------------------------
void Renderer::RenderEmissive( Camera* screenCamera )
{
	// Unbind Shader Resource and Render Target
	ID3D11ShaderResourceView* nullSRVs[] = { nullptr, nullptr };
	ID3D11RenderTargetView* nullRTVs[] = { nullptr, nullptr };
	m_deviceContext->PSSetShaderResources( 0, 2, nullSRVs );
	m_deviceContext->OMSetRenderTargets( 2, nullRTVs, nullptr );

	DepthMode prevDepthMode = m_desiredDepthMode;
	BlendMode prevBlendMode = m_desiredBlendMode;
	SamplerMode prevSamplerMode = m_desiredSamplerMode;
	RasterizerMode prevRasterizerMode = m_desiredRasterizerMode;

	ChangeDepthMode( DepthMode::DISABLED );
	ChangeBlendMode( BlendMode::OPAQUE );
	ChangeSamplerMode( SamplerMode::POINT_CLAMP );
	ChangeRasterizerState( RasterizerMode::SOLID_CULL_BACK );

	// Blur Down
	float lerpT = 1.f;
	int sampleCount = 13;

	// Largest to Smallest
	for( unsigned int blurDownIndex = 0; blurDownIndex < m_blurDownTextures.size(); blurDownIndex++ )
	{
		RenderTexture*& renderTargetTexture = m_blurDownTextures[ blurDownIndex ];
		RenderTexture*& shaderResourceTexture = ( blurDownIndex == 0 ) ? m_emissiveTexture : m_blurDownTextures[ blurDownIndex - 1 ];

		float texelSizeX = 1.f / shaderResourceTexture->m_width;
		float texelSizeY = 1.f / shaderResourceTexture->m_height;

		SetBlurConstants( Vec2( texelSizeX, texelSizeY ), lerpT, sampleCount );
		Shader* blurShader = CreateOrGetShader( "Data/Shaders/Blur", VertexType::VERTEX_PCU );
		BindShader( blurShader );

		float clearColor[] = { 0.f, 0.f, 0.f, 0.f };
		m_deviceContext->OMSetRenderTargets( 1, &renderTargetTexture->m_renderTargetView, nullptr ); 
		m_deviceContext->PSSetShaderResources( 0, 1, &shaderResourceTexture->m_shaderResourceView );

		D3D11_VIEWPORT viewport = { };
		viewport.TopLeftX = 0.f;
		viewport.TopLeftY = 0.f;
		viewport.Width = static_cast<float>( renderTargetTexture->m_width );
		viewport.Height = static_cast<float>( renderTargetTexture->m_height );
		viewport.MinDepth = 0.f;
		viewport.MaxDepth = 1.f;
		m_deviceContext->RSSetViewports( 1, &viewport );

		int halfWidth = renderTargetTexture->m_width / 2;
		int halfHeight = renderTargetTexture->m_height / 2;
		Vec2 windowCenter = screenCamera->GetCenter();
		AABB2 screenBox = AABB2( windowCenter.x - halfWidth, windowCenter.y - halfHeight, windowCenter.x + halfWidth, windowCenter.y + halfHeight );
		VertexList screenVerts;
		AddVertsForAABB2D( screenVerts, screenBox, Rgba8(), AABB2( 0.f, 1.f, 1.f, 0.f ) );
		SetModelConstants();
		g_engine->m_render->DrawVertexArray( screenVerts );

		m_deviceContext->PSSetShaderResources( 0, 1, nullSRVs );
	}

	// Blur Up
	lerpT = 0.85f;
	sampleCount = 9;

	// Smallest To Largest
	for( int blurUpIndex = (int)m_blurUpTextures.size() - 1; blurUpIndex >= 0; blurUpIndex-- )
	{
		RenderTexture*& renderTargetTexture = m_blurUpTextures[ blurUpIndex ];
		RenderTexture*& blurDownTexture = m_blurDownTextures[ blurUpIndex ]; // Should be the same size as the blur up texture
		RenderTexture*& smallerBlurUpTexture = ( blurUpIndex == (int)m_blurUpTextures.size() - 1 ) 
			? m_blurDownTextures[ blurUpIndex ] : m_blurUpTextures[ blurUpIndex + 1 ];

		float texelSizeX = 1.f / blurDownTexture->m_width;
		float texelSizeY = 1.f / blurDownTexture->m_height;

		float smallerTexelSizeX = 1.f / smallerBlurUpTexture->m_width;
		float smallerTexelSizeY = 1.f / smallerBlurUpTexture->m_height;

		SetBlurConstants( Vec2( texelSizeX, texelSizeY ), lerpT, sampleCount, Vec2( smallerTexelSizeX, smallerTexelSizeY ) );
		Shader* blurShader = CreateOrGetShader( "Data/Shaders/Blur", VertexType::VERTEX_PCU );
		BindShader( blurShader );

		float clearColor[] = { 0.f, 0.f, 0.f, 0.f };
		m_deviceContext->OMSetRenderTargets( 1, &renderTargetTexture->m_renderTargetView, nullptr );
		ID3D11ShaderResourceView* SRVs[] = { blurDownTexture->m_shaderResourceView, smallerBlurUpTexture->m_shaderResourceView };
		m_deviceContext->PSSetShaderResources( 0, 2, SRVs );

		D3D11_VIEWPORT viewport = { };
		viewport.TopLeftX = 0.f;
		viewport.TopLeftY = 0.f;
		viewport.Width = static_cast<float>( renderTargetTexture->m_width );
		viewport.Height = static_cast<float>( renderTargetTexture->m_height );
		viewport.MinDepth = 0.f;
		viewport.MaxDepth = 1.f;
		m_deviceContext->RSSetViewports( 1, &viewport );

		int halfWidth = renderTargetTexture->m_width / 2;
		int halfHeight = renderTargetTexture->m_height / 2;
		Vec2 windowCenter = screenCamera->GetCenter();
		AABB2 screenBox = AABB2( windowCenter.x - halfWidth, windowCenter.y - halfHeight, windowCenter.x + halfWidth, windowCenter.y + halfHeight );
		VertexList screenVerts;
		AddVertsForAABB2D( screenVerts, screenBox, Rgba8(), AABB2( 0.f, 1.f, 1.f, 0.f ) );
		SetModelConstants();
		g_engine->m_render->DrawVertexArray( screenVerts );

		m_deviceContext->PSSetShaderResources( 0, 2, nullSRVs );
	}

	// Final Blur Up
	RenderTexture* renderTargetTexture = m_blurredEmissiveTexture;
	RenderTexture* sameSizeTexture = m_emissiveTexture;
	RenderTexture* smallerBlurUpTexture = m_blurUpTextures.front();

	float texelSizeX = 1.f / sameSizeTexture->m_width;
	float texelSizeY = 1.f / sameSizeTexture->m_height;

	float smallerTexelSizeX = 1.f / smallerBlurUpTexture->m_width;
	float smallerTexelSizeY = 1.f / smallerBlurUpTexture->m_height;

	SetBlurConstants( Vec2( texelSizeX, texelSizeY ), lerpT, sampleCount, Vec2( smallerTexelSizeX, smallerTexelSizeY ) );
	Shader* blurShader = CreateOrGetShader( "Data/Shaders/Blur", VertexType::VERTEX_PCU );
	BindShader( blurShader );

	float clearColor[] = { 0.f, 0.f, 0.f, 0.f };
	m_deviceContext->OMSetRenderTargets( 1, &renderTargetTexture->m_renderTargetView, nullptr );
	ID3D11ShaderResourceView* SRVs[] = { sameSizeTexture->m_shaderResourceView, smallerBlurUpTexture->m_shaderResourceView };
	m_deviceContext->PSSetShaderResources( 0, 2, SRVs );

	D3D11_VIEWPORT viewport = { };
	viewport.TopLeftX = 0.f;
	viewport.TopLeftY = 0.f;
	viewport.Width = static_cast<float>( renderTargetTexture->m_width );
	viewport.Height = static_cast<float>( renderTargetTexture->m_height );
	viewport.MinDepth = 0.f;
	viewport.MaxDepth = 1.f;
	m_deviceContext->RSSetViewports( 1, &viewport );

	AABB2 screenBox = AABB2( 0, 0, renderTargetTexture->m_width, renderTargetTexture->m_height );
	VertexList screenVerts;
	AddVertsForAABB2D( screenVerts, screenBox, Rgba8(), AABB2( 0.f, 1.f, 1.f, 0.f ) );
	SetModelConstants();
	g_engine->m_render->DrawVertexArray( screenVerts );

	m_deviceContext->PSSetShaderResources( 0, 2, nullSRVs );

	// Composite
	m_deviceContext->OMSetRenderTargets( 1, &m_backBufferRTV, nullptr );
	m_deviceContext->PSSetShaderResources( 0, 1, &m_blurredEmissiveTexture->m_shaderResourceView );
	ChangeBlendMode( BlendMode::ADDITIVE );

	Shader* bloomShader = CreateOrGetShader( "Data/Shaders/EmissiveBloom", VertexType::VERTEX_PCU );
	BindShader( bloomShader );

	unsigned int width = renderTargetTexture->m_width;
	unsigned int height = renderTargetTexture->m_height;

	viewport = { };
	viewport.TopLeftX = 0.f;
	viewport.TopLeftY = 0.f;
	viewport.Width = static_cast<float>( width );
	viewport.Height = static_cast<float>( height );
	viewport.MinDepth = 0.f;
	viewport.MaxDepth = 1.f;

	m_deviceContext->RSSetViewports( 1, &viewport );

	screenBox = AABB2( 0.f, 0.f, static_cast<float>( width ), static_cast<float>( height ) );
	screenVerts.clear();
	AddVertsForAABB2D( screenVerts, screenBox, Rgba8(), AABB2( 0.f, 1.f, 1.f, 0.f ) );
	SetModelConstants();
	g_engine->m_render->DrawVertexArray( screenVerts );

	m_deviceContext->PSSetShaderResources( 0, 1, nullSRVs );

	ChangeDepthMode( prevDepthMode );
	ChangeBlendMode( prevBlendMode );
	ChangeSamplerMode( prevSamplerMode );
	ChangeRasterizerState( prevRasterizerMode );

	BeginCamera( *screenCamera );
}

//-----------------------------------------------------------------------------------------------
ID3D11Device* Renderer::GetDevice()
{
	return m_device;
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::GetDefaultDiffuseTexture()
{
	return m_defaultDiffuseTexture;
}

//-----------------------------------------------------------------------------------------------
void Renderer::CreateMissingTexture()
{
	Image missingTextureImage = Image( "Data/Images/MissingTexture.png" );
	m_missingTexture = CreateTextureFromImage( missingTextureImage, missingTextureImage.GetImageFilePath().c_str() );
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::GetMissingTexure()
{
	return m_missingTexture;
}

//-----------------------------------------------------------------------------------------------
void Renderer::CreateBlendStates()
{
	// Opaque 
	D3D11_BLEND_DESC blendDesc = { };
	blendDesc.RenderTarget[ 0 ].BlendEnable = TRUE;
	blendDesc.RenderTarget[ 0 ].SrcBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[ 0 ].DestBlend = D3D11_BLEND_ZERO;
	blendDesc.RenderTarget[ 0 ].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[ 0 ].SrcBlendAlpha = blendDesc.RenderTarget[ 0 ].SrcBlend;
	blendDesc.RenderTarget[ 0 ].DestBlendAlpha = blendDesc.RenderTarget[ 0 ].DestBlend;
	blendDesc.RenderTarget[ 0 ].BlendOpAlpha = blendDesc.RenderTarget[ 0 ].BlendOp;
	blendDesc.RenderTarget[ 0 ].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	HRESULT hr = m_device->CreateBlendState( &blendDesc, &m_blendStates[ (int)( BlendMode::OPAQUE ) ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateBlendState for BlendMode::OPAQUE failed." );
	}

	// Alpha
	blendDesc.RenderTarget[ 0 ].BlendEnable = TRUE;
	blendDesc.RenderTarget[ 0 ].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDesc.RenderTarget[ 0 ].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[ 0 ].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[ 0 ].SrcBlendAlpha = blendDesc.RenderTarget[ 0 ].SrcBlend;
	blendDesc.RenderTarget[ 0 ].DestBlendAlpha = blendDesc.RenderTarget[ 0 ].DestBlend;
	blendDesc.RenderTarget[ 0 ].BlendOpAlpha = blendDesc.RenderTarget[ 0 ].BlendOp;
	blendDesc.RenderTarget[ 0 ].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	hr = m_device->CreateBlendState( &blendDesc, &m_blendStates[ (int)( BlendMode::ALPHA ) ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateBlendState for BlendMode::ALPHA failed." );
	}

	// Additive
	blendDesc.RenderTarget[ 0 ].BlendEnable = TRUE;
	blendDesc.RenderTarget[ 0 ].SrcBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[ 0 ].DestBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[ 0 ].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[ 0 ].SrcBlendAlpha = blendDesc.RenderTarget[ 0 ].SrcBlend;
	blendDesc.RenderTarget[ 0 ].DestBlendAlpha = blendDesc.RenderTarget[ 0 ].DestBlend;
	blendDesc.RenderTarget[ 0 ].BlendOpAlpha = blendDesc.RenderTarget[ 0 ].BlendOp;
	blendDesc.RenderTarget[ 0 ].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	hr = m_device->CreateBlendState( &blendDesc, &m_blendStates[ (int)( BlendMode::ADDITIVE ) ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateBlendState for BlendMode::ADDITIVE failed." );
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::CreateSamplerStates()
{
	// Point Clamp
	D3D11_SAMPLER_DESC samplerDesc = { };
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

	HRESULT hr = m_device->CreateSamplerState( &samplerDesc, &m_samplerStates[ (int)SamplerMode::POINT_CLAMP ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateSamplerState for SamplerMode::POINT_CLAMP failed." );
	}

	// Bilinear Wrap
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

	hr = m_device->CreateSamplerState( &samplerDesc, &m_samplerStates[ (int)SamplerMode::BILINEAR_WRAP ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateSamplerState for SamplerMode::BILINEAR_WRAP failed." );
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::CreateRasterizerStates()
{
	// Solid Cull None
	D3D11_RASTERIZER_DESC rasterizerDesc = { };
	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.AntialiasedLineEnable = true;

	HRESULT hr = m_device->CreateRasterizerState( &rasterizerDesc, &m_rasterizerStates[ (int) RasterizerMode::SOLID_CULL_NONE ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateRasterizerState for RasterizerMode::SOLID_CULL_NONE failed." );
	}

	// Solid Cull Back
	rasterizerDesc = { };
	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState( &rasterizerDesc, &m_rasterizerStates[ (int)RasterizerMode::SOLID_CULL_BACK ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateRasterizerState for RasterizerMode::SOLID_CULL_BACK failed." );
	}

	// Wireframe Cull None
	rasterizerDesc = { };
	rasterizerDesc.FillMode = D3D11_FILL_WIREFRAME;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState( &rasterizerDesc, &m_rasterizerStates[ (int)RasterizerMode::WIREFRAME_CULL_NONE ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateRasterizerState for RasterizerMode::WIREFRAME_CULL_NONE failed." );
	}

	// Wireframe Cull Back
	rasterizerDesc = { };
	rasterizerDesc.FillMode = D3D11_FILL_WIREFRAME;
	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState( &rasterizerDesc, &m_rasterizerStates[ (int)RasterizerMode::WIREFRAME_CULL_BACK ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateRasterizerState for RasterizerMode::WIREFRAME_CULL_NONE failed." );
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::CreateDepthStencilStates()
{
	// Disabled
	D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
	HRESULT hr = m_device->CreateDepthStencilState( &depthStencilDesc, &m_depthStencilStates[ (int) DepthMode::DISABLED ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateDepthStencilState for DepthMode::DISABLED failed." );
	}

	// Read only always
	depthStencilDesc = {};
	depthStencilDesc.DepthEnable = TRUE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;

	hr = m_device->CreateDepthStencilState( &depthStencilDesc, &m_depthStencilStates[ (int)DepthMode::READ_ONLY_ALWAYS ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateDepthStencilState for DepthMode::READ_ONLY_ALWAYS failed." );
	}

	// Read only less equal
	depthStencilDesc = {};
	depthStencilDesc.DepthEnable = TRUE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;

	hr = m_device->CreateDepthStencilState( &depthStencilDesc, &m_depthStencilStates[ (int)DepthMode::READ_ONLY_LESS_EQUAL ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateDepthStencilState for DepthMode::READ_ONLY_LESS_EQUAL failed." );
	}

	// Read write less equal
	depthStencilDesc = {};
	depthStencilDesc.DepthEnable = TRUE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;

	hr = m_device->CreateDepthStencilState( &depthStencilDesc, &m_depthStencilStates[ (int)DepthMode::READ_WRITE_LESS_EQUAL ] );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "CreateDepthStencilState for DepthMode::READ_ONLY_LESS_EQUAL failed." );
	}
}
