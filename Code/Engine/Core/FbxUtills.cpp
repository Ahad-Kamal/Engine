#include "Engine/Core/FbxUtills.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Math/Vec3.hpp"
#include <iostream>
#include <fstream>

#if defined( ENGINE_FBX_ENABLED )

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

	VertexList vertices;
	IndexList indices;

	std::ifstream inputFile( inputFilePath );
	if( !( inputFile.is_open() ) )
	{
		//ERROR_AND_DIE( "Import model error: Could not open file " + inputFilePath );
		return nullptr;
	}

	std::string line;
	while( std::getline( inputFile, line ) )
	{
		Strings currentLine = SplitStringOnDelimiter( line, ' ' );
		if( currentLine.size() < 2 )
		{
			continue;
		}

		if( currentLine[ 0 ] == "POSITION:" )
		{
			Strings posValues = SplitStringOnDelimiter( currentLine[ 1 ], ',' );
			Vec3 position = Vec3( stof( posValues[ 0 ] ), stof( posValues[ 1 ] ), stof( posValues[ 2 ] ) );
			Vertex newVertex;
			newVertex.m_position = position;
			vertices.push_back( newVertex );
		}

		if( currentLine[ 0 ] == "INDEX:" )
		{
			int index = stoi( currentLine[ 1 ] );
			indices.push_back( index );
		}
	}

	return new Model( vertices, indices, inputFilePath );
}

//-----------------------------------------------------------------------------------------------
void ExportModelDataToFile( Model* model, std::string outputFile )
{
	g_textFile.open( outputFile, std::ios::out | std::ios::trunc );

	g_textFile << "VERTICES" << std::endl;
	for( unsigned int i = 0; i < model->m_vertices.size(); i++ )
	{
		Vec3 vertPos = model->m_vertices[ i ].m_position;
		std::string vertString = Stringf( "POSITION: %f,%f,%f", vertPos.x, vertPos.y, vertPos.z );
		g_textFile << vertString << std::endl;
	}

	g_textFile << "INDICIES" << std::endl;
	for( unsigned int i = 0; i < model->m_indices.size(); i++ )
	{
		int index = model->m_indices[ i ];
		std::string indexString = Stringf( "INDEX: %d", index );
		g_textFile << indexString << std::endl;
	}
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
		/*FbxNode* childNode = skeletalRoot->GetChild( 0 );
		if( childNode->GetNodeAttribute() || childNode->GetNodeAttribute()->GetAttributeType() == FbxNodeAttribute::eSkeleton )
		{
			continue;
		}*/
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
void GetAnimations( FbxScene* scene )
{
	int numStacks = scene->GetSrcObjectCount<FbxAnimStack>();
	std::vector<FbxAnimStack*> animStacks;
	for( int stackIndex = 0; stackIndex < numStacks; stackIndex++ )
	{
		FbxAnimStack* stack = scene->GetSrcObject<FbxAnimStack>( stackIndex );
		animStacks.push_back( stack );
	}

	FbxAnimStack* firstStack = animStacks[ 0 ];
	
	int numLayers = firstStack->GetMemberCount<FbxAnimLayer>();
	std::vector<FbxAnimLayer*> animLayers;
	for( int layerIndex = 0; layerIndex < numLayers; layerIndex++ )
	{
		FbxAnimLayer* layer = firstStack->GetMember<FbxAnimLayer>( layerIndex );
		animLayers.push_back( layer );
	}

	FbxAnimLayer* firstLayer = animLayers[ 0 ];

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
//------------------------------------------FbxModel---------------------------------------------
//-----------------------------------------------------------------------------------------------
Model::Model( FbxMesh* mesh, std::string name )
	: m_name( name )
{
	// Control Points = Vertices
	int numControlPoints = mesh->GetControlPointsCount();
	m_vertices.reserve( numControlPoints );

	// Get Material
	m_texture = GetMeshDiffuseMaterial( mesh );

	//int uvCount = mesh->GetTextureUVCount();
	//FbxGeometryElementUV* uvElement = mesh->GetElementUV( 0 );
	//FbxLayerElement::EMappingMode mappingMode = uvElement->GetMappingMode();
	//FbxLayerElement::EReferenceMode referenceMode = uvElement->GetReferenceMode();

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

			Vertex vert1, vert2, vert3;
			vert1 = Vertex( positions[ polygonIndices[ 0 ] ], Rgba8(), uvs[ 0 ], Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 0 ] );
			vert2 = Vertex( positions[ polygonIndices[ 1 ] ], Rgba8(), uvs[ 1 ], Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 1 ] );
			vert3 = Vertex( positions[ polygonIndices[ 2 ] ], Rgba8(), uvs[ 2 ], Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 2 ] );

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

			Vertex vert1, vert2, vert3, vert4;
			vert1 = Vertex( positions[ polygonIndices[ 0 ] ], Rgba8(), uvs[ 0 ], Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 0 ] );
			vert2 = Vertex( positions[ polygonIndices[ 1 ] ], Rgba8(), uvs[ 1 ], Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 1 ] );
			vert3 = Vertex( positions[ polygonIndices[ 2 ] ], Rgba8(), uvs[ 2 ], Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 2 ] );
			vert4 = Vertex( positions[ polygonIndices[ 3 ] ], Rgba8(), uvs[ 3 ], Vec3( 1.f, 0.f, 0.f ), Vec3( 0.f, 1.f, 0.f ), normals[ 3 ] );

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

	// Create Buffers
 	m_vertexBuffer = g_engine->m_render->CreateVertexBuffer( static_cast<unsigned int>( m_vertices.size() ), sizeof( Vertex ) );
	m_indexBuffer = g_engine->m_render->CreateIndexBuffer( static_cast<unsigned int>( m_indices.size() ) );

	FbxScene* scene = mesh->GetScene();

	return;
}

//-----------------------------------------------------------------------------------------------
Model::Model( VertexList const& vertices, IndexList const& indices, std::string name )
	: m_vertices( vertices )
	, m_indices( indices )
	, m_name( name )
{
	// Create Buffers
	m_vertexBuffer = g_engine->m_render->CreateVertexBuffer( static_cast<unsigned int>( vertices.size() ), sizeof( Vertex ) );
	m_indexBuffer = g_engine->m_render->CreateIndexBuffer( static_cast<unsigned int>( m_indices.size() ) );
}

//-----------------------------------------------------------------------------------------------
Model::Model( [[maybe_unused]] MeshList meshes, [[maybe_unused]] std::string name )
{
	
}

//-----------------------------------------------------------------------------------------------
Model::~Model()
{
	delete m_vertexBuffer;
	m_vertexBuffer = nullptr;

	delete m_indexBuffer;
	m_indexBuffer = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Model::Render() const
{
	if( !this )
	{
		return;
	}
	g_engine->m_render->RenderSetup( m_texture, BlendMode::ALPHA, m_modelToWorldTransform );
	g_engine->m_render->DrawVertexArray( m_vertices, m_indices, m_vertexBuffer, m_indexBuffer );
}

//-----------------------------------------------------------------------------------------------
void Model::SetTexture( std::string textureFilePath )
{
	Texture* texture = g_engine->m_render->CreateOrGetTextureFromFile( textureFilePath.c_str() );
	m_texture = texture;
}

//-----------------------------------------------------------------------------------------------
//-------------------------------------------FbxSkel---------------------------------------------
//-----------------------------------------------------------------------------------------------
Skeleton::Skeleton( SkelList bones, std::string name )
	: m_name( name )
{
	std::map< std::string, Strings > childBoneMap;
	
	for( unsigned int boneIndex = 0; boneIndex < bones.size(); boneIndex++ )
	{
		FbxSkeleton* skeleton = bones[ boneIndex ];
		std::string boneName = skeleton->GetNode()->GetName();
		Bone* newBone = new Bone( skeleton, boneName );
		m_boneMap.emplace( boneName, newBone );

		int numChildren = skeleton->GetNode()->GetChildCount();
		Strings currentNodeChildren;
		for( int childIndex = 0; childIndex < numChildren; childIndex++ )
		{
			currentNodeChildren.push_back( skeleton->GetNode()->GetChild( childIndex )->GetName() );
		}
		childBoneMap.emplace( boneName, currentNodeChildren );
	}

	for( auto& [ parentName, parentBone ] : m_boneMap )
	{
		Strings childNames = childBoneMap.at( parentName );
		for( unsigned int childIndex = 0; childIndex < childNames.size(); childIndex++ )
		{
			parentBone->m_childBones.push_back( m_boneMap.at( childNames[ childIndex ] ) );
		}
	}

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
void Skeleton::CreateJointsAndBones()
{
	for( const auto& [ name, bone ] : m_boneMap )
	{
		Vec3 jointPos = bone->m_jointPosition;
		AddVertsForSphere( m_vertices, m_indices, jointPos, 0.05f, 16, 8 );

		for( unsigned int childIndex = 0; childIndex < bone->m_childBones.size(); childIndex++ )
		{
			Bone* childBone = bone->m_childBones[ childIndex ];
			AddVertsForCylinder3D( m_vertices, m_indices, jointPos, childBone->m_jointPosition, 0.01f, 16 );
		}
	}
}

//-----------------------------------------------------------------------------------------------
void Skeleton::Render() const
{
	g_engine->m_render->BindDefaultTextureToAll();
	g_engine->m_render->DrawVertexArray( m_vertices, m_indices, m_vertexBuffer, m_indexBuffer );
}


//-----------------------------------------------------------------------------------------------
//-------------------------------------------FbxBone---------------------------------------------
//-----------------------------------------------------------------------------------------------
Bone::Bone( FbxSkeleton* skeleton, std::string name  )
{
	FbxAMatrix transform = skeleton->GetNode()->EvaluateGlobalTransform();
	m_isRoot = skeleton->IsSkeletonRoot();
	m_jointPosition = ConvertFbxVector4ToVec3( transform.GetT() );
	m_name = name;
}



#endif

// Wonky code that I should delete once I'm certain I won't need it anymore
//-----------------------------------------------------------------------------------------------
//// Create Vertices
//FbxVector4* controlPoints = mesh->GetControlPoints();
//for( int controlPointIndex = 0; controlPointIndex < numControlPoints; controlPointIndex++ )
//{
//	FbxVector4 controlPoint = controlPoints[ controlPointIndex ];
//	float x = static_cast<float>( controlPoint[ 0 ] );
//	float y = static_cast<float>( controlPoint[ 1 ] );
//	float z = static_cast<float>( controlPoint[ 2 ] );
//	Vec3 pos = Vec3( x, y, z );		

//	Vertex vert;
//	vert.m_position = pos;
//	m_vertices.push_back( vert );
//}

//// Polygon Vertexes = Indices
//int numPolygonVertexes = mesh->GetPolygonVertexCount();
//// Likely not enough if the model uses quads, but this should be exact if the model is only made up of tris
//m_indices.reserve( numPolygonVertexes );

//// Number of polygons
//int numPolygons = mesh->GetPolygonCount();

//for( int polygonIndex = 0; polygonIndex < numPolygons; polygonIndex++ )
//{
//	// Number of verts in a polygon, typically 3 or 4
//	int polygonSize = mesh->GetPolygonSize( polygonIndex );
//	if( polygonSize == 3 )
//	{
//		std::vector<int> polygonIndices;
//		polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 0 ) );
//		polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 1 ) );
//		polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 2 ) );

//		std::vector<Vec2> uvs = GetUVsFromPolygonVertex( mesh, uvName, polygonIndices, polygonIndex );

//		std::vector<int> uvIndices;
//		uvIndices.push_back( mesh->GetTextureUVIndex( polygonIndex, 0 ) );
//		uvIndices.push_back( mesh->GetTextureUVIndex( polygonIndex, 1 ) );
//		uvIndices.push_back( mesh->GetTextureUVIndex( polygonIndex, 2 ) );

//		// Tier 1 mapping of UVs to Vertices
//		for( int index = 0; index < polygonSize; index++ )
//		{
//			int numVertices = static_cast<int>( m_vertices.size() );
//			int uvIndex = uvIndices[ index ];
//			if( uvIndex >= numVertices )
//			{
//				continue;
//			}

//			Vertex& vert = m_vertices[ uvIndex ];

//			if( vert.m_uvTexCoords == uvs[ index ] )
//			{
//				continue;
//			}
//			else if( vert.m_uvTexCoords != Vec2() )
//			{
//				Vertex newVertex;
//				newVertex.m_position = vert.m_position;
//				newVertex.m_uvTexCoords = uvs[ index ];
//				
//				polygonIndices[ index ] = numVertices;
//				m_vertices.push_back( newVertex );
//			}
//			else
//			{
//				vert.m_uvTexCoords = uvs[ index ];
//			}				
//		}

//		m_indices.push_back( polygonIndices[ 0 ] );
//		m_indices.push_back( polygonIndices[ 1 ] );
//		m_indices.push_back( polygonIndices[ 2 ] );
//	}
//	else if( polygonSize == 4 )
//	{
//		std::vector<int> polygonIndices;
//		polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 0 ) );
//		polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 1 ) );
//		polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 2 ) );
//		polygonIndices.push_back( mesh->GetPolygonVertex( polygonIndex, 3 ) );

//		std::vector<Vec2> uvs = GetUVsFromPolygonVertex( mesh, uvName, polygonIndices, polygonIndex );

//		std::vector<int> uvIndices;
//		uvIndices.push_back( mesh->GetTextureUVIndex( polygonIndex, 0 ) );
//		uvIndices.push_back( mesh->GetTextureUVIndex( polygonIndex, 1 ) );
//		uvIndices.push_back( mesh->GetTextureUVIndex( polygonIndex, 2 ) );
//		uvIndices.push_back( mesh->GetTextureUVIndex( polygonIndex, 3 ) );

//		// Tier 1 mapping of UVs to Vertices
//		for( int index = 0; index < polygonSize; index++ )
//		{
//			int numVertices = static_cast<int>( m_vertices.size() );
//			int uvIndex = uvIndices[ index ];
//			if( uvIndex >= numVertices )
//			{
//				continue;
//			}

//			Vertex& vert = m_vertices[ uvIndex ];

//			if( vert.m_uvTexCoords == uvs[ index ] )
//			{
//				continue;
//			}
//			else if( vert.m_uvTexCoords != Vec2() )
//			{
//				Vertex newVertex;
//				newVertex.m_position = vert.m_position;
//				newVertex.m_uvTexCoords = uvs[ index ];

//				polygonIndices[ index ] = numVertices;
//				m_vertices.push_back( newVertex );
//			}
//			else
//			{
//				vert.m_uvTexCoords = uvs[ index ];
//			}
//		}

//		m_indices.push_back( polygonIndices[ 0 ] );
//		m_indices.push_back( polygonIndices[ 1 ] );
//		m_indices.push_back( polygonIndices[ 2 ] );

//		m_indices.push_back( polygonIndices[ 0 ] );
//		m_indices.push_back( polygonIndices[ 2 ] );
//		m_indices.push_back( polygonIndices[ 3 ] );
//	}
//	else
//	{
//		ERROR_AND_DIE( "FbxModel error: Polygon of size greater than 4 detected. We only support polygons of size 3 or 4" );
//	}
//}