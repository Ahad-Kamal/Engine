#pragma once
#include <string>


//-----------------------------------------------------------------------------------------------
struct ID3D11VertexShader;
struct ID3D11PixelShader;
struct ID3D11GeometryShader;
struct ID3D11InputLayout;

//-----------------------------------------------------------------------------------------------
struct ShaderConfig
{
	std::string m_name;
	std::string m_vertexEntryPoint = "VertexMain";
	std::string m_geometryEntryPoint = "GeometryMain";
	std::string m_pixelEntryPoint = "PixelMain";
};

//-----------------------------------------------------------------------------------------------
enum class VertexType
{
	VERTEX_PCU,
	VERTEX_PCUTBN,
	VERTEX_SKINNED,
	COUNT
};

//-----------------------------------------------------------------------------------------------
class Shader
{
	friend class Renderer;

public:
	Shader( const ShaderConfig& config );
	Shader( const Shader& copy ) = delete;
	~Shader();

	const std::string& GetName() const;

private:
	ShaderConfig m_config;
	VertexType m_vertexType = VertexType::VERTEX_PCU;
	ID3D11VertexShader* m_vertexShader = nullptr;
	ID3D11PixelShader* m_pixelShader = nullptr;
	ID3D11GeometryShader* m_geometryShader = nullptr;
	ID3D11InputLayout* m_inputLayout = nullptr;
};