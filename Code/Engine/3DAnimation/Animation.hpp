#pragma once
#include "Game/Framework/EngineBuildPreferences.hpp"
#include "Engine/3DAnimation/FbxUtills.hpp"


#if defined( ENGINE_FBX_ENABLED )
//-----------------------------------------------------------------------------------------------
namespace fbxsdk
{
	class FbxAnimStack;
}

//-----------------------------------------------------------------------------------------------
struct JointPose
{
public:
	std::string m_name;
	Vec3 m_position;
	Quaternion m_orientation;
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
	int m_frame = 0;
	int m_endFrame = 1;

public:
	Keyframe() = default;
	explicit Keyframe( std::vector<JointPose> const& jointPoses );
};


//-----------------------------------------------------------------------------------------------
struct AnimationClip
{
public:
	AnimationClip( std::string const& animName, Keyframes keyframes, int fps, int frameCount ); // Note: make this explicit later

	Keyframe GetKeyframeAtTime( double time );
	Keyframe GetKeyframeAtFrameNum( unsigned int frameNum );

	void SetAnimStack( FbxAnimStack* animStack );
	FbxAnimStack* GetAnimStack();

public:
	std::string m_name;
	Keyframes m_keyframes;
	unsigned int m_framesPerSecond;
	unsigned int m_frameCount;
	bool m_needsExporting = false;

private:
	FbxAnimStack* m_animStack = nullptr;
};

#endif