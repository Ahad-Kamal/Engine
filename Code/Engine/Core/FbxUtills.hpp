#pragma once
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Game/Framework/EngineBuildPreferences.hpp"
#include <string>
#include <map>

#if defined( ENGINE_FBX_ENABLED )
#include <fbxsdk.h>


//-----------------------------------------------------------------------------------------------
class VertexBuffer;
class IndexBuffer;
class Texture;
class Bone;
class AnimLayer;

//-----------------------------------------------------------------------------------------------
namespace fbxsdk
{
	class FbxManager;
	class FbxScene;
	class FbxMesh;
	class FbxSkeleton;
	class FbxString;
	class FbxVector2;
	class FbxVector4;
	class FbxAnimStack;
	class FbxAnimLayer;
}

//-----------------------------------------------------------------------------------------------
typedef std::vector<fbxsdk::FbxMesh*> MeshList;
typedef std::vector<fbxsdk::FbxSkeleton*> SkelList;
typedef std::vector<Bone*> BoneList;

//-----------------------------------------------------------------------------------------------
class Model
{
public:
	Model( FbxMesh* mesh, std::string name );
	Model( MeshList meshes, std::string name );
	Model( VertexList const& vertices, IndexList const& indices, std::string name );
	~Model();

	void Render() const;

	void SetTexture( std::string textureFilePath );

public:
	std::string m_name;
	Mat44 m_modelToWorldTransform;
	VertexList m_vertices;
	IndexList m_indices;

private:
	VertexBuffer* m_vertexBuffer = nullptr;
	IndexBuffer* m_indexBuffer = nullptr;

	Texture* m_texture = nullptr;
};

//-----------------------------------------------------------------------------------------------
class Skeleton
{
public:
	Skeleton( SkelList bones, std::string name );
	~Skeleton();

	void CreateJointsAndBones();

	void Render() const;

public:
	std::string m_name;
	std::map< std::string, Bone* > m_boneMap;

	VertexList m_vertices;
	IndexList m_indices;

private:
	VertexBuffer* m_vertexBuffer = nullptr;
	IndexBuffer* m_indexBuffer = nullptr;
};

//-----------------------------------------------------------------------------------------------
class Bone
{
public:
	Bone( FbxSkeleton* skeleton, std::string name );

private:


public:
	std::string m_name;
	FbxNode* m_node;
	bool m_isRoot;
	Vec3 m_jointPosition;
	BoneList m_childBones;
	Bone* m_parentBone = nullptr;
};

// Wrappers for the FbxAnimStack and FbxAnimLayer classes
//-----------------------------------------------------------------------------------------------
class AnimStack
{
public:
	AnimStack( FbxAnimStack* stack );



public:
	std::string m_name;

	std::vector<AnimLayer*> m_layers;
private:
	FbxAnimStack* m_stack = nullptr;
};

//-----------------------------------------------------------------------------------------------
class AnimLayer
{
public:
	AnimLayer( FbxAnimLayer* layer );

public:
	std::string m_name;
	FbxAnimLayer* m_layer = nullptr;
private:
};

//-----------------------------------------------------------------------------------------------
// Loading Utils
void InitializeFbxManager( fbxsdk::FbxManager*& fbxManager );
fbxsdk::FbxString GetAttributeTypeName( FbxNodeAttribute::EType type );
void PrintFbxHierarchyToFile( std::string fbxFileName, std::string outputFile );
void ConvertASCIIFileToBinary( const char* asciiFilePath );
void ConvertBinaryFileToASCII( const char* binaryFilePath );
Model* ImportModelDataFromFile( std::string const& inputFilePath );

// Output Utils
void ExportModelDataToFile( Model* model, std::string outputFile );

// Mesh Utils
MeshList GetMeshesFromAScene( FbxScene* scene );
Texture* GetMeshDiffuseMaterial( FbxMesh* mesh );
std::vector<Vec2> GetUVsFromPolygonVertex( FbxMesh const* mesh, std::string const& uvName, std::vector<int> const& indices, int polygonIndex );
std::vector<Vec3> GetNormalsFromPolygonVertex( FbxMesh const* mesh, std::vector<int> const& indices, int polygonIndex );

// Skeleton Utils
SkelList GetSkeletonsFromAScene( FbxScene* scene );
void AddSkeletonFromNode( SkelList& skeletons, FbxNode* node );

// Animation Utils
void GetAnimations( FbxScene* scene, Skeleton* skeleton );

// Struct Utils
Vec2 ConvertFbxVector2ToVec2( FbxVector2 fbxVector2 );
Vec3 ConvertFbxVector4ToVec3( FbxVector4 fbxVector4 );
std::string ConvertFbxStringToStdString( fbxsdk::FbxString fbxString );
Strings CovertFbxStringListToStrings( FbxStringList& stringList );

#endif