#pragma once
#include "Engine/Core/Vertex.hpp"
#include <vector>

//-----------------------------------------------------------------------------------------------
class AABB2;


//-----------------------------------------------------------------------------------------------
void AddVertsForAABB2D( std::vector< Vertex >& verts, AABB2 const& alignedBox, Rgba8 color );
