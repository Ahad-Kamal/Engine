#include "Engine/3DAnimation/Animation.hpp"

#if defined( ENGINE_FBX_ENABLED )


//-----------------------------------------------------------------------------------------------
JointPose::JointPose( std::string const& name, Vec3 const& position, Quaternion const& orientation, float scale /*= 1.f*/ )
	: m_name( name )
	, m_position( position )
	, m_orientation( orientation )
	, m_scale( scale )
{
}

//-----------------------------------------------------------------------------------------------
Mat44 JointPose::GetAsMatrix()
{
	Mat44 translationMatrix = Mat44::MakeTranslation3D( m_position );
	//Mat44 rotationMatrix = Mat44::MakeZRotationDegrees( m_orientation.m_yawDegrees ) * Mat44::MakeYRotationDegrees( m_orientation.m_pitchDegrees ) * Mat44::MakeXRotationDegrees( m_orientation.m_rollDegrees );
	Mat44 rotationMatrix = m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
	Mat44 scalingMatrix = Mat44::MakeUniformScale3D( m_scale );

	Mat44 matrix = translationMatrix * rotationMatrix * scalingMatrix;

	return matrix;
}


//-----------------------------------------------------------------------------------------------
Keyframe::Keyframe( std::vector<JointPose> const& jointPoses )
	: m_jointPoses( jointPoses )
{
}


//-----------------------------------------------------------------------------------------------
AnimationClip::AnimationClip( std::string const& animName, Keyframes keyframes, int fps, int frameCount )
	: m_name( animName )
	, m_keyframes( keyframes )
	, m_framesPerSecond( static_cast<unsigned int>( fps ) )
	, m_frameCount( static_cast<unsigned int>( frameCount ) )
{
}

//-----------------------------------------------------------------------------------------------
Keyframe AnimationClip::GetKeyframeAtTime( float time )
{
	float fpsFraction = 1.f / static_cast<float>( m_framesPerSecond );
	int numFramesIn = static_cast<int>( floorf( time / fpsFraction ) );

	if( numFramesIn >= m_keyframes.size() )
	{
		numFramesIn %= m_frameCount;
	}

	return m_keyframes[ numFramesIn ];
}

#endif