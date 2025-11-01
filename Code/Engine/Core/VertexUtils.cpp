#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/MathUtils.hpp"

void AddVertsForDisc2D( VertexList& verts, Vec2 discCenter, float discRadius, Rgba8 color )
{
	constexpr int NUM_SIDES = 32; // Each side is a tri
	constexpr float DEGREES_PER_SIDE = 360.f / static_cast<float>( NUM_SIDES );

	for( int sideNum = 0; sideNum < NUM_SIDES; sideNum++ )
	{
		// Compute angles
		float startDegrees = DEGREES_PER_SIDE * static_cast<float>( sideNum );
		float endDegrees = DEGREES_PER_SIDE * static_cast<float>( sideNum + 1 );
		float cosStart = CosDegrees( startDegrees );
		float sinStart = SinDegrees( startDegrees );
		float cosEnd = CosDegrees( endDegrees );
		float sinEnd = SinDegrees( endDegrees );

		// Compute start and end positions
		Vec3 startPos = Vec3( discCenter.x + discRadius * cosStart, discCenter.y + discRadius * sinStart );
		Vec3 endPos = Vec3( discCenter.x + discRadius * cosEnd, discCenter.y + discRadius * sinEnd );

		Vertex centerPoint = Vertex( discCenter, color, Vec2( 0.f, 0.f ) ); // Add a parameter for uv cords?
		Vertex startPoint = Vertex( startPos, color, Vec2( 0.f, 0.f ) );
		Vertex endPoint = Vertex( endPos, color, Vec2( 0.f, 0.f ) );

		verts.push_back( centerPoint );
		verts.push_back( startPoint );
		verts.push_back( endPoint );
	}
}

void AddVertsForRing2D( [[maybe_unused]] VertexList& verts, [[maybe_unused]] Vec2 ringCenter, [[maybe_unused]] float ringRadius, [[maybe_unused]] float thickness, [[maybe_unused]] Rgba8 color )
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

void AddVertsForOBB22D( [[maybe_unused]] VertexList& verts, [[maybe_unused]] OBB2 const& orientedBox, [[maybe_unused]] Rgba8 color )
{

}

void AddVertsForCapsule2D( [[maybe_unused]] VertexList& verts, [[maybe_unused]] Vec2 boneStart, [[maybe_unused]] Vec2 boneEnd, [[maybe_unused]] float radius, [[maybe_unused]] Rgba8 color )
{

}

void AddVertsForTriangle2D( [[maybe_unused]] VertexList& verts, [[maybe_unused]] Vec2 pointA, [[maybe_unused]] Vec2 pointB, [[maybe_unused]] Vec2 pointC, [[maybe_unused]] Rgba8 color )
{

}

void AddVertsForLineSegment2D( [[maybe_unused]] VertexList& verts, [[maybe_unused]] Vec2 startPoint, [[maybe_unused]] Vec2 endPoint, [[maybe_unused]] Vec2 thickness, [[maybe_unused]] Rgba8 color )
{

}

