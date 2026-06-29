#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Vertex.hpp"
#include <vector>
#include <string>


//-----------------------------------------------------------------------------------------------
typedef std::vector<Vertex> VertexList;
typedef	std::vector<unsigned int> IndexList;

//-----------------------------------------------------------------------------------------------
void LoadObjFromFile( VertexList& verts, IndexList& indices, std::string objFilePath );
void LoadObjFromFile( VertexList& verts, std::string objFilePath );