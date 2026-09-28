#include "Engine/3DAnimation/Mesh.hpp"
#include "Engine/3DAnimation/Skeleton.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/Engine.hpp"

#if defined( ENGINE_FBX_ENABLED )


//-----------------------------------------------------------------------------------------------
Mesh::Mesh( FbxMesh* mesh, std::string name, Skeleton* skeleton )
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
	BoneIndexWeightMap controlPointWeights;
	if( skeleton )
	{
		controlPointWeights = GetBoneIndexAndWeights( skin, skeleton );
	}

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

			std::vector<BoneIW> boneIW1 = GetControlPoints( controlPointWeights, polygonIndices[ 0 ] );
			std::vector<BoneIW> boneIW2 = GetControlPoints( controlPointWeights, polygonIndices[ 1 ] );
			std::vector<BoneIW> boneIW3 = GetControlPoints( controlPointWeights, polygonIndices[ 2 ] );

			//std::vector<BoneIW> boneIW1 = controlPointWeights.at( polygonIndices[ 0 ] );
			//std::vector<BoneIW> boneIW2 = controlPointWeights.at( polygonIndices[ 1 ] );
			//std::vector<BoneIW> boneIW3 = controlPointWeights.at( polygonIndices[ 2 ] );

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

			std::vector<BoneIW> boneIW1 = GetControlPoints( controlPointWeights, polygonIndices[ 0 ] );
			std::vector<BoneIW> boneIW2 = GetControlPoints( controlPointWeights, polygonIndices[ 1 ] );
			std::vector<BoneIW> boneIW3 = GetControlPoints( controlPointWeights, polygonIndices[ 2 ] );
			std::vector<BoneIW> boneIW4 = GetControlPoints( controlPointWeights, polygonIndices[ 3 ] );

			//std::vector<BoneIW> boneIW1 = controlPointWeights.at( polygonIndices[ 0 ] );
			//std::vector<BoneIW> boneIW2 = controlPointWeights.at( polygonIndices[ 1 ] );
			//std::vector<BoneIW> boneIW3 = controlPointWeights.at( polygonIndices[ 2 ] );
			//std::vector<BoneIW> boneIW4 = controlPointWeights.at( polygonIndices[ 3 ] );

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
	g_engine->m_render->ChangeRasterizerState( RasterizerMode::SOLID_CULL_NONE );

	g_engine->m_render->DrawVertexArrayTopology( m_wireframeVerts, m_wireframeIndices, m_wireframeVertBuffer, m_wireframeIndexBuffer, TopologyMode::POINT_LIST );
	g_engine->m_render->ChangeDepthMode( DepthMode::READ_WRITE_LESS_EQUAL );
	g_engine->m_render->ChangeRasterizerState( RasterizerMode::SOLID_CULL_BACK );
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

#endif