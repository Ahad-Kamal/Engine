#pragma once
#include "Game/Framework/EngineBuildPreferences.hpp"
#include "Engine/3DAnimation/FbxUtills.hpp"

#if defined( ENGINE_FBX_ENABLED )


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

#endif