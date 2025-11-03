#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/OBB2.hpp"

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

		Vertex centerPoint = Vertex( discCenter, color, Vec2() ); // Add a parameter for uv cords?
		Vertex startPoint = Vertex( startPos, color, Vec2() );
		Vertex endPoint = Vertex( endPos, color, Vec2() );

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
	Vertex bottomLeft = Vertex( bottomLeftPosition, color, Vec2( 0.f, 0.f ) );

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
	Vec2 cornerPoints[ 4 ];
	orientedBox.GetCornerPoints( cornerPoints );
	
	Vertex topRight = Vertex( cornerPoints[ 0 ], color, Vec2() );
	Vertex topLeft = Vertex( cornerPoints[ 1 ], color, Vec2() );
	Vertex bottomLeft = Vertex( cornerPoints[ 2 ], color, Vec2() );
	Vertex bottomRight = Vertex( cornerPoints[ 3 ], color, Vec2() );

	verts.push_back( bottomLeft );
	verts.push_back( bottomRight );
	verts.push_back( topRight );

	verts.push_back( bottomLeft );
	verts.push_back( topLeft );
	verts.push_back( topRight );	
}

void AddVertsForCapsule2D( VertexList& verts, Vec2 boneStart, Vec2 boneEnd, float radius, Rgba8 color )
{
	// Center Block
	AddVertsForLineSegment2D( verts, boneStart, boneEnd, radius, color );

	// First Half Circle
	Vec2 directionFirstSemiCircle = ( boneStart - boneEnd ).GetNormalized();
	float forwardDegreesFirstSemiCircle = Atan2Degrees( directionFirstSemiCircle.y, directionFirstSemiCircle.x );
	AddVertsForSector2D( verts, boneStart, forwardDegreesFirstSemiCircle, 180.f, radius, color );

	// Second Half Circle
	Vec2 directionSecondSemiCircle = ( boneEnd - boneStart ).GetNormalized();
	float forwardDegreesSecondSemiCircle = Atan2Degrees( directionSecondSemiCircle.y, directionSecondSemiCircle.x );
	AddVertsForSector2D( verts, boneEnd, forwardDegreesSecondSemiCircle, 180.f, radius, color );
}

void AddVertsForTriangle2D( VertexList& verts, Vec2 pointA, Vec2 pointB, Vec2 pointC, Rgba8 color )
{
	Vertex vertA = Vertex( pointA, color, Vec2() );
	Vertex vertB = Vertex( pointB, color, Vec2() );
	Vertex vertC = Vertex( pointC, color, Vec2() );

	verts.push_back( vertA );
	verts.push_back( vertB );
	verts.push_back( vertC );
}

void AddVertsForLineSegment2D( VertexList& verts, Vec2 startPoint, Vec2 endPoint, float thickness, Rgba8 color )
{
	// Compute forward and left displacement steps
	Vec2 forwardDisplacement = endPoint - startPoint;
	Vec2 forwardNormal = forwardDisplacement.GetNormalized();
	Vec2 forwardStep = forwardNormal * ( thickness * 0.5f );
	Vec2 leftStep = forwardStep.GetRotatedBy90Degrees();

	// Compute four corner positions
	Vec2 startLeft = startPoint + leftStep;
	Vec2 startRight = startPoint - leftStep;
	Vec2 endLeft = endPoint + leftStep;
	Vec2 endRight = endPoint - leftStep;

	// Create vertexes
	Vertex pointStartLeft = Vertex( startLeft, color, Vec2() );
	Vertex pointStartRight = Vertex( startRight, color, Vec2() );
	Vertex pointEndLeft = Vertex( endLeft, color, Vec2() );
	Vertex pointEndRight = Vertex( endRight, color, Vec2() );

	verts.push_back( pointStartLeft );
	verts.push_back( pointStartRight );
	verts.push_back( pointEndLeft );

	verts.push_back( pointStartRight );
	verts.push_back( pointEndRight );
	verts.push_back( pointEndLeft );
}

void AddVertsForSector2D( VertexList& verts, Vec2 sectorTip, float forwardDegrees, float apertureDegrees, float radius, Rgba8 color )
{
	constexpr int NUM_SIDES = 16; // Each side is a tri
	float degreesPerSide = apertureDegrees / static_cast<float>( NUM_SIDES );
	float halfRadius = radius * 0.5f;

	for( int sideNum = 0; sideNum < NUM_SIDES; sideNum++ )
	{
		// Compute angles
		float startDegrees = degreesPerSide * static_cast<float>( sideNum ) + forwardDegrees - ( apertureDegrees * 0.5f );
		float endDegrees = degreesPerSide * static_cast<float>( sideNum + 1 ) + forwardDegrees - ( apertureDegrees * 0.5f );
		float cosStart = CosDegrees( startDegrees );
		float sinStart = SinDegrees( startDegrees );
		float cosEnd = CosDegrees( endDegrees );
		float sinEnd = SinDegrees( endDegrees );
	
		// Compute start and end positions
		Vec3 startPos = Vec3( sectorTip.x + halfRadius * cosStart, sectorTip.y + halfRadius * sinStart );
		Vec3 endPos = Vec3( sectorTip.x + halfRadius * cosEnd, sectorTip.y + halfRadius * sinEnd );
	
		Vertex centerPoint = Vertex( sectorTip, color, Vec2() ); // Add a parameter for uv cords?
		Vertex startPoint = Vertex( startPos, color, Vec2() );
		Vertex endPoint = Vertex( endPos, color, Vec2() );
	
		verts.push_back( centerPoint );
		verts.push_back( startPoint );
		verts.push_back( endPoint );
	}
}

