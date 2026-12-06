#include "Engine/Renderer/ShadowMap.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#include <d3d11.h>

//-----------------------------------------------------------------------------------------------
ShadowMap::ShadowMap()
{
}

//-----------------------------------------------------------------------------------------------
ShadowMap::~ShadowMap()
{
	DX_SAFE_RELEASE( m_samplerState );
	DX_SAFE_RELEASE( m_shaderResourceView );
	DX_SAFE_RELEASE( m_depthStencilView );
	DX_SAFE_RELEASE( m_texture );
}

//-----------------------------------------------------------------------------------------------
ShadowMap* ShadowMap::CreateShadowMap( unsigned int width, unsigned int height )
{
	ShadowMap* newShadowMap = new ShadowMap();
	newShadowMap->m_width = width;
	newShadowMap->m_height = height;

	D3D11_TEXTURE2D_DESC textureDesc = {};
	textureDesc.Width = width;
	textureDesc.Height = height;
	textureDesc.MipLevels = 1;
	textureDesc.ArraySize = 1;
	textureDesc.Usage = D3D11_USAGE_DEFAULT;
	textureDesc.Format = DXGI_FORMAT_R32_TYPELESS;
	textureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
	textureDesc.SampleDesc.Count = 1;

	HRESULT hr;
	hr = g_engine->m_render->GetDevice()->CreateTexture2D( &textureDesc, nullptr, &newShadowMap->m_texture );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( Stringf( "Error creating render texture" ) );
	}

	D3D11_DEPTH_STENCIL_VIEW_DESC depthDesc = {};
	depthDesc.Format = DXGI_FORMAT_D32_FLOAT;
	depthDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;

	hr = g_engine->m_render->GetDevice()->CreateDepthStencilView( newShadowMap->m_texture, &depthDesc, &newShadowMap->m_depthStencilView );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( Stringf( "Error creating depth stencil" ) );
	}

	D3D11_SHADER_RESOURCE_VIEW_DESC shaderDesc = {};
	shaderDesc.Format = DXGI_FORMAT_R32_FLOAT;
	shaderDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	shaderDesc.Texture2D.MipLevels = 1;

	hr = g_engine->m_render->GetDevice()->CreateShaderResourceView( newShadowMap->m_texture, &shaderDesc, &newShadowMap->m_shaderResourceView );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( Stringf( "Error creating shader resource" ) );
	}

	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
	samplerDesc.BorderColor[ 0 ] = 1.f;
	samplerDesc.BorderColor[ 1 ] = 1.f;
	samplerDesc.BorderColor[ 2 ] = 1.f;
	samplerDesc.BorderColor[ 3 ] = 1.f;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_LESS_EQUAL;
	samplerDesc.MinLOD = 0.f;
	samplerDesc.MaxLOD = 0.f;

	hr = g_engine->m_render->GetDevice()->CreateSamplerState( &samplerDesc, &newShadowMap->m_samplerState );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( Stringf( "Error creating sampler state" ) );
	}

	return newShadowMap;
}

//-----------------------------------------------------------------------------------------------
unsigned int ShadowMap::GetWidth() const
{
	return m_width;
}

//-----------------------------------------------------------------------------------------------
unsigned int ShadowMap::GetHeight() const
{
	return m_height;
}

//-----------------------------------------------------------------------------------------------
ID3D11DepthStencilView* ShadowMap::GetDepthStencilView() const
{
	return m_depthStencilView;
}

//-----------------------------------------------------------------------------------------------
ID3D11ShaderResourceView* ShadowMap::GetShaderResourceView() const
{
	return m_shaderResourceView;
}

//-----------------------------------------------------------------------------------------------
ID3D11SamplerState* ShadowMap::GetSamplerState() const
{
	return m_samplerState;
}