#pragma once
#include "Engine/Core/VertexUtils.hpp"
#include <fbxsdk.h>
#include <string>


//-----------------------------------------------------------------------------------------------
extern FbxManager* g_fbxManager;

//-----------------------------------------------------------------------------------------------
class FbxModel
{
public:
	VertexList m_vertices;
	IndexList m_indexes;
};

//-----------------------------------------------------------------------------------------------
FbxString GetAttributeTypeName( FbxNodeAttribute::EType type );
void PrintFbxHierarchyToFile( std::string fbxFileName, std::string outputFile );