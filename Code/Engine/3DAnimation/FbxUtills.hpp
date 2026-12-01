#pragma once
#include "Game/Framework/EngineBuildPreferences.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/SkinnedVertex.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Quaternions.hpp"
#include <string>
#include <map>

#if defined( ENGINE_FBX_ENABLED )
#include <fbxsdk.h>


//-----------------------------------------------------------------------------------------------
class Mesh;
class Skeleton;
class Bone;
struct BoneIW;
struct Keyframe;
struct AnimationClip;
class Model;

class VertexBuffer;
class IndexBuffer;
class Texture;
class ConstantBuffer;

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
	class FbxSkin;
}

//-----------------------------------------------------------------------------------------------
typedef std::vector<fbxsdk::FbxMesh*> MeshList;
typedef std::vector<SkinnedVertex> SkinVertexList;
typedef std::vector<fbxsdk::FbxSkeleton*> SkelList;
typedef std::vector<Bone*> BoneList;
typedef std::vector<Keyframe> Keyframes;
typedef std::vector<AnimationClip*> Animations;
typedef std::map<int, std::vector<BoneIW>> BoneIndexWeightMap;


//-----------------------------------------------------------------------------------------------
struct BoneIW
{
	unsigned char m_index = 0;
	float m_weight = 0.f;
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
std::vector<BoneIW> GetControlPoints( BoneIndexWeightMap const& map, int index );

// Skeleton Utils
SkelList GetSkeletonsFromAScene( FbxScene* scene );
void AddSkeletonFromNode( SkelList& skeletons, FbxNode* node );
void AssignBonesParents( BoneList& bones, Strings const& parents );
Bone* GetBoneFromNode( Skeleton const* skeleton, FbxNode* node );
int GetChainLengthToRoot( Bone const* bone );
Mat44 GetLocalTransformFromWorld( Bone const* bone, Vec3 position );
Mat44 GetWorldTransformFromLocal( Bone const* bone, Vec3 position );

// Animation Utils
Animations GetAnimations( FbxScene* scene, Skeleton* skeleton, int fps = 30 );
BoneIndexWeightMap GetBoneIndexAndWeights( FbxSkin* skin, Skeleton* skeleton );
void CalculateBindPosesAndInverse( Model* model, FbxMesh* fbxMesh );
std::vector<Mat44> GetSkinningMatrices( Skeleton const* skeleton );
SkinVertexList SkinMesh( Model* model );
Keyframe CreateKeyframeFromPose( Skeleton const* skeleton );

// Struct Utils
Vec2 ConvertFbxVector2ToVec2( FbxVector2 fbxVector2 );
Vec3 ConvertFbxVector4ToVec3( FbxVector4 fbxVector4 );
Vec3 ConvertQuatToEulerWithFBXAMatrix( Quaternion quaternion );
std::string ConvertFbxStringToStdString( fbxsdk::FbxString fbxString );
Strings CovertFbxStringListToStrings( FbxStringList& stringList );
Mat44 ConvertFbxAMatrixToMat44( FbxAMatrix matrix ); // For Transform matrices
Mat44 ConvertFbxMatrixToMat44( FbxMatrix matrix );
Vec3 ConvertEngineOffsetToFbx( Vec3 const& offset );


#endif