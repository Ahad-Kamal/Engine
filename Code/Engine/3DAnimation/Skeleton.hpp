#pragma once
#include "Game/Framework/EngineBuildPreferences.hpp"
#include "Engine/3DAnimation/FbxUtills.hpp"

#if defined( ENGINE_FBX_ENABLED )


//-----------------------------------------------------------------------------------------------
class VertexBuffer;
class IndexBuffer;
class IKTarget;

//-----------------------------------------------------------------------------------------------
class Skeleton
{
public:
	Skeleton( SkelList bones, std::string name, FbxScene* scene );
	Skeleton( BoneList bones, std::string name, Mat44 const& modelToWorld );
	~Skeleton();

	void CreateJointsAndBones( float jointRadius = 5.f, float boneRadius = 1.f, int selectedIndex = -1, bool showIK = false );
	void EvaluateBone( Bone* bone );
	void EvaluateBones();
	void SetToBindPose();

	void Render() const;

	Bone* GetRootBone();
	Bone* GetBoneByName( std::string const& name );
	void SetAllIKTargetsToJoint();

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
	friend Skeleton;

public:
	Bone( FbxSkeleton* skeleton, std::string const& name, FbxScene* scene );
	Bone( std::string const& name, Mat44 const& inverseBindPose, bool isRoot = false );

	float GetLengthToParent();
	std::vector<float> GetLengthToChildren();

	Vec3 GetLocalPosition() const;
	Quaternion GetLocalRotation() const;
	float GetLocalScale() const;
	FbxNode* GetNode();

public:
	std::string m_name;

	Mat44 m_localTransform;
	Mat44 m_globalTransform;

	Mat44 m_bindPose;
	Mat44 m_globalBindPose;
	Mat44 m_inverseBindPose;

	Bone* m_parentBone = nullptr;
	std::vector<Bone*> m_childBones;
	bool m_isRoot;

	IKTarget* m_ikTarget = nullptr;

private:
	FbxNode* m_node = nullptr;
};

//-----------------------------------------------------------------------------------------------
class IKTarget
{
	friend Bone;

public:
	IKTarget() = default;
	IKTarget( bool isActive, Bone* targetBone, Vec3 position = Vec3(), int chainLength = 1 );

	void Solve( Skeleton* skeleton );
	void SetTargetPosToJoint();

public:
	Bone* m_targetBone = nullptr;
	EulerAngles m_boneConstraints = EulerAngles( 360.f, 360.f, 360.f );
	Vec3 m_position;
	EulerAngles m_storedFwd;
	int m_chainLength = 1;
	bool m_isActive = false;
};

#endif