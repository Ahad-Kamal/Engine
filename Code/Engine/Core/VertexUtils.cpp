#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/AABB2.hpp"

void AddVertsForDisc2D( VertexList& verts, Vec2 discCenter, float discRadius, Rgba8 color )
{

}

void AddVertsForRing2D( VertexList& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color )
{

}

void AddVertsForAABB2D( VertexList& verts, AABB2 const& alignedBox, Rgba8 color )
{
	// Bottom Left Point
	Vec3 bottomLeftPosition = Vec3( alignedBox.m_mins.x, alignedBox.m_mins.y );
	Vertex bottomLeft = Vertex( bottomLeftPosition, color, Vec2( 0, 0 ) );

	// Bottom Right Point
	Vec3 bottomRightPosition = Vec3( alignedBox.m_maxs.x, alignedBox.m_mins.y );
	Vec2 bottomRightUV = Vec2( alignedBox.m_maxs.x, alignedBox.m_mins.y );
	Vertex bottomRight = Vertex( bottomRightPosition, color, Vec2( 1, 0 ) );

	// Top Left Point
	Vec3 topLeftPosition = Vec3( alignedBox.m_mins.x, alignedBox.m_maxs.y );
	Vec2 topLeftUV = Vec2( alignedBox.m_mins.x, alignedBox.m_maxs.y );
	Vertex topLeft = Vertex( topLeftPosition, color, Vec2( 0, 1 ) );

	// Top Right Point
	Vec3 topRightPosition = Vec3( alignedBox.m_maxs.x, alignedBox.m_maxs.y );
	Vertex topRight = Vertex( topRightPosition, color, Vec2( 1, 1 ) );

	verts.push_back( bottomLeft );
	verts.push_back( bottomRight );
	verts.push_back( topRight );

	verts.push_back( bottomLeft );
	verts.push_back( topLeft );
	verts.push_back( topRight );
}

void AddVertsForOBB22D( VertexList& verts, OBB2 const& orientedBox, Rgba8 color )
{

}

void AddVertsForCapsule2D( VertexList& verts, Vec2 boneStart, Vec2 boneEnd, float radius, Rgba8 color )
{

}

void AddVertsForTriangle2D( VertexList& verts, Vec2 pointA, Vec2 pointB, Vec2 pointC, Rgba8 color )
{

}

void AddVertsForLineSegment2D( VertexList& verts, Vec2 startPoint, Vec2 endPoint, Vec2 thickness, Rgba8 color )
{

}

