#include "Engine/Core/FbxUtills.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <iostream>
#include <fstream>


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
std::ofstream textFile;

//-----------------------------------------------------------------------------------------------
void PrintTabs()
{
	for( int i = 0; i < numTabs; i++ )
	{
		textFile << "\t";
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
	textFile << attributeInto;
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
	textFile << transformString;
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
	textFile << "</node>\n";
}

//-----------------------------------------------------------------------------------------------
void PrintFbxHierarchyToFile( FbxManager* fbxManager, std::string fbxFileName, std::string outputFile )
{
	/*FbxImporter* fbxImporter = FbxImporter::Create( fbxManager, "" );
	if( !(fbxImporter->Initialize( fbxFileName.c_str(), -1, fbxManager->GetIOSettings() ) ) )
	{
		ERROR_AND_DIE( Stringf( "Error reading fbx file: %s", fbxImporter->GetStatus().GetErrorString() ) );
		return;
	}

	FbxScene* scene = FbxScene::Create( fbxManager, "myScene" );
	fbxImporter->Import( scene );

	fbxImporter->Destroy();*/
	FbxScene* scene = g_engine->m_render->CreateOrGetFbxScene( fbxFileName.c_str(), fbxManager );

	textFile.open( outputFile, std::ios::out | std::ios::trunc );
	if( !textFile.is_open() )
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

		/*if( childNode->GetNodeAttribute()->GetAttributeType() == FbxNodeAttribute::eMesh )
		{
			mesh = childNode->GetMesh();
		}*/
	}

	/*int numControlPoints, numPolygonVertices;
	if( mesh )
	{
		numControlPoints = mesh->GetControlPointsCount();
		numPolygonVertices = mesh->GetPolygonVertexCount();
	}	*/

	textFile.close();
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
