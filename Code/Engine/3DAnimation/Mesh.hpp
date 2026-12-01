#pragma once
#include "Game/Framework/EngineBuildPreferences.hpp"
#include "Engine/3DAnimation/FbxUtills.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/SkinnedVertex.hpp"
#include "Engine/Math/Mat44.hpp"
#include <vector>
#include <string>

#if defined( ENGINE_FBX_ENABLED )


//-----------------------------------------------------------------------------------------------
class Skeleton;
class Texture;
class VertexBuffer;
class IndexBuffer;


//-----------------------------------------------------------------------------------------------
class Mesh
{
public:
	Mesh( FbxMesh* mesh, std::string name, Skeleton* skeleton );
	Mesh( MeshList meshes, std::string name );
	Mesh( VertexList const& vertices, IndexList const& indices, std::string name, Mat44 const& modelToWorld, std::string const& texturePath = "" );
	Mesh( SkinVertexList const& vertices, IndexList const& indices, std::string name, Mat44 const& modelToWorld, std::string const& texturePath = "" );
	~Mesh();

	void CreateWireframeVerts();

	void Render() const;
	void RenderWireframe() const;

	Texture* GetTexture();
	void SetTexture( std::string textureFilePath );

	FbxNode* GetNode();

public:
	std::string m_name;
	Mat44 m_modelToWorldTransform;

	SkinVertexList m_vertices;
	IndexList m_indices;

	SkinVertexList m_wireframeVerts;
	IndexList m_wireframeIndices;

	std::vector<int> m_fbxControlPointIndices;

private:
	VertexBuffer* m_vertexBuffer = nullptr;
	IndexBuffer* m_indexBuffer = nullptr;

	VertexBuffer* m_wireframeVertBuffer = nullptr;
	IndexBuffer* m_wireframeIndexBuffer = nullptr;

	Texture* m_texture = nullptr;

	FbxNode* m_node = nullptr;
};

#endif