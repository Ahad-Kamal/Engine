#pragma once
#include "Engine/Core/VertexUtils.hpp"
#include <fbxsdk.h>
#include <string>


//-----------------------------------------------------------------------------------------------
class VertexBuffer;
class IndexBuffer;

//-----------------------------------------------------------------------------------------------
typedef std::vector<FbxMesh*> MeshList;

//-----------------------------------------------------------------------------------------------
// Loading Utils
void InitializeFbxManager( FbxManager*& fbxManager );
FbxString GetAttributeTypeName( FbxNodeAttribute::EType type );
void PrintFbxHierarchyToFile( std::string fbxFileName, std::string outputFile );
std::string ConvertFbxStringToStdString( FbxString fbxString );

// Mesh Utils
MeshList GetMeshesFromAScene( FbxScene* scene );

// Struct Utils
Vec2 ConvertFbxVector2ToVec2( FbxVector2 fbxVector2 );
Vec3 ConvertFbxVector4ToVec3( FbxVector4 fbxVector4 );

//-----------------------------------------------------------------------------------------------
class FbxModel
{
public:
	FbxModel( FbxMesh* mesh );
	~FbxModel();

	void Render() const;

public:
	VertexList m_vertices;
	IndexList m_indices;

private:
	VertexBuffer* m_vertexBuffer = nullptr;
	IndexBuffer* m_indexBuffer = nullptr;
};