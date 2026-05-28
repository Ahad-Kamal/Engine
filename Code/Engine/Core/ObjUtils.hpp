#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Vertex_PCUTBN.hpp"
#include <vector>
#include <string>


//-----------------------------------------------------------------------------------------------
typedef std::vector<Vertex> VertexList;
typedef std::vector<Vertex_PCUTBN> VertexPCUTBNList;
typedef	std::vector<unsigned int> IndexList;

//-----------------------------------------------------------------------------------------------
void LoadObjFromFile( VertexPCUTBNList& verts, IndexList& indexes, std::string objFilePath );