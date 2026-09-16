#include "Engine/Core/FbxUtills.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Engine/Math/Vec3.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
#include "../Math/MathUtils.hpp"

#if defined( ENGINE_FBX_ENABLED )

// Classes and Structs
//-----------------------------------------------------------------------------------------------
//--------------------------------------------Mesh-----------------------------------------------
//-----------------------------------------------------------------------------------------------
Mesh::Mesh( FbxMesh* mesh, std::string name )
	: m_name( name )
{
	// Control Points = Vertices
	int numControlPoints = mesh->GetControlPointsCount();
	m_vertices.reserve( numControlPoints );

	// Get Material
	//m_texture = GetMeshDiffuseMaterial( mesh );

	FbxStringList fbxStrings;
	mesh->GetUVSetNames( fbxStrings );
	Strings uvNames = CovertFbxStringListToStrings( fbxStrings );
	std::string uvName = uvNames[ 0 ];

	// Get Positions
	FbxVector4* controlPoints = mesh->GetControlPoints();
	std::vector<Vec3> positions;
	positions.reserve( mesh->GetControlPointsCount() );
	for( int controlPointIndex = 0; controlPointIndex < numControlPoints; controlPointIndex++ )
	{
		FbxVector4 controlPoint = controlPoints[ controlPointIndex ];
		Vec3 pos = ConvertFbxVector4ToVec3( controlPoint );

		positions.push_back( pos );
	}

	// Polygon Vertexes = Indices
	int numPolygonVertexes = mesh->GetPolygonVertexCount();
	// Likely not enough if the model uses quads, but this should be exact if the model is only made up of tris
	m_indices.reserve( numPolygonVertexes );

	// Number of polygons
	int numPolygons = mesh->GetPolygonCount();

	// Get the Bone Indices and Weights for each control point
	FbxSkin* skin = static_cast<FbxSkin*>( mesh->GetDeformer( 0, FbxDeformer::eSkin ) );
	BoneIndexWeightMap controlPointWeights = GetBoneIndexAndWeights( skin );

	for( int polygonIndex = 0; polygonIndex < numPolygons; polygonIndex++ )
	{
		// Number of verts in a polygon, typically 3 or 4
		int polygonSize = mesh->GetPolygonSize( polygonIndex );
		if( polygonSize == 3 )
		{
			std::vector<int> polygonIndices;
			polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 0 ) );
			polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 1 ) );
			polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 2 ) );

			int lastIndex = static_cast<int>( m_vertices.size() );
			std::vector<Vec2> uvs = GetUVsFromPolygonVertex( mesh, uvName, polygonIndices, polygonIndex );
			std::vector<Vec3> normals = GetNormalsFromPolygonVertex( mesh, polygonIndices, polygonIndex );

			std::vector<BoneIW> boneIW1 = controlPointWeights.at( polygonIndices[ 0 ] );
			std::vector<BoneIW> boneIW2 = controlPointWeights.at( polygonIndices[ 1 ] );
			std::vector<BoneIW> boneIW3 = controlPointWeights.at( polygonIndices[ 2 ] );

			SkinnedVertex vert1, vert2, vert3;

			vert1 = SkinnedVertex( positions[ polygonIndices[ 0 ] ], Rgba8(), uvs[ 0 ],
				boneIW1[ 0 ].m_index, boneIW1[ 1 ].m_index, boneIW1[ 2 ].m_index, boneIW1[ 3 ].m_index,
				boneIW1[ 0 ].m_weight, boneIW1[ 1 ].m_weight, boneIW1[ 2 ].m_weight,
				Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 0 ] );

			vert2 = SkinnedVertex( positions[ polygonIndices[ 1 ] ], Rgba8(), uvs[ 1 ],
				boneIW2[ 0 ].m_index, boneIW2[ 1 ].m_index, boneIW2[ 2 ].m_index, boneIW2[ 3 ].m_index,
				boneIW2[ 0 ].m_weight, boneIW2[ 1 ].m_weight, boneIW2[ 2 ].m_weight,
				Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 1 ] );

			vert3 = SkinnedVertex( positions[ polygonIndices[ 2 ] ], Rgba8(), uvs[ 2 ],
				boneIW3[ 0 ].m_index, boneIW3[ 1 ].m_index, boneIW3[ 2 ].m_index, boneIW3[ 3 ].m_index,
				boneIW3[ 0 ].m_weight, boneIW3[ 1 ].m_weight, boneIW3[ 2 ].m_weight,
				Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 2 ] );

			m_vertices.push_back( vert1 );
			m_vertices.push_back( vert2 );
			m_vertices.push_back( vert3 );

			m_indices.push_back( lastIndex + 0 );
			m_indices.push_back( lastIndex + 1 );
			m_indices.push_back( lastIndex + 2 );
		}
		else if( polygonSize == 4 )
		{
			std::vector<int> polygonIndices;
			polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 0 ) );
			polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 1 ) );
			polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 2 ) );
			polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 3 ) );

			int lastIndex = static_cast<int>( m_vertices.size() );
			std::vector<Vec2> uvs = GetUVsFromPolygonVertex( mesh, uvName, polygonIndices, polygonIndex );
			std::vector<Vec3> normals = GetNormalsFromPolygonVertex( mesh, polygonIndices, polygonIndex );

			std::vector<BoneIW> boneIW1 = controlPointWeights.at( polygonIndices[ 0 ] );
			std::vector<BoneIW> boneIW2 = controlPointWeights.at( polygonIndices[ 1 ] );
			std::vector<BoneIW> boneIW3 = controlPointWeights.at( polygonIndices[ 2 ] );
			std::vector<BoneIW> boneIW4 = controlPointWeights.at( polygonIndices[ 3 ] );

			SkinnedVertex vert1, vert2, vert3, vert4;

			vert1 = SkinnedVertex( positions[ polygonIndices[ 0 ] ], Rgba8(), uvs[ 0 ],
				boneIW1[ 0 ].m_index, boneIW1[ 1 ].m_index, boneIW1[ 2 ].m_index, boneIW1[ 3 ].m_index,
				boneIW1[ 0 ].m_weight, boneIW1[ 1 ].m_weight, boneIW1[ 2 ].m_weight,
				Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 0 ] );

			vert2 = SkinnedVertex( positions[ polygonIndices[ 1 ] ], Rgba8(), uvs[ 1 ],
				boneIW2[ 0 ].m_index, boneIW2[ 1 ].m_index, boneIW2[ 2 ].m_index, boneIW2[ 3 ].m_index,
				boneIW2[ 0 ].m_weight, boneIW2[ 1 ].m_weight, boneIW2[ 2 ].m_weight,
				Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 1 ] );

			vert3 = SkinnedVertex( positions[ polygonIndices[ 2 ] ], Rgba8(), uvs[ 2 ],
				boneIW3[ 0 ].m_index, boneIW3[ 1 ].m_index, boneIW3[ 2 ].m_index, boneIW3[ 3 ].m_index,
				boneIW3[ 0 ].m_weight, boneIW3[ 1 ].m_weight, boneIW3[ 2 ].m_weight,
				Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 2 ] );

			vert4 = SkinnedVertex( positions[ polygonIndices[ 3 ] ], Rgba8(), uvs[ 3 ],
				boneIW4[ 0 ].m_index, boneIW4[ 1 ].m_index, boneIW4[ 2 ].m_index, boneIW4[ 3 ].m_index,
				boneIW4[ 0 ].m_weight, boneIW4[ 1 ].m_weight, boneIW4[ 2 ].m_weight,
				Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 3 ] );

			m_vertices.push_back( vert1 );
			m_vertices.push_back( vert2 );
			m_vertices.push_back( vert3 );

			m_vertices.push_back( vert1 );
			m_vertices.push_back( vert3 );
			m_vertices.push_back( vert4 );

			m_indices.push_back( lastIndex + 0 );
			m_indices.push_back( lastIndex + 1 );
			m_indices.push_back( lastIndex + 2 );

			m_indices.push_back( lastIndex + 3 );
			m_indices.push_back( lastIndex + 4 );
			m_indices.push_back( lastIndex + 5 );
		}
		else
		{
			ERROR_AND_DIE( "FbxModel error: Polygon of size greater than 4 detected. We only support polygons of size 3 or 4" );
		}
	}

	//m_indices.clear();
	//Indexify( m_vertices, m_indices );
	//GenerateTangentsFromUVs( m_vertices, m_indices );

	// Create Buffers
	m_vertexBuffer = g_engine->m_render->CreateVertexBuffer( static_cast<unsigned int>( m_vertices.size() ), sizeof( SkinnedVertex ) );
	m_indexBuffer = g_engine->m_render->CreateIndexBuffer( static_cast<unsigned int>( m_indices.size() ) );

	CreateWireframeVerts();
}

//-----------------------------------------------------------------------------------------------
Mesh::Mesh( VertexList const& vertices, IndexList const& indices, std::string name, Mat44 const& modelToWorld, std::string const& texturePath /*= "null"*/  )
	: m_indices( indices )
	, m_name( name )
	, m_modelToWorldTransform( modelToWorld )
{
	for( unsigned int vertexIndex = 0; vertexIndex < vertices.size(); vertexIndex++ )
	{
		m_vertices.push_back( vertices[ vertexIndex ] );
	}

	// Create Buffers
	m_vertexBuffer = g_engine->m_render->CreateVertexBuffer( static_cast<unsigned int>( vertices.size() ), sizeof( SkinnedVertex ) );
	m_indexBuffer = g_engine->m_render->CreateIndexBuffer( static_cast<unsigned int>( m_indices.size() ) );

	CreateWireframeVerts();

	if( texturePath != "" )
	{
		m_texture = g_engine->m_render->CreateOrGetTextureFromFile( texturePath.c_str() );
	}
}

//-----------------------------------------------------------------------------------------------
Mesh::Mesh( SkinVertexList const& vertices, IndexList const& indices, std::string name, Mat44 const& modelToWorld, std::string const& texturePath /*= "null"*/  )
	: m_vertices( vertices )
	, m_indices( indices )
	, m_name( name )
	, m_modelToWorldTransform( modelToWorld )
{
	// Create Buffers
	m_vertexBuffer = g_engine->m_render->CreateVertexBuffer( static_cast<unsigned int>( vertices.size() ), sizeof( SkinnedVertex ) );
	m_indexBuffer = g_engine->m_render->CreateIndexBuffer( static_cast<unsigned int>( m_indices.size() ) );

	CreateWireframeVerts();

	if( texturePath != "" )
	{
		m_texture = g_engine->m_render->CreateOrGetTextureFromFile( texturePath.c_str() );
	}
}

//-----------------------------------------------------------------------------------------------
Mesh::Mesh( [[maybe_unused]] MeshList meshes, [[maybe_unused]] std::string name )
{

}

//-----------------------------------------------------------------------------------------------
Mesh::~Mesh()
{
	delete m_wireframeVertBuffer;
	m_wireframeVertBuffer = nullptr;

	delete m_wireframeIndexBuffer;
	m_wireframeIndexBuffer = nullptr;

	delete m_vertexBuffer;
	m_vertexBuffer = nullptr;

	delete m_indexBuffer;
	m_indexBuffer = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Mesh::CreateWireframeVerts()
{
	m_wireframeVerts = m_vertices;
	m_wireframeIndices = m_indices;

	for( unsigned int vertIndex = 0; vertIndex < m_wireframeVerts.size(); vertIndex++ )
	{
		m_wireframeVerts[ vertIndex ].m_color = Rgba8::CYAN;
		/*AddVertsForSkinnedSphere( m_wireframeVerts, m_wireframeIndices, m_vertices[ vertIndex ].m_position, 0.05f,
			m_vertices[ vertIndex ].m_jointIndices, m_vertices[ vertIndex ].m_jointWeights, 4, 2 );*/
	}

	// Note: If I need a performance boost later, I should try implementing a version of this that doesn't create repeat cylinders
	/*for( unsigned int triIndex = 0; triIndex < m_indices.size(); triIndex += 3 )
	{
		SkinnedVertex vert1 = m_vertices[ m_indices[ triIndex ] ];
		SkinnedVertex vert2 = m_vertices[ m_indices[ triIndex + 1 ] ];
		SkinnedVertex vert3 = m_vertices[ m_indices[ triIndex + 2 ] ];

		AddVertsForSkinnedCylinder3D( m_wireframeVerts, m_wireframeIndices, vert1.m_position, vert2.m_position, 0.02f,
			vert1.m_jointIndices, vert1.m_jointWeights, vert2.m_jointIndices, vert2.m_jointWeights, 2 );
		AddVertsForSkinnedCylinder3D( m_wireframeVerts, m_wireframeIndices, vert2.m_position, vert3.m_position, 0.02f,
			vert2.m_jointIndices, vert2.m_jointWeights, vert3.m_jointIndices, vert3.m_jointWeights, 2 );
		AddVertsForSkinnedCylinder3D( m_wireframeVerts, m_wireframeIndices, vert3.m_position, vert1.m_position, 0.02f,
			vert3.m_jointIndices, vert3.m_jointWeights, vert1.m_jointIndices, vert1.m_jointWeights, 2 );
	}*/

	m_wireframeVertBuffer = g_engine->m_render->CreateVertexBuffer( static_cast<unsigned int>( m_wireframeVerts.size() ), sizeof( SkinnedVertex ) );
	m_wireframeIndexBuffer = g_engine->m_render->CreateIndexBuffer( static_cast<unsigned int>( m_wireframeIndices.size() ) );
}

//-----------------------------------------------------------------------------------------------
void Mesh::Render() const
{
	if( !this )
	{
		return;
	}
	g_engine->m_render->RenderSetup( m_texture, BlendMode::ALPHA, m_modelToWorldTransform );
	g_engine->m_render->DrawVertexArray( m_vertices, m_indices, m_vertexBuffer, m_indexBuffer );
}

//-----------------------------------------------------------------------------------------------
void Mesh::RenderWireframe() const
{
	g_engine->m_render->RenderSetup( nullptr, BlendMode::OPAQUE, m_modelToWorldTransform );
	g_engine->m_render->ChangeDepthMode( DepthMode::READ_ONLY_LESS_EQUAL );

	g_engine->m_render->DrawVertexArrayTopology( m_wireframeVerts, m_wireframeIndices, m_wireframeVertBuffer, m_wireframeIndexBuffer, TopologyMode::POINT_LIST );
	g_engine->m_render->ChangeDepthMode( DepthMode::READ_WRITE_LESS_EQUAL );
}

//-----------------------------------------------------------------------------------------------
Texture* Mesh::GetTexture()
{
	return m_texture;
}

//-----------------------------------------------------------------------------------------------
void Mesh::SetTexture( std::string textureFilePath )
{
	Texture* texture = g_engine->m_render->CreateOrGetTextureFromFile( textureFilePath.c_str() );
	m_texture = texture;
}

//-----------------------------------------------------------------------------------------------
//------------------------------------------Skeleton---------------------------------------------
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
void Skeleton::CreateJointsAndBones( float jointRadius, float boneRadius )
{
	m_vertices.clear();
	m_indices.clear();

	for( unsigned int boneIndex = 0; boneIndex < m_boneList.size(); boneIndex++ )
	{
		Vec3 jointPos = m_boneList[ boneIndex ]->m_globalTransform.GetTranslation3D();
		AddVertsForSphere( m_vertices, m_indices, jointPos, jointRadius, 8, 8 );

		if( m_boneList[ boneIndex ]->m_parentBone )
		{
			//AddVertsForCylinder3D( m_vertices, m_indices, jointPos, m_boneList[ boneIndex ]->m_parentBone->m_globalTransform.GetTranslation3D(), boneRadius, 16 );
			AddVertsForBone( m_vertices, m_indices, m_boneList[ boneIndex ]->m_parentBone->m_globalTransform.GetTranslation3D(), jointPos, boneRadius );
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
	//m_globalTransform = ConvertFbxAMatrixToMat44( skeleton->GetNode()->EvaluateGlobalTransform() );
	//m_localTransform = ConvertFbxAMatrixToMat44( skeleton->GetNode()->EvaluateLocalTransform() );

	m_isRoot = skeleton->IsSkeletonRoot();
	m_name = name;
	m_node = skeleton->GetNode();
	//m_bindPose = ConvertFbxAMatrixToMat44( m_node->EvaluateLocalTransform() );
	//m_localTransform = m_bindPose;
}

//-----------------------------------------------------------------------------------------------
Bone::Bone( std::string const& name, Mat44 const& inverseBindPose, bool isRoot /*= false */ )
	: m_name( name )
	, m_inverseBindPose( inverseBindPose )
	, m_isRoot( isRoot )
{	
}

//-----------------------------------------------------------------------------------------------
//------------------------------------------JointPose--------------------------------------------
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
//------------------------------------------Keyframe---------------------------------------------
//-----------------------------------------------------------------------------------------------
Keyframe::Keyframe( std::vector<JointPose> const& jointPoses )
	: m_jointPoses( jointPoses )
{
}

//-----------------------------------------------------------------------------------------------
//----------------------------------------AnimationClip------------------------------------------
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

//-----------------------------------------------------------------------------------------------
//--------------------------------------------Model----------------------------------------------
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
void Model::EvaluateAnimAtTime( double time )
{
	if( !m_currentAnimation )
	{
		return;
	}

	Keyframe keyframe = m_currentAnimation->GetKeyframeAtTime( static_cast<float>( time ) );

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
void Model::SwitchAnimation( int animToSwitchTo )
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
	return static_cast<double>( m_currentAnimation->m_frameCount / m_currentAnimation->m_framesPerSecond );
}

//-----------------------------------------------------------------------------------------------
//------------------------------------------AnimStack--------------------------------------------
//-----------------------------------------------------------------------------------------------
AnimStack::AnimStack( FbxAnimStack* stack )
	: m_stack( stack )
{
	m_name = stack->GetName();

	int numLayers = stack->GetMemberCount<FbxAnimLayer>();
	for( int layerIndex = 0; layerIndex < numLayers; layerIndex++ )
	{
		FbxAnimLayer* layer = stack->GetMember<FbxAnimLayer>( layerIndex );
		AnimLayer* animLayer = new AnimLayer( layer );
		m_layers.push_back( animLayer );
	}
}


//-----------------------------------------------------------------------------------------------
//------------------------------------------AnimLayer--------------------------------------------
//-----------------------------------------------------------------------------------------------
AnimLayer::AnimLayer( FbxAnimLayer* layer )
	: m_layer( layer )
{
	m_name = layer->GetName();
}



// Helper functions
//-----------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
void InitializeFbxManager( FbxManager*& fbxManager )
{
	if( fbxManager != nullptr)
	{
		fbxManager->Destroy();
		fbxManager = nullptr;
	}
	fbxManager = FbxManager::Create();

	FbxIOSettings* fbxIOSettings = FbxIOSettings::Create( fbxManager, IOSROOT );
	fbxManager->SetIOSettings( fbxIOSettings );
}

//-----------------------------------------------------------------------------------------------
FbxString GetAttributeTypeName( FbxNodeAttribute::EType type )
{
	switch( type )
	{
		case FbxNodeAttribute::eUnknown: return "unidentified";
		case FbxNodeAttribute::eNull: return "null";
		case FbxNodeAttribute::eMarker: return "marker";
		case FbxNodeAttribute::eSkeleton: return "skeleton";
		case FbxNodeAttribute::eMesh: return "mesh";
		case FbxNodeAttribute::eNurbs: return "nurbs";
		case FbxNodeAttribute::ePatch: return "patch";
		case FbxNodeAttribute::eCamera: return "camera";
		case FbxNodeAttribute::eCameraStereo: return "stereo";
		case FbxNodeAttribute::eCameraSwitcher: return "camera switcher";
		case FbxNodeAttribute::eLight: return "light";
		case FbxNodeAttribute::eOpticalReference: return "optical reference";
		case FbxNodeAttribute::eOpticalMarker: return "marker";
		case FbxNodeAttribute::eNurbsCurve: return "nurbs curve";
		case FbxNodeAttribute::eTrimNurbsSurface: return "trim nurbs surface";
		case FbxNodeAttribute::eBoundary: return "boundary";
		case FbxNodeAttribute::eNurbsSurface: return "nurbs surface";
		case FbxNodeAttribute::eShape: return "shape";
		case FbxNodeAttribute::eLODGroup: return "lodgroup";
		case FbxNodeAttribute::eSubDiv: return "subdiv";
		default: return "unknown";
	}
}

//-----------------------------------------------------------------------------------------------
int numTabs = 0;
std::ofstream g_textFile;

//-----------------------------------------------------------------------------------------------
void PrintTabs()
{
	for( int i = 0; i < numTabs; i++ )
	{
		g_textFile << "\t";
	}
}

//-----------------------------------------------------------------------------------------------
void PrintAttribute( FbxNodeAttribute* attribute )
{
	if( !attribute )
	{
		return;
	}

	FbxString typeName = GetAttributeTypeName( attribute->GetAttributeType() );
	FbxString attrName = attribute->GetName();
	PrintTabs();

	std::string attributeInto = Stringf( "<attribute type='%s' name='%s'/>\n", typeName.Buffer(), attrName.Buffer() );
	g_textFile << attributeInto;
}

//-----------------------------------------------------------------------------------------------
void PrintNode( FbxNode* node )
{
	PrintTabs();

	std::string nodeName = node->GetName();
	FbxDouble3 translation = node->LclTranslation;
	FbxDouble3 rotation = node->LclRotation;
	FbxDouble3 scaling = node->LclScaling;

	std::string transformString = Stringf( "<node name='%s' translation='(%f, %f, %f)' rotation='(%f, %f, %f)' scaling='(%f, %f, %f)'>\n",
		nodeName.c_str(),
		translation[ 0 ], translation[ 1 ], translation[ 2 ],
		rotation[ 0 ], rotation[ 1 ], rotation[ 2 ],
		scaling[ 0 ], scaling[ 1 ], scaling[ 2 ]
	);
	g_textFile << transformString;
	numTabs++;

	for( int attributeIndex = 0; attributeIndex < node->GetNodeAttributeCount(); attributeIndex++ )
	{
		PrintAttribute( node->GetNodeAttributeByIndex( attributeIndex ) );
	}

	for( int childNodeIndex = 0; childNodeIndex < node->GetChildCount(); childNodeIndex++ )
	{
		PrintNode( node->GetChild( childNodeIndex ) );
	}

	numTabs--;
	PrintTabs();
	g_textFile << "</node>\n";
}

//-----------------------------------------------------------------------------------------------
void PrintFbxHierarchyToFile( std::string fbxFileName, std::string outputFile )
{
	FbxScene* scene = g_engine->m_render->CreateOrGetFbxScene( fbxFileName.c_str() );

	g_textFile.open( outputFile, std::ios::out | std::ios::trunc );
	if( !g_textFile.is_open() )
	{
	ERROR_AND_DIE( "Error opening text file" );
	}

	FbxNode* rootNode = scene->GetRootNode();
	int childCount = rootNode->GetChildCount();
	//FbxMesh* mesh = nullptr;
	for( int nodeIndex = 0; nodeIndex < childCount; nodeIndex++ )
	{
		FbxNode* childNode = rootNode->GetChild( nodeIndex );
		PrintNode( childNode );
	}

	g_textFile.close();
}

//-----------------------------------------------------------------------------------------------
void ConvertASCIIFileToBinary( const char* asciiFilePath )
{
	FbxScene* scene = g_engine->m_render->CreateOrGetFbxScene( asciiFilePath );
	
	FbxManager* fbxManager = g_engine->m_render->GetFbxManager();
	FbxExporter* fbxExporter = FbxExporter::Create( fbxManager, "" );

	int fileFormat = fbxManager->GetIOPluginRegistry()->GetNativeWriterFormat();
	if( !( fbxExporter->Initialize( asciiFilePath, fileFormat, fbxManager->GetIOSettings() ) ) )
	{
		ERROR_AND_DIE( Stringf( "Error exporting ascii fbx file to binary: %s", fbxExporter->GetStatus().GetErrorString() ) );
	}

	fbxExporter->Export( scene );
	fbxExporter->Destroy();
}

//-----------------------------------------------------------------------------------------------
void ConvertBinaryFileToASCII( const char* binaryFilePath )
{
 	FbxScene* scene = g_engine->m_render->CreateOrGetFbxScene( binaryFilePath );

	FbxManager* fbxManager = g_engine->m_render->GetFbxManager();
	FbxExporter* fbxExporter = FbxExporter::Create( fbxManager, "" );

	FbxIOPluginRegistry* registry = fbxManager->GetIOPluginRegistry();
	int writerFormatCount = registry->GetWriterFormatCount();
	int fileFormat = -1;
	for( int i = 0; i < writerFormatCount; ++i )
	{
		std::string format = registry->GetWriterFormatDescription( i );
		if( format == "FBX ascii (*.fbx)" )
		{
			fileFormat = i;
			break;
		}
	}

	if( !( fbxExporter->Initialize( binaryFilePath, fileFormat, fbxManager->GetIOSettings() ) ) )
	{
		ERROR_AND_DIE( Stringf( "Error exporting binary fbx file to ascii: %s", fbxExporter->GetStatus().GetErrorString() ) );
	}

	fbxExporter->Export( scene );
	fbxExporter->Destroy();
}

//-----------------------------------------------------------------------------------------------
Model* ImportModelDataFromFile( std::string const& inputFilePath )
{
	Strings inputString = SplitStringOnDelimiter( inputFilePath, '.' );
	if( inputString.size() < 2 )
	{
		ERROR_AND_DIE( "Import model error: File is not of type '.model' " );
	}
	if( inputString[ 1 ] != "model" )
	{
		ERROR_AND_DIE( "Import model error: File is not of type '.model' " );
	}

	std::ifstream inputFile( inputFilePath );
	if( !( inputFile.is_open() ) )
	{
		return nullptr;
	}

	std::string line;
	bool readingMeshData = false;
	bool readingSkelData = false;
	bool readingAnimData = false;

	// Mesh Data
	std::string meshName;
	std::string textureName;
	Mat44 meshModelToWorld;
	SkinVertexList vertices;
	IndexList indices;

	// Skeleton Data
	std::string skelName;
	Mat44 skelModelToWorld;
	BoneList boneList;
	Strings parentNames;

	// Animation Data
	Animations animations;

	while( std::getline( inputFile, line ) )
	{
		if( line == "-MESH-" )
		{
			readingMeshData = true;
			continue;
		}
		if( line == "-SKELETON-" )
		{
			readingSkelData = true;
			readingMeshData = false;
			continue;
		}
		if( line == "-ANIMATIONS-" )
		{
			readingAnimData = true;
			readingSkelData = false;
			continue;
		}

		if( readingMeshData )
		{
			Strings currentLine = SplitStringOnDelimiter( line, ' ' );
			if( currentLine[ 0 ] == "NAME" )
			{
				meshName = currentLine[ 1 ];
				continue;
			}

			if( currentLine[ 0 ] == "TEXTURE" )
			{
				textureName = currentLine[ 1 ];
				continue;
			}

			if( currentLine[ 0 ] == "MODELTOWORLD" )
			{
				for( int i = 1; i < 17; i++ )
				{
					float value = std::stof( currentLine[ i ] );
					meshModelToWorld.m_values[ i - 1 ] = value;
				}
				continue;
			}

			if( currentLine[ 0 ] == "VERTICES" )
			{
				std::string vertexLine;
				while( std::getline( inputFile, vertexLine ) )
				{
					if( vertexLine == "VERTICES_END" )
					{
						break;
					}

					Strings vertexData = SplitStringOnDelimiter( vertexLine, ',' );
					Vec3 position = Vec3( std::stof( vertexData[ 0 ] ), std::stof( vertexData[ 1 ] ), std::stof( vertexData[ 2 ] ) );
					// Note: add color here if I end up deciding to use it
					Vec2 uv = Vec2( std::stof( vertexData[ 3 ] ), std::stof( vertexData[ 4 ] ) );
					Vec3 tangent = Vec3( std::stof( vertexData[ 5 ] ), std::stof( vertexData[ 6 ] ), std::stof( vertexData[ 7 ] ) );
					Vec3 bitangent = Vec3( std::stof( vertexData[ 8 ] ), std::stof( vertexData[ 9 ] ), std::stof( vertexData[ 10 ] ) );
					Vec3 normal = Vec3( std::stof( vertexData[ 11 ] ), std::stof( vertexData[ 12 ] ), std::stof( vertexData[ 13 ] ) );
					Rgba8 joints = Rgba8( (unsigned char)std::stoi( vertexData[ 14 ] ), (unsigned char)std::stoi( vertexData[ 15 ] ), (unsigned char)std::stoi( vertexData[ 16 ] ), (unsigned char)std::stoi( vertexData[ 17 ] ) );
					Vec3 weights = Vec3( std::stof( vertexData[ 18 ] ), std::stof( vertexData[ 19 ] ), std::stof( vertexData[ 20 ] ) );

					SkinnedVertex vertex = SkinnedVertex( position, Rgba8(), uv, tangent, bitangent, normal, joints, weights );
					vertices.push_back( vertex );
				}
				continue;
			}

			if( currentLine[ 0 ] == "INDICIES" )
			{
				for( unsigned int i = 1; i < currentLine.size(); i++ )
				{
					indices.push_back( std::stoi( currentLine[ i] ) );
				}
				continue;
			}
		}
		
		if( readingSkelData )
		{
			Strings currentLine = SplitStringOnDelimiter( line, ' ' );
			if( currentLine[ 0 ] == "NAME" )
			{
				skelName = currentLine[ 1 ];
				continue;
			}

			if( currentLine[ 0 ] == "MODELTOWORLD" )
			{
				for( int i = 1; i < 17; i++ )
				{
					float value = std::stof( currentLine[ i ] );
					skelModelToWorld.m_values[ i - 1 ] = value;
				}
				continue;
			}

			if( currentLine[ 0 ] == "BONE" )
			{
				std::string boneLine;
				std::getline( inputFile, boneLine );
				Strings boneData = SplitStringOnDelimiter( boneLine, ' ' );
				
				std::string boneName = boneData[ 0 ];

				Mat44 invBindPose;
				for( int i = 1; i < 17; i++ )
				{
					float value = std::stof( boneData[ i ] );
					invBindPose.m_values[ i - 1 ] = value;
				}
				
				std::string parentName = boneData[ 17 ];
				if( parentName == "1" )
				{
					Bone* newBone = new Bone( boneName, invBindPose, true );
					boneList.push_back( newBone );
					parentNames.push_back( "null" );
				}
				else
				{
					Bone* newBone = new Bone( boneName, invBindPose );
					boneList.push_back( newBone );
					parentNames.push_back( parentName );
				}

				continue;
			}

			if( currentLine[ 0 ] == "BONES_END" )
			{
				AssignBonesParents( boneList, parentNames );
			}
		}

		if( readingAnimData )
		{
			Strings currentLine = SplitStringOnDelimiter( line, ' ' );
			if( currentLine[ 0 ] == "ANIMCLIP" )
			{
				std::string clipLine;
				std::getline( inputFile, clipLine );
				Strings clipData = SplitStringOnDelimiter( clipLine, ',' );

				std::string animName = clipData[ 0 ];
				int fps = std::stoi( clipData[ 1 ] );
				int frameCount = std::stoi( clipData[ 2 ] );

				std::string poseLine;
				Keyframes keyframes;
				std::vector<JointPose> jointPoses;
				while( std::getline( inputFile, poseLine ) )
				{
					Strings poseData = SplitStringOnDelimiter( poseLine, ',' );
					if( poseData[ 0 ] == "POSE" )
					{
						//std::string jointName = poseData[ 1 ];
						//Vec3 position = Vec3( std::stof( poseData[ 2 ] ), std::stof( poseData[ 3 ] ), std::stof( poseData[ 4 ] ) );
						//EulerAngles orientation = EulerAngles( std::stof( poseData[ 5 ] ), std::stof( poseData[ 6 ] ), std::stof( poseData[ 7 ] ) );
						//float scale = std::stof( poseData[ 8 ] );

						//JointPose jointPose = JointPose( jointName, position, orientation, scale );
						//jointPoses.push_back( jointPose );
						continue;
					}

					if( poseData[ 0 ] == "POSES_END" )
					{
						Keyframe keyframe = Keyframe( jointPoses );
						keyframes.push_back( keyframe );
						jointPoses.clear();
						continue;
					}

					if( poseData[ 0 ] == "FRAMES_END" )
					{
						AnimationClip* animClip = new AnimationClip( animName, keyframes, fps, frameCount );
						animations.push_back( animClip );
						break;
					}
				}
			}
		}
	}

	Mesh* mesh = new Mesh( vertices, indices, meshName, meshModelToWorld, textureName );
	Skeleton* skeleton = new Skeleton( boneList, skelName, skelModelToWorld );
	
	Model* model = new Model( mesh, skeleton, animations );

	return model;
}

//-----------------------------------------------------------------------------------------------
void ExportModelDataToFile( Model* model, std::string outputFile )
{
	g_textFile.open( outputFile, std::ios::out | std::ios::trunc );

	// Output Mesh Data
	Mesh* mesh = model->m_mesh;
	if( mesh ) // Idk why a model wouldn't have a mesh, but I'm adding this check here just in case
	{
		g_textFile << "-MESH-" << std::endl;
		g_textFile << "NAME " + mesh->m_name << std::endl;

		if( mesh->GetTexture() )
		{
			g_textFile << "TEXTURE " + mesh->GetTexture()->GetImageFilePath() << std::endl;
		}

		g_textFile << "MODELTOWORLD ";
		float* matrixValues = mesh->m_modelToWorldTransform.GetAsFloatArray();
		for( int i = 0; i < 16; i++ )
		{
			g_textFile << std::to_string( matrixValues[ i ] ) + ' ';
		}
		g_textFile << std::endl;

		g_textFile << "VERTICES " << std::endl;
		for( unsigned int i = 0; i < mesh->m_vertices.size(); i++ )
		{
			SkinnedVertex vert = mesh->m_vertices[ i ];
			Vec3 vertPos = vert.m_position;
			//Rgba8 color = vert.m_color; // Note: commenting out color since I'm not using it. Uncomment this and below if I find a use for it
			Vec2 uv = vert.m_uvTexCoords;
			Vec3 tangent = vert.m_tangent;
			Vec3 bitangent = vert.m_bitangent;
			Vec3 normal = vert.m_normal;
			unsigned char joint1 = vert.m_jointIndices[ 0 ];
			unsigned char joint2 = vert.m_jointIndices[ 1 ];
			unsigned char joint3 = vert.m_jointIndices[ 2 ];
			unsigned char joint4 = vert.m_jointIndices[ 3 ];
			Vec3 weights = Vec3( vert.m_jointWeights[ 0 ], vert.m_jointWeights[ 1 ], vert.m_jointWeights[ 2 ] );

			// Add %d,%d,%d,%d back here if I decide to use color later
			std::string vertString = Stringf( "%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%d,%d,%d,%d,%f,%f,%f",
				vertPos.x, vertPos.y, vertPos.z, /*color.r, color.g, color.b, color.a,*/ uv.x, uv.y,
				tangent.x, tangent.y, tangent.z, bitangent.x, bitangent.y, bitangent.z, normal.x, normal.y, normal.z,
				joint1, joint2, joint3, joint4, weights.x, weights.y, weights.z );

			g_textFile << vertString << std::endl;
		}
		g_textFile << "VERTICES_END" << std::endl;

		g_textFile << "INDICIES ";
		for( unsigned int i = 0; i < mesh->m_indices.size(); i++ )
		{
			int index = mesh->m_indices[ i ];
			if( i < mesh->m_indices.size() - 1 )
			{
				std::string indexString = Stringf( "%d ", index );
				g_textFile << indexString;
			}
			else
			{
				std::string indexString = Stringf( "%d", index );
				g_textFile << indexString;
			}
		}
		g_textFile << std::endl;
	}

	// Output Skeleton Data
	Skeleton* skeleton = model->m_skeleton;
	if( skeleton )
	{
		g_textFile << "-SKELETON-" << std::endl;
		g_textFile << "NAME " + skeleton->m_name << std::endl;
	
		g_textFile << "MODELTOWORLD ";
		float* matrixValues = skeleton->m_modelToWorldTransform.GetAsFloatArray();
		for( int i = 0; i < 16; i++ )
		{
			g_textFile << std::to_string( matrixValues[ i ] ) + ' ';
		}
		g_textFile << std::endl;
	
		for( unsigned int i = 0; i < skeleton->m_boneList.size(); i++ )
		{
			g_textFile << "BONE" << std::endl;
			Bone* bone = skeleton->m_boneList[ i ];
			g_textFile << bone->m_name << ' ';
			float* invBindMatValues = bone->m_inverseBindPose.GetAsFloatArray();
			for( int j = 0; j < 16; j++ )
			{
				g_textFile << std::to_string( invBindMatValues[ j ] ) << ' ';
			}
			if( bone->m_parentBone )
			{
				g_textFile << bone->m_parentBone->m_name;
			}
			else
			{
				g_textFile << "1";
			}
	
			g_textFile << std::endl;
		}
		g_textFile << "BONES_END" << std::endl;
	}

	Animations animations = model->m_animations;
	if( !animations.empty() )
	{
		g_textFile << "-ANIMATIONS-" << std::endl;

		for( unsigned int i = 0; i < animations.size(); i++ )
		{
			g_textFile << "ANIMCLIP" << std::endl;

			AnimationClip* animClip = animations[ i ];
			g_textFile << animClip->m_name << ',';
			g_textFile << animClip->m_framesPerSecond << ',';
			g_textFile << animClip->m_frameCount << std::endl;

			for( unsigned int j = 0; j < animClip->m_keyframes.size(); j++ )
			{
				Keyframe frame = animClip->m_keyframes[ j ];
				for( unsigned int k = 0; k < frame.m_jointPoses.size(); k++ )
				{
					g_textFile << "POSE,";
					
					JointPose pose = frame.m_jointPoses[ k ];
					g_textFile << pose.m_name << ',';

					Vec3 position = pose.m_position;
					//float yaw = pose.m_orientation.m_yawDegrees;
					//float pitch = pose.m_orientation.m_pitchDegrees;
					//float roll = pose.m_orientation.m_rollDegrees;
					//float scale = pose.m_scale;
					//std::string poseTransform = Stringf( "%f,%f,%f,%f,%f,%f,%f",
					//	position.x, position.y, position.z,	yaw, pitch, roll, scale );
					std::string poseTransform;
					g_textFile << poseTransform << std::endl;
				}

				g_textFile << "POSES_END" << std::endl;
			}
			g_textFile << "FRAMES_END" << std::endl;
		}
		g_textFile << std::endl;
	}

	g_textFile.close();
}

//-----------------------------------------------------------------------------------------------
MeshList GetMeshesFromAScene( FbxScene* scene )
{
	MeshList meshes;

	FbxNode* rootNode = scene->GetRootNode();
	int childCount = rootNode->GetChildCount();
	for( int nodeIndex = 0; nodeIndex < childCount; nodeIndex++ )
	{
		FbxNode* childNode = rootNode->GetChild( nodeIndex );
		if( childNode->GetNodeAttribute() && childNode->GetNodeAttribute()->GetAttributeType() == FbxNodeAttribute::eMesh )
		{
			meshes.push_back( childNode->GetMesh() );
		}
	}

	return meshes;
}

//-----------------------------------------------------------------------------------------------
Texture* GetMeshDiffuseMaterial( FbxMesh* mesh )
{
	// Get File Name
	FbxNode* parentNode = mesh->GetNode();
	FbxSurfaceMaterial* material = parentNode->GetMaterial( 0 );
	FbxProperty matProperty = material->FindProperty( FbxSurfaceMaterial::sDiffuse );
	FbxTexture* texture = matProperty.GetSrcObject<FbxTexture>();
	FbxFileTexture* textureFile = FbxCast<FbxFileTexture>( texture );
	if( !textureFile )
	{
		return nullptr;
	}
	std::string fileName = textureFile->GetFileName();
	
	// Create or Get Texture
	std::string filePath = "Data/Images/" + fileName;
	Texture* diffuseTexture = g_engine->m_render->CreateOrGetTextureFromFile( filePath.c_str() );
	return diffuseTexture;
}

//-----------------------------------------------------------------------------------------------
std::vector<Vec2> GetUVsFromPolygonVertex( FbxMesh const* mesh, std::string const& uvName, std::vector<int> const& indices, int polygonIndex )
{
	int numVertices = static_cast<int>( indices.size() );
	std::vector<Vec2> uvs;
	const char* uvNameCStr = uvName.c_str();
	bool unmapped = false;

	for( int vertIndex = 0; vertIndex < numVertices; vertIndex++ )
	{
		FbxVector2 currentUV;
		mesh->GetPolygonVertexUV( polygonIndex, vertIndex, uvNameCStr, currentUV, unmapped );
		uvs.push_back( ConvertFbxVector2ToVec2( currentUV ) );
	}

	return uvs;
}

//-----------------------------------------------------------------------------------------------
std::vector<Vec3> GetNormalsFromPolygonVertex( FbxMesh const* mesh, std::vector<int> const& indices, int polygonIndex )
{
	int numVertices = static_cast<int>( indices.size() );
	std::vector<Vec3> normals;

	for( int vertIndex = 0; vertIndex < numVertices; vertIndex++ )
	{
		FbxVector4 currentNormal;
		mesh->GetPolygonVertexNormal( polygonIndex, vertIndex, currentNormal );
		normals.push_back( ConvertFbxVector4ToVec3( currentNormal ) );
	}

	return normals;
}

//-----------------------------------------------------------------------------------------------
SkelList GetSkeletonsFromAScene( FbxScene* scene )
{
	SkelList bones;

	FbxNode* rootNode = scene->GetRootNode();
	int childCount = rootNode->GetChildCount();
	for( int nodeIndex = 0; nodeIndex < childCount; nodeIndex++ )
	{
		FbxNode* skeletalRoot = rootNode->GetChild( nodeIndex );
		int rootChildCount = skeletalRoot->GetChildCount();
		if( rootChildCount == 0 )
		{
			continue;
		}
		
		for( int skelNodeIndex = 0; skelNodeIndex < rootChildCount; skelNodeIndex++ )
		{
			AddSkeletonFromNode( bones, skeletalRoot->GetChild( skelNodeIndex) );
		}
	}

	return bones;
}

//-----------------------------------------------------------------------------------------------
void AddSkeletonFromNode( SkelList& bones, FbxNode* node )
{
	int nodeChildCount = node->GetChildCount();

	if( node->GetNodeAttribute() || node->GetNodeAttribute()->GetAttributeType() == FbxNodeAttribute::eSkeleton )
	{
		bones.push_back( node->GetSkeleton() );
	}
	for( int nodeIndex = 0; nodeIndex < nodeChildCount; nodeIndex++ )
	{
		AddSkeletonFromNode( bones, node->GetChild( nodeIndex ) );
	}
}

//-----------------------------------------------------------------------------------------------
void AssignBonesParents( BoneList& bones, Strings const& parents )
{
	for( unsigned int childIndex = 0; childIndex < bones.size(); childIndex++ )
	{
		std::string currentBoneParent = parents[ childIndex ];
		if( currentBoneParent == "null" )
		{
			continue;
		}

		for( unsigned int parentIndex = 0; parentIndex < bones.size(); parentIndex++ )
		{
			if( currentBoneParent == bones[ parentIndex ]->m_name )
			{
				Bone*& childBone = bones[ childIndex ];
				Bone*& parentBone = bones[ parentIndex ];

				childBone->m_parentBone = parentBone;
				parentBone->m_childBones.push_back( childBone );
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------
Animations GetAnimations( FbxScene* scene, Skeleton* skeleton, int fps /*= 30*/ )
{
	Animations animations;

	int numStacks = scene->GetSrcObjectCount<FbxAnimStack>();
	std::vector<AnimStack*> animStacks;
	float deltaTime = 1.f / static_cast<float>( fps );

	for( int stackIndex = 0; stackIndex < numStacks; stackIndex++ ) // Per Animation
	{
		FbxAnimStack* fbxStack = scene->GetSrcObject<FbxAnimStack>( stackIndex );
		scene->SetCurrentAnimationStack( fbxStack );
		AnimStack* stack = new AnimStack( fbxStack );
		animStacks.push_back( stack );
		
		FbxTimeSpan timeSpan = fbxStack->GetLocalTimeSpan();
		float totalAnimTime = static_cast<float>( timeSpan.GetDuration().GetSecondDouble() );
		int frameCount = static_cast<int>( totalAnimTime * fps ) + 1;
		Keyframes keyframes;

		for( int frameIndex = 0; frameIndex < frameCount; frameIndex++ ) // Per Keyframe
		{
			FbxTime time;
			time.SetSecondDouble( timeSpan.GetStart().GetSecondDouble() + frameIndex * deltaTime );
			std::vector<JointPose> jointPoses;

			for( unsigned int jointIndex = 0; jointIndex < skeleton->m_boneList.size(); jointIndex++ ) // Per Joint
			{
				FbxAMatrix transformMatrix = skeleton->m_boneList[ jointIndex ]->m_node->EvaluateLocalTransform(time);
				Vec3 translation = ConvertFbxVector4ToVec3( transformMatrix.GetT() );
				Vec3 rotation = ConvertFbxVector4ToVec3( transformMatrix.GetR() );
				Quaternion orientation = GetEulerAsQuaternion( EulerAngles( rotation.z, rotation.y, rotation.x ) );
				float scaling = ConvertFbxVector4ToVec3( transformMatrix.GetS() ).x; // I don't want to deal with non-uniform scale

				JointPose jointPose = JointPose( skeleton->m_boneList[ jointIndex ]->m_name, translation, orientation, scaling );
				jointPoses.push_back( jointPose );
			}

			Keyframe keyframe = Keyframe( jointPoses );
			keyframes.push_back( keyframe );
		}
		
		AnimationClip* animClip = new AnimationClip( stack->m_name, keyframes, fps, frameCount );
		animations.push_back( animClip );
	}
	
	return animations;
}

//-----------------------------------------------------------------------------------------------
BoneIndexWeightMap GetBoneIndexAndWeights( FbxSkin* skin )
{
	BoneIndexWeightMap controlPointWeights;
	int clusterCount = skin->GetClusterCount();
	std::vector<std::string> clusterNames;
	
	for( int clusterIndex = 0; clusterIndex < clusterCount; clusterIndex++ )
	{
		FbxCluster* cluster = skin->GetCluster( clusterIndex );
		clusterNames.push_back( cluster->GetName() );

		int numIndices = cluster->GetControlPointIndicesCount();
		int* indexArray = cluster->GetControlPointIndices();
		double* weightArray = cluster->GetControlPointWeights();

		std::vector<int> indices( indexArray, indexArray + numIndices );
		std::vector<double> weights( weightArray, weightArray + numIndices );

		for( int index = 0; index < numIndices; index++ )
		{
			BoneIW boneIW;
			boneIW.m_index = static_cast<unsigned char>( clusterIndex );
			boneIW.m_weight = static_cast<float>( weights[ index ] );

			controlPointWeights[ indices[ index ] ].push_back( boneIW );
		}
	}

	for( auto& [ctrlPoint, weights] : controlPointWeights )
	{
		// Sort each item in the BoneIW by it's weight
		std::sort( weights.begin(), weights.end(), []( BoneIW& a, BoneIW& b )
			{ return a.m_weight > b.m_weight; } );

		// Set size of each to be 4
		weights.resize( 4 );

		// Normalize weights
		float totalWeight = 0.f;
		for( int i = 0; i < 4; i++ )
		{
			totalWeight += weights[ i ].m_weight;
		}
		if( totalWeight > 0.f && totalWeight != 1.f )
		{
			for( int i = 0; i < 4; i++ )
			{
				weights[ i ].m_weight /= totalWeight;
			}
		}
	}

	return controlPointWeights;
}

//-----------------------------------------------------------------------------------------------
void CalculateInverseBindPoses( Model* model, FbxMesh* fbxMesh )
{
	//Mesh* mesh = model->m_mesh;
	Skeleton* skeleton = model->m_skeleton;

	FbxSkin* skin = static_cast<FbxSkin*>( fbxMesh->GetDeformer( 0, FbxDeformer::eSkin ) );
	int clusterCount = skin->GetClusterCount();

	for( int clusterIndex = 0; clusterIndex < clusterCount; clusterIndex++ )
	{
		FbxCluster* cluster = skin->GetCluster( clusterIndex );
		//FbxNode* linkNode = cluster->GetLink();

		FbxAMatrix transformLinkMatrix;
		cluster->GetTransformLinkMatrix( transformLinkMatrix );

		FbxAMatrix transformMatrix;
		cluster->GetTransformMatrix( transformMatrix );

		FbxAMatrix geometryMatrix;
		FbxVector4 translation = fbxMesh->GetNode()->GetGeometricTranslation(FbxNode::eSourcePivot);
		FbxVector4 rotation = fbxMesh->GetNode()->GetGeometricRotation(FbxNode::eSourcePivot);
		FbxVector4 scaling = fbxMesh->GetNode()->GetGeometricScaling(FbxNode::eSourcePivot);
		geometryMatrix.SetTRS( translation, rotation, scaling );

		FbxAMatrix inverseBindMatrix = transformLinkMatrix.Inverse() * transformMatrix;
		inverseBindMatrix = inverseBindMatrix * geometryMatrix; 

		if( clusterIndex < skeleton->m_boneList.size() )
		{
			Bone*& bone = skeleton->m_boneList[ clusterIndex ];
			bone->m_inverseBindPose = ConvertFbxAMatrixToMat44( inverseBindMatrix );
			bone->m_globalBindPose = ConvertFbxAMatrixToMat44( transformLinkMatrix );		
		}
	}

	for( Bone* bone : skeleton->m_boneList )
	{
		if( bone->m_isRoot || bone->m_parentBone == nullptr )
		{
			bone->m_bindPose = bone->m_globalBindPose;
		}
		else
		{
			Mat44 parentGlobalBindPose = bone->m_parentBone->m_globalBindPose;
			bone->m_bindPose = parentGlobalBindPose.GetOrthonormalInverse() * bone->m_globalBindPose;
		}

		//bone->m_localTransform = bone->m_bindPose;
	}
}

//-----------------------------------------------------------------------------------------------
std::vector<Mat44> GetSkinningMatrices( Skeleton const* skeleton )
{
	std::vector<Mat44> skinningMatrices;

	int numBones = static_cast<int>( skeleton->m_boneList.size() );
	for( int boneIndex = 0; boneIndex < numBones; boneIndex++ )
	{
		Bone bone = *skeleton->m_boneList[ boneIndex ];
		Mat44 newSkinMatrix = bone.m_globalTransform * bone.m_inverseBindPose;
		skinningMatrices.push_back( newSkinMatrix );
	}

	return skinningMatrices;
}

//-----------------------------------------------------------------------------------------------
SkinVertexList SkinMesh( Model* model )
{
	SkinVertexList vertices = model->m_mesh->m_vertices;
	Skeleton* skel = model->m_skeleton;

	for( int vertIndex = 0; vertIndex < static_cast<int>( vertices.size() ); vertIndex++ )
	{
		int boneIndex0 = vertices[ vertIndex ].m_jointIndices[ 0 ];
		int boneIndex1 = vertices[ vertIndex ].m_jointIndices[ 1 ];
		int boneIndex2 = vertices[ vertIndex ].m_jointIndices[ 2 ];
		int boneIndex3 = vertices[ vertIndex ].m_jointIndices[ 3 ];

		float boneWeight0 = vertices[ vertIndex ].m_jointWeights[ 0 ];
		float boneWeight1 = vertices[ vertIndex ].m_jointWeights[ 1 ];
		float boneWeight2 = vertices[ vertIndex ].m_jointWeights[ 2 ];
		float boneWeight3 = 1.f - ( boneWeight0 + boneWeight1 + boneWeight2 );

		Bone* bone0 = skel->m_boneList[ boneIndex0 ];
		Mat44 skinningMatrix0 = bone0->m_globalTransform * bone0->m_inverseBindPose;

		Bone* bone1 = skel->m_boneList[ boneIndex1 ];
		Mat44 skinningMatrix1 = bone1->m_globalTransform * bone1->m_inverseBindPose;

		Bone* bone2 = skel->m_boneList[ boneIndex2 ];
		Mat44 skinningMatrix2 = bone2->m_globalTransform * bone2->m_inverseBindPose;

		Bone* bone3 = skel->m_boneList[ boneIndex3 ];
		Mat44 skinningMatrix3 = bone3->m_globalTransform * bone3->m_inverseBindPose;

		Vec3 modelPosition = vertices[ vertIndex ].m_position;
		Vec3 skinnedPosition;
		skinnedPosition += skinningMatrix0.TransformPosition3D( modelPosition ) * boneWeight0;
		skinnedPosition += skinningMatrix1.TransformPosition3D( modelPosition ) * boneWeight1;
		skinnedPosition += skinningMatrix2.TransformPosition3D( modelPosition ) * boneWeight2;
		skinnedPosition += skinningMatrix3.TransformPosition3D( modelPosition ) * boneWeight3;

		vertices[ vertIndex ].m_position = skinnedPosition;
	}

	return vertices;
}

//-----------------------------------------------------------------------------------------------
Vec2 ConvertFbxVector2ToVec2( FbxVector2 fbxVector2 )
{
	float x = static_cast<float>( fbxVector2.mData[ 0 ] );
	float y = static_cast<float>( fbxVector2.mData[ 1 ] );
	Vec2 vector2 = Vec2( x, y );
	return vector2;
}

//-----------------------------------------------------------------------------------------------
Vec3 ConvertFbxVector4ToVec3( FbxVector4 fbxVector4 )
{
	float x = static_cast<float>( fbxVector4.mData[ 0 ] );
	float y = static_cast<float>( fbxVector4.mData[ 1 ] );
	float z = static_cast<float>( fbxVector4.mData[ 2 ] );
	Vec3 vector3 = Vec3( x, y, z );
	return vector3;
}

//-----------------------------------------------------------------------------------------------
std::string ConvertFbxStringToStdString( FbxString fbxString )
{
	std::string stdString = fbxString.Buffer();
	std::string replacedString = "\\";
	std::string replacingString = "/";

	size_t stringPos = stdString.find( "\\" );
	while( stringPos != std::string::npos )
	{
		stdString.replace( stringPos, replacedString.length(), replacingString );
		stringPos += replacingString.length();
		stringPos = stdString.find( replacedString, stringPos );
	}

	return stdString;
}

//-----------------------------------------------------------------------------------------------
Strings CovertFbxStringListToStrings( FbxStringList& stringList )
{
	Strings strings;
	strings.reserve( stringList.GetCount() );

	for( int stringIndex = 0; stringIndex < stringList.GetCount(); stringIndex++ )
	{
		strings.push_back( stringList.GetStringAt( stringIndex ) );
	}	

	return strings;
}

//-----------------------------------------------------------------------------------------------
Mat44 ConvertFbxAMatrixToMat44( FbxAMatrix matrix )
{
	float iX = static_cast<float>( matrix.Get( 0, 0 ) );
	float iY = static_cast<float>( matrix.Get( 0, 1 ) );
	float iZ = static_cast<float>( matrix.Get( 0, 2 ) );
	float iW = static_cast<float>( matrix.Get( 0, 3 ) );

	float jX = static_cast<float>( matrix.Get( 1, 0 ) );
	float jY = static_cast<float>( matrix.Get( 1, 1 ) );
	float jZ = static_cast<float>( matrix.Get( 1, 2 ) );
	float jW = static_cast<float>( matrix.Get( 1, 3 ) );

	float kX = static_cast<float>( matrix.Get( 2, 0 ) );
	float kY = static_cast<float>( matrix.Get( 2, 1 ) );
	float kZ = static_cast<float>( matrix.Get( 2, 2 ) );
	float kW = static_cast<float>( matrix.Get( 2, 3 ) );

	float tX = static_cast<float>( matrix.Get( 3, 0 ) );
	float tY = static_cast<float>( matrix.Get( 3, 1 ) );
	float tZ = static_cast<float>( matrix.Get( 3, 2 ) );
	float tW = static_cast<float>( matrix.Get( 3, 3 ) );

	float values[ 16 ] = { iX, iY, iZ, iW, jX, jY, jZ, jW, kX, kY, kZ, kW, tX, tY, tZ, tW };
	Mat44 transformMatrix = Mat44( values );

	return transformMatrix;
}

//-----------------------------------------------------------------------------------------------
Mat44 ConvertFbxMatrixToMat44( FbxMatrix matrix )
{
	float iX = static_cast<float>( matrix.Get( 0, 0 ) );
	float iY = static_cast<float>( matrix.Get( 0, 1 ) );
	float iZ = static_cast<float>( matrix.Get( 0, 2 ) );
	float iW = static_cast<float>( matrix.Get( 0, 3 ) );

	float jX = static_cast<float>( matrix.Get( 1, 0 ) );
	float jY = static_cast<float>( matrix.Get( 1, 1 ) );
	float jZ = static_cast<float>( matrix.Get( 1, 2 ) );
	float jW = static_cast<float>( matrix.Get( 1, 3 ) );

	float kX = static_cast<float>( matrix.Get( 2, 0 ) );
	float kY = static_cast<float>( matrix.Get( 2, 1 ) );
	float kZ = static_cast<float>( matrix.Get( 2, 2 ) );
	float kW = static_cast<float>( matrix.Get( 2, 3 ) );

	float tX = static_cast<float>( matrix.Get( 3, 0 ) );
	float tY = static_cast<float>( matrix.Get( 3, 1 ) );
	float tZ = static_cast<float>( matrix.Get( 3, 2 ) );
	float tW = static_cast<float>( matrix.Get( 3, 3 ) );

	float values[ 16 ] = { iX, iY, iZ, iW, jX, jY, jZ, jW, kX, kY, kZ, kW, tX, tY, tZ, tW };
	Mat44 newMatrix = Mat44( values );

	return newMatrix;
}

#endif