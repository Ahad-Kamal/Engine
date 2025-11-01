#pragma once
#include "Engine/Core/Vertex.hpp"
#include <vector>

//-----------------------------------------------------------------------------------------------
struct AABB2;
struct OBB2;

//-----------------------------------------------------------------------------------------------
//void AddVertsForDisc2D( )
void AddVertsForAABB2D( std::vector< Vertex >& verts, AABB2 const& alignedBox, Rgba8 color );
