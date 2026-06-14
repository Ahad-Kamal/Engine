#pragma once
#include "Engine/Core/VertexUtils.hpp"
#include <fbxsdk.h>
#include <string>


//-----------------------------------------------------------------------------------------------
class FbxModel
{
public:
	VertexList m_vertices;
	IndexList m_indexes;
};

//-----------------------------------------------------------------------------------------------
void InitializeFbxManager( FbxManager*& fbxManager );

FbxString GetAttributeTypeName( FbxNodeAttribute::EType type );
void PrintFbxHierarchyToFile( FbxManager* fbxManager, std::string fbxFileName, std::string outputFile );

std::string ConvertFbxStringToStdString( FbxString fbxString );