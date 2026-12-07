#pragma once
#include <string>


//-----------------------------------------------------------------------------------------------
struct ID3D11Texture2D;
struct ID3D11DepthStencilView;
struct ID3D11ShaderResourceView;
struct ID3D11SamplerState;
class Texture;

//-----------------------------------------------------------------------------------------------
struct ShadowMap
{
	friend class Renderer;

private:
	ShadowMap();
	ShadowMap( ShadowMap const& copy ) = delete;
	~ShadowMap();

public:
	static ShadowMap* CreateShadowMap( unsigned int width, unsigned int height );

	unsigned int GetWidth() const;
	unsigned int GetHeight() const;

private:
	ID3D11DepthStencilView* GetDepthStencilView() const;
	ID3D11ShaderResourceView* GetShaderResourceView() const;
	ID3D11SamplerState* GetSamplerState() const;

protected:
	unsigned int m_width = 0;
	unsigned int m_height = 0;

	ID3D11Texture2D* m_texture = nullptr;
	ID3D11DepthStencilView* m_depthStencilView = nullptr;
	ID3D11ShaderResourceView* m_shaderResourceView = nullptr;
	ID3D11SamplerState* m_samplerState = nullptr;
};