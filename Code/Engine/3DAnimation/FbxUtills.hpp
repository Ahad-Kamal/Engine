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
struct JointPose
{
public:
	std::string m_name;
	Vec3 m_position;
	Quaternion m_orientation; // Note: replace with Quaternions later
	float m_scale;

public:
	explicit JointPose( std::string const& name, Vec3 const& position, Quaternion const& orientation, float scale = 1.f );

	Mat44 GetAsMatrix();
};

//-----------------------------------------------------------------------------------------------
struct Keyframe // Skeleton Pose
{
public:
	std::vector<JointPose> m_jointPoses;

public:
	explicit Keyframe( std::vector<JointPose> const& jointPoses );
};


//-----------------------------------------------------------------------------------------------
struct AnimationClip
{
public:
	AnimationClip( std::string const& animName, Keyframes keyframes, int fps, int frameCount ); // Note: make this explicit later

	Keyframe GetKeyframeAtTime( float time );

public:
	std::string m_name;
	Keyframes m_keyframes;
	unsigned int m_framesPerSecond;
	unsigned int m_frameCount;
};

//-----------------------------------------------------------------------------------------------
class Model
{
public:
	Model() = default;
	Model( Mesh* mesh, Skeleton* skeleton, Animations animations );
	~Model();

	std::string GetModelName() const;

	void EvaluateAnimAtTime( double time );
	void SetAnimationByName( std::string const& name );
	void SetAnimationByIndex( unsigned int index );
	void SwitchAnimation( int animToSwitchTo );
	AnimationClip* GetAnimationByName( std::string const& name );
	std::string GetCurrentAnimationName();
	double GetCurrentAnimPeriod() const;

public:
	Mesh* m_mesh = nullptr;
	Skeleton* m_skeleton = nullptr;
	Animations m_animations;
	AnimationClip* m_currentAnimation;
	unsigned int m_animationIndex = 0;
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
void AssignBonesParents( BoneList& bones, Strings const& parents );

// Animation Utils
Animations GetAnimations( FbxScene* scene, Skeleton* skeleton, int fps = 30 );
BoneIndexWeightMap GetBoneIndexAndWeights( FbxSkin* skin ); // NOTE: This might not work if a model has bones with no clusters, if such a problem occurs look here first.
void CalculateInverseBindPoses( Model* model, FbxMesh* fbxMesh );
std::vector<Mat44> GetSkinningMatrices( Skeleton const* skeleton );
SkinVertexList SkinMesh( Model* model ); // Note: CPU side skinning, used for testing purposes

// Struct Utils
Vec2 ConvertFbxVector2ToVec2( FbxVector2 fbxVector2 );
Vec3 ConvertFbxVector4ToVec3( FbxVector4 fbxVector4 );
std::string ConvertFbxStringToStdString( fbxsdk::FbxString fbxString );
Strings CovertFbxStringListToStrings( FbxStringList& stringList );
Mat44 ConvertFbxAMatrixToMat44( FbxAMatrix matrix ); // For Transform matrices
Mat44 ConvertFbxMatrixToMat44( FbxMatrix matrix );


#endif