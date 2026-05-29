#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Vertex.hpp"
#include <vector>
#include <string>


//-----------------------------------------------------------------------------------------------
typedef std::vector<Vertex> VertexList;
typedef std::vector<Vertex> VertexList;
typedef	std::vector<unsigned int> IndexList;

//-----------------------------------------------------------------------------------------------
void LoadObjFromFile( VertexList& verts, IndexList& indexes, std::string objFilePath );