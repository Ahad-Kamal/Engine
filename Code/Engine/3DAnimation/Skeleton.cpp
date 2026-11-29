#include "Engine/3DAnimation/Skeleton.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"

#if defined( ENGINE_FBX_ENABLED )


//-----------------------------------------------------------------------------------------------
Skeleton::Skeleton( SkelList bones, std::string name, FbxScene* scene )
	: m_name( name )
{
	for( unsigned int boneIndex = 0; boneIndex < bones.size(); boneIndex++ )
	{
		FbxSkeleton* skeleton = bones[ boneIndex ];
		std::string boneName = skeleton->GetNode()->GetName();
		Bone* newBone = new Bone( skeleton, boneName, scene );
		m_boneList.push_back( newBone );
	}

	for( unsigned int parentIndex = 0; parentIndex < m_boneList.size(); parentIndex++ )
	{
		Bone*& parentBone = m_boneList[ parentIndex ];
		for( unsigned int childIndex = 0; childIndex < m_boneList.size(); childIndex++ )
		{
			Bone*& childBone = m_boneList[ childIndex ];
			if( parentBone != childBone && childBone->m_node->GetParent()->GetName() == parentBone->m_name )
			{
				childBone->m_parentBone = parentBone;
				parentBone->m_childBones.push_back( childBone );
			}
		}
	}

	// Debug get bone names
	Strings boneNames;
	for( unsigned int index = 0; index < m_boneList.size(); index++ )
	{
		boneNames.push_back( m_boneList[ index ]->m_name );
	}

	// Create Buffers
	m_vertexBuffer = g_engine->m_render->CreateVertexBuffer( static_cast<unsigned int>( 1 ), sizeof( Vertex ) );
	m_indexBuffer = g_engine->m_render->CreateIndexBuffer( static_cast<unsigned int>( 1 ) );
}

//-----------------------------------------------------------------------------------------------
Skeleton::Skeleton( BoneList bones, std::string name, Mat44 const& modelToWorld )
	: m_boneList( bones )
	, m_name( name )
	, m_modelToWorldTransform( modelToWorld )
{
	// Create Buffers
	m_vertexBuffer = g_engine->m_render->CreateVertexBuffer( static_cast<unsigned int>( 1 ), sizeof( Vertex ) );
	m_indexBuffer = g_engine->m_render->CreateIndexBuffer( static_cast<unsigned int>( 1 ) );
}

//-----------------------------------------------------------------------------------------------
Skeleton::~Skeleton()
{
	delete m_vertexBuffer;
	m_vertexBuffer = nullptr;

	delete m_indexBuffer;
	m_indexBuffer = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Skeleton::CreateJointsAndBones( float jointRadius, float boneRadius, int selectedIndex /*= -1*/, bool showIK /*= false*/ )
{
	m_vertices.clear();
	m_indices.clear();

	for( int boneIndex = 0; boneIndex < static_cast<int>( m_boneList.size() ); boneIndex++ )
	{
		Bone*& currentBone = m_boneList[ boneIndex ];

		Rgba8 color = Rgba8::LIGHT_GREY;
		bool isSelected = ( selectedIndex == boneIndex );
		if( isSelected )
		{
			color = Rgba8( 255, 175, 75 );
		}

		Vec3 jointPos = currentBone->m_globalTransform.GetTranslation3D();
		AddVertsForSphere( m_vertices, m_indices, jointPos, jointRadius, 8, 8, color );

		if( currentBone->m_parentBone )
		{
			AddVertsForBone( m_vertices, m_indices, currentBone->m_parentBone->m_globalTransform.GetTranslation3D(), jointPos, boneRadius, color );
		}

		if( isSelected && showIK )
		{
			AddVertsForSphere( m_vertices, m_indices, currentBone->m_ikTarget->m_position, jointRadius, 8, 8, Rgba8::YELLOW );
		}
	}
}

//-----------------------------------------------------------------------------------------------
void Skeleton::EvaluateBone( Bone* bone )
{
	if( bone->m_isRoot )
	{
		bone->m_globalTransform = bone->m_localTransform;
	}
	else
	{
		bone->m_globalTransform = bone->m_parentBone->m_globalTransform * bone->m_localTransform;
	}

	for( unsigned int childIndex = 0; childIndex < bone->m_childBones.size(); childIndex++ )
	{
		EvaluateBone( bone->m_childBones[ childIndex ] );
	}
}

//-----------------------------------------------------------------------------------------------
void Skeleton::EvaluateBones()
{
	Bone* rootBone = nullptr;
	for( unsigned int boneIndex = 0; boneIndex < m_boneList.size(); boneIndex++ )
	{
		if( m_boneList[ boneIndex ]->m_isRoot )
		{
			rootBone = m_boneList[ boneIndex ];
		}
	}

	if( rootBone )
	{
		EvaluateBone( rootBone );
	}
}

//-----------------------------------------------------------------------------------------------
void Skeleton::SetToBindPose()
{
	for( Bone* bone : m_boneList )
	{
		bone->m_localTransform = bone->m_bindPose;
	}

	for( Bone* bone : m_boneList )
	{
		if( bone->m_isRoot )
		{
			EvaluateBone( bone );
		}
	}
}

//-----------------------------------------------------------------------------------------------
void Skeleton::Render() const
{
	g_engine->m_render->BindDefaultTextureToAll();
	g_engine->m_render->RenderSetup( nullptr, BlendMode::OPAQUE, m_modelToWorldTransform );
	g_engine->m_render->DrawVertexArray( m_vertices, m_indices, m_vertexBuffer, m_indexBuffer );
}

//-----------------------------------------------------------------------------------------------
Bone* Skeleton::GetRootBone()
{
	for( int boneIndex = 0; boneIndex < m_boneList.size(); boneIndex++ )
	{
		if( m_boneList[ boneIndex ]->m_isRoot )
		{
			return m_boneList[ boneIndex ];
		}
	}

	return nullptr;
}

//-----------------------------------------------------------------------------------------------
Bone* Skeleton::GetBoneByName( std::string const& name )
{
	for( int boneIndex = 0; boneIndex < m_boneList.size(); boneIndex++ )
	{
		std::string boneName = m_boneList[ boneIndex ]->m_name;
		if( name == boneName )
		{
			return m_boneList[ boneIndex ];
		}
	}

	return nullptr;
}

//-----------------------------------------------------------------------------------------------
void Skeleton::SetAllIKTargetsToJoint()
{
	for( int boneIndex = 0; boneIndex < m_boneList.size(); boneIndex++ )
	{
		m_boneList[ boneIndex ]->m_ikTarget->SetTargetPosToJoint();
	}
}

//-----------------------------------------------------------------------------------------------
//--------------------------------------------Bone-----------------------------------------------
//-----------------------------------------------------------------------------------------------
Bone::Bone( FbxSkeleton* skeleton, std::string const& name, [[maybe_unused]] FbxScene* scene )
{
	m_isRoot = skeleton->IsSkeletonRoot();
	m_name = name;
	m_node = skeleton->GetNode();

	m_ikTarget = new IKTarget( true, this );

	//FbxEuler::EOrder rotationOrder;

	//m_node->GetRotationOrder(
	//	FbxNode::eSourcePivot,
	//	rotationOrder );
}

//-----------------------------------------------------------------------------------------------
Bone::Bone( std::string const& name, Mat44 const& inverseBindPose, bool isRoot /*= false */ )
	: m_name( name )
	, m_inverseBindPose( inverseBindPose )
	, m_isRoot( isRoot )
{
}

//-----------------------------------------------------------------------------------------------
float Bone::GetLengthToParent()
{
	if( !m_parentBone )
	{
		return 0.f;
	}

	Vec3 boneDisplacement = ( m_parentBone->m_globalTransform.GetTranslation3D() - m_globalTransform.GetTranslation3D() );
	float boneLength = boneDisplacement.GetLength();
	return boneLength;
}

//-----------------------------------------------------------------------------------------------
std::vector<float> Bone::GetLengthToChildren()
{
	std::vector<float> boneLengths;
	for( unsigned int childIndex = 0; childIndex < m_childBones.size(); childIndex++ )
	{
		Bone* childBone = m_childBones[ childIndex ];
		Vec3 boneDisplacement = ( m_globalTransform.GetTranslation3D() - childBone->m_globalTransform.GetTranslation3D() );
		float boneLength = boneDisplacement.GetLength();
		boneLengths.push_back( boneLength );
	}

	return boneLengths;
}

//-----------------------------------------------------------------------------------------------
Vec3 Bone::GetLocalPosition() const
{
	return m_localTransform.GetTranslation3D();
}

//-----------------------------------------------------------------------------------------------
Quaternion Bone::GetLocalRotation() const
{
	return m_localTransform.GetQuaternion();
}

//-----------------------------------------------------------------------------------------------
float Bone::GetLocalScale() const
{
	return m_localTransform.GetUniformScale();
}

//-----------------------------------------------------------------------------------------------
FbxNode* Bone::GetNode()
{
	return m_node;
}

//-----------------------------------------------------------------------------------------------
//------------------------------------------IKTarget---------------------------------------------
//-----------------------------------------------------------------------------------------------
IKTarget::IKTarget( bool isActive, Bone* targetBone, Vec3 position /*= Vec3()*/, int chainLength /*= 1 */ )
	: m_isActive( isActive )
	, m_targetBone( targetBone )
	, m_position( position )
	, m_chainLength( chainLength )
{
}

//-----------------------------------------------------------------------------------------------
void IKTarget::Solve( Skeleton* skeleton )
{
	if( !m_targetBone )
	{
		return;
	}

	BoneList bones;
	int chainLength = m_chainLength;
	int maxChainLength = GetChainLengthToRoot( m_targetBone );

	if( chainLength == 0 || chainLength > maxChainLength )
	{
		chainLength = maxChainLength;
	}

	bones.push_back( m_targetBone );
	Bone* parentBone = m_targetBone->m_parentBone;
	for( int i = 1; i < chainLength; i++ )
	{
		if( !parentBone )
		{
			break;
		}

		bones.push_back( parentBone );

		parentBone = parentBone->m_parentBone; 
	}

	if( bones.size() > 1 )
	{
		std::vector<Mat44> globalTransforms;
		std::vector<EulerAngles> constraints;
		std::vector<EulerAngles> jointFwds;

		std::reverse( bones.begin(), bones.end() );
		for( Bone* bone : bones )
		{
			globalTransforms.push_back( bone->m_globalTransform );
			constraints.push_back( bone->m_ikTarget->m_boneConstraints );
			jointFwds.push_back( bone->m_ikTarget->m_storedFwd );
		}

		SolveFABRIKWithConstraints( globalTransforms, m_position, constraints, jointFwds );

		for( unsigned int boneIndex = 0; boneIndex < bones.size(); boneIndex++ )
		{
			Bone* bone = bones[ boneIndex ];

			if( bone->m_parentBone )
			{
				bone->m_localTransform = bone->m_parentBone->m_globalTransform.GetInverse() * globalTransforms[ boneIndex ];
			}
			else
			{
				bone->m_localTransform = globalTransforms[ boneIndex ];
			}

			bone->m_globalTransform = globalTransforms[ boneIndex ];
		}

		Bone* root = skeleton->GetRootBone();
		skeleton->EvaluateBone( root );
	}
	else if( bones.size() == 1 )
	{
		if( parentBone )
		{	
			Vec3 parentPosition = parentBone->m_globalTransform.GetTranslation3D();
			Mat44 lookAtMatrix = Mat44::MakeLookAtTransform( parentPosition, m_position );
			Vec3 fwdDirection = lookAtMatrix.GetIBasis3D().GetNormalized();

			fwdDirection = ClampYaw( fwdDirection, m_storedFwd, m_boneConstraints.m_yawDegrees );
			fwdDirection = ClampPitch( fwdDirection, m_storedFwd, m_boneConstraints.m_pitchDegrees );

			float boneLength = m_targetBone->GetLengthToParent();
			Vec3 newWorldPos = ( fwdDirection * boneLength ) + parentBone->m_globalTransform.GetTranslation3D(); 
			Vec3 newLocalPos = GetLocalTransformFromWorld( m_targetBone, newWorldPos ).GetTranslation3D();

			m_targetBone->m_localTransform.SetTranslation3D( newLocalPos );
		}
		else
		{
			m_targetBone->m_localTransform = GetLocalTransformFromWorld( m_targetBone, m_position );
		}

		skeleton->EvaluateBone( m_targetBone );
	}
}

//-----------------------------------------------------------------------------------------------
void IKTarget::SetTargetPosToJoint()
{
	m_position = m_targetBone->m_globalTransform.GetTranslation3D();

	Bone* parentBone = m_targetBone->m_parentBone;
	if( parentBone )
	{
		Vec3 fwdNormal = ( m_position - parentBone->m_globalTransform.GetTranslation3D() ).GetNormalized();
		Vec3 up = m_targetBone->m_globalTransform.GetKBasis3D();

		m_storedFwd = EulerAngles::MakeEulerFromForwardAndUp( fwdNormal, up );
	}
}

#endif