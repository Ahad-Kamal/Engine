#include "Engine/Renderer/RenderTarget.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#include <d3d11.h>


//-----------------------------------------------------------------------------------------------
RenderTexture::RenderTexture()
{
}

//-----------------------------------------------------------------------------------------------
RenderTexture::~RenderTexture()
{
	DX_SAFE_RELEASE( m_texture );
	DX_SAFE_RELEASE( m_renderTargetView );
	DX_SAFE_RELEASE( m_shaderResourceView );
}

//-----------------------------------------------------------------------------------------------
RenderTexture* RenderTexture::CreateRenderTexture( unsigned int width, unsigned int height )
{
	RenderTexture* newRenderTexture = new RenderTexture();

	D3D11_TEXTURE2D_DESC renderTextureDesc = { };
	renderTextureDesc.Width = width;
	renderTextureDesc.Height = height;
	renderTextureDesc.MipLevels = 1;
	renderTextureDesc.ArraySize = 1;
	renderTextureDesc.Usage = D3D11_USAGE_DEFAULT;
	renderTextureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	renderTextureDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
	renderTextureDesc.SampleDesc.Count = 1;

	HRESULT hr;
	hr = g_engine->m_render->GetDevice()->CreateTexture2D( &renderTextureDesc, nullptr, &newRenderTexture->m_texture );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( Stringf( "Error creating render texture" ) );
	}

	hr = g_engine->m_render->GetDevice()->CreateRenderTargetView( newRenderTexture->m_texture, nullptr, &newRenderTexture->m_renderTargetView );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( Stringf( "Error creating render texture" ) );
	}

	hr = g_engine->m_render->GetDevice()->CreateShaderResourceView( newRenderTexture->m_texture, NULL, &newRenderTexture->m_shaderResourceView );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( Stringf( "Error creating shader resource view" ) );
	}

	newRenderTexture->m_width = width;
	newRenderTexture->m_height = height;

	return newRenderTexture;
}

//-----------------------------------------------------------------------------------------------
void RenderTexture::CreateBlurTextures( RenderTextures& blurUpTextures, RenderTextures& blurDownTextures, unsigned int screenWidth, unsigned int screenHeight )
{
	float aspectRatio = static_cast<float>( screenWidth ) / static_cast<float>( screenHeight );
	unsigned int width = screenWidth;
	unsigned int height = screenHeight;

	while( height > 64 )
	{
		height /= 2;
		width = static_cast<unsigned int>( height * aspectRatio );

		RenderTexture* blurDownTexture = RenderTexture::CreateRenderTexture( width, height );
		blurDownTextures.push_back( blurDownTexture );

		if( height > 64 )
		{
			RenderTexture* blurUpTexture = RenderTexture::CreateRenderTexture( width, height );
			blurUpTextures.push_back( blurUpTexture );
		}
	}
}
