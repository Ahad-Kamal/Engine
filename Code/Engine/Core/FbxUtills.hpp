#pragma once
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/SkinnedVertex.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Game/Framework/EngineBuildPreferences.hpp"
#include <string>
#include <map>

#if defined( ENGINE_FBX_ENABLED )
#include <fbxsdk.h>
#include "../Math/Quaternions.hpp"


//-----------------------------------------------------------------------------------------------
class VertexBuffer;
class IndexBuffer;
class ConstantBuffer;
class Texture;
class Bone;
struct BoneIW;
struct AnimLayer;
struct Keyframe;
struct AnimationClip;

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
	class FbxSkin;
}

//-----------------------------------------------------------------------------------------------
typedef std::vector<fbxsdk::FbxMesh*> MeshList;
typedef std::vector<fbxsdk::FbxSkeleton*> SkelList;
typedef std::vector<Bone*> BoneList;
typedef std::vector<Keyframe> Keyframes;
typedef std::vector<AnimationClip*> Animations;
typedef std::vector<SkinnedVertex> SkinVertexList;
typedef std::map<int, std::vector<BoneIW>> BoneIndexWeightMap;

//-----------------------------------------------------------------------------------------------
class Mesh
{
public:
	Mesh( FbxMesh* mesh, std::string name );
	Mesh( MeshList meshes, std::string name );
	Mesh( VertexList const& vertices, IndexList const& indices, std::string name, Mat44 const& modelToWorld, std::string const& texturePath = "" );
	Mesh( SkinVertexList const& vertices, IndexList const& indices, std::string name, Mat44 const& modelToWorld, std::string const& texturePath = ""  );
	~Mesh();

	void CreateWireframeVerts();

	void Render() const;
	void RenderWireframe() const;

	Texture* GetTexture();
	void SetTexture( std::string textureFilePath );

public:
	std::string m_name;
	Mat44 m_modelToWorldTransform;

	SkinVertexList m_vertices;
	IndexList m_indices;

	SkinVertexList m_wireframeVerts;
	IndexList m_wireframeIndices;

private:
	VertexBuffer* m_vertexBuffer = nullptr;
	IndexBuffer* m_indexBuffer = nullptr;

	VertexBuffer* m_wireframeVertBuffer = nullptr;
	IndexBuffer* m_wireframeIndexBuffer = nullptr;

	Texture* m_texture = nullptr;
};

//-----------------------------------------------------------------------------------------------
class Skeleton
{
public:
	Skeleton( SkelList bones, std::string name, FbxScene* scene );
	Skeleton( BoneList bones, std::string name, Mat44 const& modelToWorld );
	~Skeleton();

	void CreateJointsAndBones( float jointRadius = 5.f, float boneRadius = 1.f );
	void EvaluateBone( Bone* bone );
	void SetToBindPose();

	void Render() const;

	Bone* GetRootBone();

public:
	std::string m_name;
	BoneList m_boneList;
	Mat44 m_modelToWorldTransform;
	// Note: make this skinned?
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
	Bone( FbxSkeleton* skeleton, std::string const& name, FbxScene* scene );
	Bone( std::string const& name, Mat44 const& inverseBindPose, bool isRoot = false );

public:
	std::string m_name;

	Mat44 m_localTransform;
	Mat44 m_globalTransform;

	Mat44 m_bindPose;
	Mat44 m_globalBindPose;
	Mat44 m_inverseBindPose;
	
	Bone* m_parentBone = nullptr;
	std::vector<Bone*> m_childBones;

	FbxNode* m_node;
	bool m_isRoot;
};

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

// Wrappers for the FbxAnimStack and FbxAnimLayer classes (Potentially delete later?)
//-----------------------------------------------------------------------------------------------
struct AnimStack
{
public:
	std::string m_name;
	std::vector<AnimLayer*> m_layers;
	FbxAnimStack* m_stack = nullptr;

public:
	AnimStack( FbxAnimStack* stack );
};

//-----------------------------------------------------------------------------------------------
struct AnimLayer
{
public:
	std::string m_name;
	FbxAnimLayer* m_layer = nullptr;

public:
	AnimLayer( FbxAnimLayer* layer );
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