#include "Engine/3DAnimation/Model.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

#if defined( ENGINE_FBX_ENABLED )


//-----------------------------------------------------------------------------------------------
Model::Model( Mesh* mesh, Skeleton* skeleton, Animations animations )
	: m_mesh( mesh )
	, m_skeleton( skeleton )
	, m_animations( animations )
{
}

//-----------------------------------------------------------------------------------------------
Model::~Model()
{
	for( unsigned int animIndex = 0; animIndex < m_animations.size(); animIndex++ )
	{
		delete m_animations[ animIndex ];
		m_animations[ animIndex ] = nullptr;
	}

	delete m_mesh;
	m_mesh = nullptr;

	delete m_skeleton;
	m_skeleton = nullptr;
}

//-----------------------------------------------------------------------------------------------
std::string Model::GetModelName() const
{
	Strings filePathNames = SplitStringOnDelimiter( m_mesh->m_name, '/' );
	std::string fileName = filePathNames[ filePathNames.size() - 1 ];
	return fileName;
}

//-----------------------------------------------------------------------------------------------
std::string Model::GetFilePath() const
{
	return m_filePath;
}

//-----------------------------------------------------------------------------------------------
void Model::EvaluateAnimAtTime( double time )
{
	if( !m_currentAnimation )
	{
		return;
	}

	Keyframe keyframe = m_currentAnimation->GetKeyframeAtTime( static_cast<double>( time ) );

	// Get local pose for each bone
	for( unsigned int boneIndex = 0; boneIndex < m_skeleton->m_boneList.size(); boneIndex++ )
	{
		JointPose currentPose = keyframe.m_jointPoses[ boneIndex ];
		m_skeleton->m_boneList[ boneIndex ]->m_localTransform = currentPose.GetAsMatrix();
	}

	// Evaluate each bone transform
	for( unsigned int boneIndex = 0; boneIndex < m_skeleton->m_boneList.size(); boneIndex++ )
	{
		if( m_skeleton->m_boneList[ boneIndex ]->m_isRoot )
		{
			m_skeleton->EvaluateBone( m_skeleton->m_boneList[ boneIndex ] );
		}
	}
}

//-----------------------------------------------------------------------------------------------
void Model::EvaluateAnimAtFrameNum( unsigned int frameNum )
{
	Keyframe keyframe = m_currentAnimation->GetKeyframeAtFrameNum( frameNum );

	// Get local pose for each bone
	for( unsigned int boneIndex = 0; boneIndex < m_skeleton->m_boneList.size(); boneIndex++ )
	{
		JointPose currentPose = keyframe.m_jointPoses[ boneIndex ];
		m_skeleton->m_boneList[ boneIndex ]->m_localTransform = currentPose.GetAsMatrix();
	}

	// Evaluate each bone transform
	for( unsigned int boneIndex = 0; boneIndex < m_skeleton->m_boneList.size(); boneIndex++ )
	{
		if( m_skeleton->m_boneList[ boneIndex ]->m_isRoot )
		{
			m_skeleton->EvaluateBone( m_skeleton->m_boneList[ boneIndex ] );
		}
	}
}

//-----------------------------------------------------------------------------------------------
void Model::SetAnimationByName( std::string const& name )
{
	for( unsigned int animIndex = 0; animIndex < m_animations.size(); animIndex++ )
	{
		if( m_animations[ animIndex ]->m_name == name )
		{
			m_currentAnimation = m_animations[ animIndex ];
			m_animationIndex = animIndex;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void Model::SetAnimationByIndex( unsigned int index )
{
	m_currentAnimation = m_animations[ index ];
	m_animationIndex = index;
}

//-----------------------------------------------------------------------------------------------
int Model::SwitchAnimation( int animToSwitchTo )
{
	if( animToSwitchTo < 0 )
	{
		m_animationIndex = static_cast<unsigned int>( m_animations.size() - 1 );
		m_currentAnimation = m_animations[ m_animationIndex ];
	}
	else if( animToSwitchTo >= m_animations.size() )
	{
		m_animationIndex = 0;
		m_currentAnimation = m_animations[ 0 ];
	}
	else
	{
		m_animationIndex = static_cast<unsigned int>( animToSwitchTo );
		m_currentAnimation = m_animations[ m_animationIndex ];
	}

	return m_animationIndex;
}

//-----------------------------------------------------------------------------------------------
AnimationClip* Model::GetAnimationByName( std::string const& name )
{
	for( unsigned int animIndex = 0; animIndex < m_animations.size(); animIndex++ )
	{
		if( m_animations[ animIndex ]->m_name == name )
		{
			return m_animations[ animIndex ];
		}
	}

	ERROR_AND_DIE( "Error: Animation does not exist" );
}

//-----------------------------------------------------------------------------------------------
std::string Model::GetCurrentAnimationName()
{
	if( !m_currentAnimation )
	{
		return "";
	}

	return m_currentAnimation->m_name;
}

//-----------------------------------------------------------------------------------------------
double Model::GetCurrentAnimPeriod() const
{
	return ( static_cast<double>( m_currentAnimation->m_frameCount ) / static_cast<double>( m_currentAnimation->m_framesPerSecond ) );
}

#endif