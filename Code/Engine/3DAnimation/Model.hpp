#pragma once
#include "Game/Framework/EngineBuildPreferences.hpp"
#include "Engine/3DAnimation/FbxUtills.hpp"
#include "Engine/3DAnimation/Mesh.hpp"
#include "Engine/3DAnimation/Skeleton.hpp"
#include "Engine/3DAnimation/Animation.hpp"

#if defined( ENGINE_FBX_ENABLED )


//-----------------------------------------------------------------------------------------------
class Model
{
public:
	Model() = default;
	Model( Mesh* mesh, Skeleton* skeleton, Animations animations );
	~Model();

	std::string GetModelName() const;

	void EvaluateAnimAtTime( double time );
	void EvaluateAnimAtFrameNum( unsigned int frameNum );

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

#endif