#pragma once
#include <vector>


//-----------------------------------------------------------------------------------------------
struct ID3D11Texture2D;
struct ID3D11RenderTargetView;
struct ID3D11ShaderResourceView;
struct RenderTexture;

//-----------------------------------------------------------------------------------------------
typedef std::vector<RenderTexture*> RenderTextures;

//-----------------------------------------------------------------------------------------------
struct RenderTexture
{
	friend class Renderer;

private:
	RenderTexture();
	RenderTexture( RenderTexture const& copy ) = delete;
	~RenderTexture();

	static RenderTexture* CreateRenderTexture( unsigned int width, unsigned int height );
	static void CreateBlurTextures( RenderTextures& blurUpTextures, RenderTextures& blurDownTextures, unsigned int screenWidth, unsigned int screenHeight );

protected:
	unsigned int m_width = 0;
	unsigned int m_height = 0;

	ID3D11Texture2D* m_texture = nullptr;
	ID3D11RenderTargetView* m_renderTargetView = nullptr;
	ID3D11ShaderResourceView* m_shaderResourceView = nullptr;
};