#pragma once


//-----------------------------------------------------------------------------------------------
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;

//-----------------------------------------------------------------------------------------------
class StructuredBuffer
{
	friend class Renderer;

public:
	StructuredBuffer( ID3D11Device* device, unsigned int elementCount, unsigned int elementSize );
	StructuredBuffer( const StructuredBuffer& copy ) = delete;
	virtual ~StructuredBuffer();

	void Create( void const* initialData );
	void Update( ID3D11DeviceContext* context, void const* data );

private:
	ID3D11Device* m_device = nullptr;
	ID3D11Buffer* m_buffer = nullptr;
	ID3D11ShaderResourceView* m_shaderResourceView = nullptr;

	unsigned int m_elementCount = 0;
	unsigned int m_elementSize = 0;
};