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
void Skeleton::CreateJointsAndBones( float jointRadius, float boneRadius, int selectedIndex /*= -1*/ )
{
	m_vertices.clear();
	m_indices.clear();


	for( int boneIndex = 0; boneIndex < static_cast<int>( m_boneList.size() ); boneIndex++ )
	{
		Rgba8 color = Rgba8::WHITE;
		if( selectedIndex == boneIndex )
		{
			color = Rgba8( 255, 175, 75 );
		}

		Vec3 jointPos = m_boneList[ boneIndex ]->m_globalTransform.GetTranslation3D();
		AddVertsForSphere( m_vertices, m_indices, jointPos, jointRadius, 8, 8, color );

		if( m_boneList[ boneIndex ]->m_parentBone )
		{
			//AddVertsForCylinder3D( m_vertices, m_indices, jointPos, m_boneList[ boneIndex ]->m_parentBone->m_globalTransform.GetTranslation3D(), boneRadius, 16 );
			AddVertsForBone( m_vertices, m_indices, m_boneList[ boneIndex ]->m_parentBone->m_globalTransform.GetTranslation3D(), jointPos, boneRadius, color );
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
//--------------------------------------------Bone-----------------------------------------------
//-----------------------------------------------------------------------------------------------
Bone::Bone( FbxSkeleton* skeleton, std::string const& name, [[maybe_unused]] FbxScene* scene )
{
	m_isRoot = skeleton->IsSkeletonRoot();
	m_name = name;
	m_node = skeleton->GetNode();
}

//-----------------------------------------------------------------------------------------------
Bone::Bone( std::string const& name, Mat44 const& inverseBindPose, bool isRoot /*= false */ )
	: m_name( name )
	, m_inverseBindPose( inverseBindPose )
	, m_isRoot( isRoot )
{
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
void IKTarget::Solve()
{
	if( !m_targetBone )
	{
		return;
	}

	std::vector<Mat44*> boneMatrices;
	int chainLength = m_chainLength;
	if( chainLength == 0 )
	{
		chainLength = GetChainLengthToRoot( m_targetBone );
	}

	boneMatrices.push_back( &m_targetBone->m_localTransform );
	Bone* parentBone = m_targetBone->m_parentBone;
	for( int i = 1; i < chainLength; i++ )
	{
		if( !parentBone )
		{
			break;
		}

		boneMatrices.push_back( &parentBone->m_localTransform );
		parentBone = parentBone->m_parentBone; 
	}

	SolveFABRIK( boneMatrices, m_position );
}

#endif