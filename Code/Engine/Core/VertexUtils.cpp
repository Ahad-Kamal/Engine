#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/AABB2.hpp"

void AddVertsForAABB2D( std::vector< Vertex >& verts, AABB2 const& alignedBox, Rgba8 color )
{
	// Bottom Left Point
	Vec3 bottomLeftPosition = Vec3( alignedBox.m_mins.x, alignedBox.m_mins.y );
	Vertex bottomLeft = Vertex( bottomLeftPosition, color, alignedBox.m_mins );

	// Bottom Right Point
	Vec3 bottomRightPosition = Vec3( alignedBox.m_maxs.x, alignedBox.m_mins.y );
	Vec2 bottomRightUV = Vec2( alignedBox.m_maxs.x, alignedBox.m_mins.y );
	Vertex bottomRight = Vertex( bottomRightPosition, color, bottomRightUV );

	// Top Left Point
	Vec3 topLeftPosition = Vec3( alignedBox.m_mins.x, alignedBox.m_maxs.y );
	Vec2 topLeftUV = Vec2( alignedBox.m_mins.x, alignedBox.m_maxs.y );
	Vertex topLeft = Vertex( topLeftPosition, color, topLeftUV );

	// Top Right Point
	Vec3 topRightPosition = Vec3( alignedBox.m_maxs.x, alignedBox.m_maxs.y );
	Vertex topRight = Vertex( topRightPosition, color, alignedBox.m_maxs );

	verts.push_back( bottomLeft );
	verts.push_back( bottomRight );
	verts.push_back( topRight );

	verts.push_back( bottomLeft );
	verts.push_back( topLeft );
	verts.push_back( topRight );
}

