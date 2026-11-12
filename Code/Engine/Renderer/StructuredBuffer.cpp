#include "Engine/Renderer/StructuredBuffer.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <d3d11.h>


//-----------------------------------------------------------------------------------------------
StructuredBuffer::StructuredBuffer( ID3D11Device* device, unsigned int elementCount, unsigned int elementSize )
	: m_device( device )
	, m_elementCount( elementCount )
	, m_elementSize( elementSize )
{
}

//-----------------------------------------------------------------------------------------------
StructuredBuffer::~StructuredBuffer()
{
	DX_SAFE_RELEASE( m_buffer );
	DX_SAFE_RELEASE( m_shaderResourceView );
}

//-----------------------------------------------------------------------------------------------
void StructuredBuffer::Create( void const* initialData )
{
	GUARANTEE_OR_DIE( m_elementCount > 0, "Structured buffer must contain at least one element." );
	GUARANTEE_OR_DIE( m_elementSize > 0, "Structured buffer element size must be greater than zero." );
	GUARANTEE_OR_DIE( m_elementCount <= UINT_MAX / m_elementSize, "Structured buffer is too large." );

	// Create Buffer
	unsigned int bufferSize = m_elementCount * m_elementSize;

	D3D11_BUFFER_DESC bufferDesc = {};
	bufferDesc.Usage = D3D11_USAGE_DEFAULT;
	bufferDesc.ByteWidth = bufferSize;
	bufferDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	bufferDesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
	bufferDesc.StructureByteStride = m_elementSize;

	D3D11_SUBRESOURCE_DATA initialBufferData = {};
	initialBufferData.pSysMem = initialData;

	HRESULT hr = m_device->CreateBuffer( &bufferDesc, initialData ? &initialBufferData : nullptr, &m_buffer );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Could not create structured buffer." );
	}

	// Create Shader Resource View
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = DXGI_FORMAT_UNKNOWN;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
	srvDesc.Buffer.FirstElement = 0;
	srvDesc.Buffer.NumElements = m_elementCount;

	hr = m_device->CreateShaderResourceView( m_buffer, &srvDesc, &m_shaderResourceView );
	if( !SUCCEEDED( hr ) )
	{
		ERROR_AND_DIE( "Could not create structured buffer SRV." );
	}
}

//-----------------------------------------------------------------------------------------------
void StructuredBuffer::Update( ID3D11DeviceContext* context, void const* data )
{
	GUARANTEE_OR_DIE( m_buffer != nullptr, "Cannot update a structured buffer before creating it." );
	GUARANTEE_OR_DIE( context != nullptr && data != nullptr, "Invalid structured buffer update." );

	context->UpdateSubresource( m_buffer, 0, nullptr, data, 0, 0 );
}