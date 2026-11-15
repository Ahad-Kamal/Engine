#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/OBB3.hpp"


//-----------------------------------------------------------------------------------------------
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

		Vertex centerPoint = Vertex( Vec3( discCenter ), color, Vec2() ); // Add a parameter for uv cords?
		Vertex startPoint = Vertex( startPos, color, Vec2() );
		Vertex endPoint = Vertex( endPos, color, Vec2() );

		verts.push_back( centerPoint );
		verts.push_back( startPoint );
		verts.push_back( endPoint );
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertsForRing2D( VertexList& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color )
{
	float halfThickness = 0.5f * thickness;
	float innerRadius = ringRadius - halfThickness;
	float outerRadius = ringRadius + halfThickness;
	constexpr int NUM_SIDES = 32;
	//constexpr int NUM_TRIS = 2 * NUM_SIDES;	// Each side is a trapezoid
	//constexpr int NUM_VERTS = 3 * NUM_TRIS;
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

		// Compute Inner and Outer Positions
		Vec3 innerStartPos = Vec3( ringCenter.x + innerRadius * cosStart, ringCenter.y + innerRadius * sinStart, 0.f );
		Vec3 outerStartPos = Vec3( ringCenter.x + outerRadius * cosStart, ringCenter.y + outerRadius * sinStart, 0.f );
		Vec3 outerEndPos = Vec3( ringCenter.x + outerRadius * cosEnd, ringCenter.y + outerRadius * sinEnd, 0.f );
		Vec3 innerEndPos = Vec3( ringCenter.x + innerRadius * cosEnd, ringCenter.y + innerRadius * sinEnd, 0.f );

		// Trapezoid is made up of two triangles. Triangles are ABC and DEF
		// A is inner end, B is inner start, C is outer start
		// D is inner end, E is outer start, F is outer end

		Vertex vertA = Vertex( innerEndPos, color, Vec2() );
		Vertex vertB = Vertex( innerStartPos, color, Vec2() );
		Vertex vertC = Vertex( outerStartPos, color, Vec2() );

		Vertex vertD = Vertex( innerEndPos, color, Vec2() );
		Vertex vertE = Vertex( outerStartPos, color, Vec2() );
		Vertex vertF = Vertex( outerEndPos, color, Vec2() );

		verts.push_back( vertA );
		verts.push_back( vertB );
		verts.push_back( vertC );

		verts.push_back( vertD );
		verts.push_back( vertE );
		verts.push_back( vertF );
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertsForAABB2D( VertexList& verts, AABB2 const& alignedBox, Rgba8 color, Vec2 uvMins, Vec2 uvMaxs )
{
	// Bottom Left Point
	Vec3 bottomLeftPosition = Vec3( alignedBox.m_mins.x, alignedBox.m_mins.y );
	Vertex bottomLeft = Vertex( bottomLeftPosition, color, uvMins );

	// Bottom Right Point
	Vec3 bottomRightPosition = Vec3( alignedBox.m_maxs.x, alignedBox.m_mins.y );
	Vec2 bottomRightUV = Vec2( alignedBox.m_maxs.x, alignedBox.m_mins.y );
	Vertex bottomRight = Vertex( bottomRightPosition, color, Vec2( uvMaxs.x, uvMins.y ) );

	// Top Left Point
	Vec3 topLeftPosition = Vec3( alignedBox.m_mins.x, alignedBox.m_maxs.y );
	Vec2 topLeftUV = Vec2( alignedBox.m_mins.x, alignedBox.m_maxs.y );
	Vertex topLeft = Vertex( topLeftPosition, color, Vec2( uvMins.x, uvMaxs.y ) );

	// Top Right Point
	Vec3 topRightPosition = Vec3( alignedBox.m_maxs.x, alignedBox.m_maxs.y );
	Vertex topRight = Vertex( topRightPosition, color, uvMaxs );

	verts.push_back( bottomLeft );
	verts.push_back( bottomRight );
	verts.push_back( topRight );

	verts.push_back( bottomLeft );
	verts.push_back( topRight );
	verts.push_back( topLeft );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForAABB2D( VertexList& verts, AABB2 const& alignedBox, Rgba8 color, AABB2 const& uvCoords )
{
	// Bottom Left Point
	Vec3 bottomLeftPosition = Vec3( alignedBox.m_mins.x, alignedBox.m_mins.y );
	Vertex bottomLeft = Vertex( bottomLeftPosition, color, uvCoords.m_mins );

	// Bottom Right Point
	Vec3 bottomRightPosition = Vec3( alignedBox.m_maxs.x, alignedBox.m_mins.y );
	Vec2 bottomRightUV = Vec2( alignedBox.m_maxs.x, alignedBox.m_mins.y );
	Vertex bottomRight = Vertex( bottomRightPosition, color, Vec2( uvCoords.m_maxs.x, uvCoords.m_mins.y ) );

	// Top Left Point
	Vec3 topLeftPosition = Vec3( alignedBox.m_mins.x, alignedBox.m_maxs.y );
	Vec2 topLeftUV = Vec2( alignedBox.m_mins.x, alignedBox.m_maxs.y );
	Vertex topLeft = Vertex( topLeftPosition, color, Vec2( uvCoords.m_mins.x, uvCoords.m_maxs.y ) );

	// Top Right Point
	Vec3 topRightPosition = Vec3( alignedBox.m_maxs.x, alignedBox.m_maxs.y );
	Vertex topRight = Vertex( topRightPosition, color, uvCoords.m_maxs );

	verts.push_back( bottomLeft );
	verts.push_back( bottomRight );
	verts.push_back( topRight );

	verts.push_back( bottomLeft );
	verts.push_back( topRight );
	verts.push_back( topLeft );
}

//-----------------------------------------------------------------------------------------------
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
	verts.push_back( topRight );	
	verts.push_back( topLeft );
}

//-----------------------------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------------------------
void AddVertsForTriangle2D( VertexList& verts, Vec2 pointA, Vec2 pointB, Vec2 pointC, Rgba8 color )
{
	Vertex vertA = Vertex( pointA, color, Vec2() );
	Vertex vertB = Vertex( pointB, color, Vec2() );
	Vertex vertC = Vertex( pointC, color, Vec2() );

	verts.push_back( vertA );
	verts.push_back( vertB );
	verts.push_back( vertC );
}

//-----------------------------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------------------------
void AddVertsForArrow2D( VertexList& verts, Vec2 tailPos, Vec2 tipPos, float thinkness, float arrowRadius, Rgba8 color )
{
	Vec2 tailToTip = tipPos - tailPos;
	float taiLToTipDist = tailToTip.GetLength();
	Vec2 tailToTipNormal = tailToTip.GetNormalized();
	Vec2 lineEndPos = ( tailToTipNormal * ( taiLToTipDist - arrowRadius ) ) + tailPos;

	AddVertsForLineSegment2D( verts, tailPos, lineEndPos, thinkness, color );

	Vec2 trianglePointA = tipPos;
	Vec2 trianglePointB = ( tailToTipNormal.GetRotatedBy90Degrees() * arrowRadius ) + lineEndPos;
	Vec2 trianglePointC = ( tailToTipNormal.GetRotatedByMinus90Degrees() * arrowRadius ) + lineEndPos;

	AddVertsForTriangle2D( verts, trianglePointA, trianglePointB, trianglePointC, color );
}

//-----------------------------------------------------------------------------------------------
void TransformVertexArray3D( VertexList& verts, Mat44 const& transform )
{
	for( unsigned int vertIndex = 0; vertIndex < verts.size(); vertIndex++ )
	{
		Vec3& pos = verts[vertIndex].m_position;
		pos = transform.TransformPosition3D( pos );
	}
}

//-----------------------------------------------------------------------------------------------
void RotateVertexArrayNormals3D( VertexList& verts, [[maybe_unused]] Mat44 const& rotationMatrix )
{
	for( unsigned int vertIndex = 0; vertIndex < verts.size(); vertIndex++ )
	{
		// Note: I made not need this function at all actually
		/*Vec3& normal = verts[ vertIndex ].m_normal;
		normal = rotationMatrix.TransformPosition3D( normal );

		Vec3& tangent = verts[ vertIndex ].m_tangent;
		tangent = rotationMatrix.TransformPosition3D( tangent );

		Vec3& bitangent = verts[ vertIndex ].m_bitangent;
		bitangent = rotationMatrix.TransformPosition3D( bitangent );*/
	}
}

//-----------------------------------------------------------------------------------------------
AABB2 GetVertexBounds2D( const VertexList& verts )
{
	Vec2 mins = Vec2( verts[ 0 ].m_position );
	Vec2 maxs = Vec2( verts[ 0 ].m_position );

	for( unsigned int vertIndex = 1; vertIndex < verts.size(); vertIndex++ )
	{
		Vec2 vertPos = Vec2( verts[ vertIndex ].m_position );
		if( vertPos.x < mins.x )
		{
			mins.x = vertPos.x;
		}
		else if( vertPos.x > maxs.x )
		{
			maxs.x = vertPos.x;
		}
		if( vertPos.y < mins.y )
		{
			mins.y = vertPos.y;
		}
		else if( vertPos.y > maxs.y )
		{
			maxs.y = vertPos.y;
		}
	}

	return AABB2( mins, maxs );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForQuad3D( VertexList& verts, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	// TO-DO: Add tangent and bitangent
	Vec3 normal = CrossProduct3D( ( bottomRight - bottomLeft ), ( topLeft - bottomLeft ) ).GetNormalized();
	Vec3 tangent = ( bottomRight - bottomLeft ).GetNormalized();
	Vec3 bitangent = ( topLeft - bottomLeft ).GetNormalized();

	Vertex bL = Vertex( bottomLeft, color, UVs.m_mins, tangent, bitangent, normal );
	Vertex bR = Vertex( bottomRight, color, Vec2( UVs.m_maxs.x, UVs.m_mins.y ), tangent, bitangent, normal );
	Vertex tR = Vertex( topRight, color, UVs.m_maxs, tangent, bitangent, normal );
	Vertex tL = Vertex( topLeft, color, Vec2( UVs.m_mins.x, UVs.m_maxs.y ), tangent, bitangent, normal );

	verts.push_back( bL );
	verts.push_back( bR );
	verts.push_back( tR );

	verts.push_back( bL );
	verts.push_back( tR );
	verts.push_back( tL );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForQuad3D( VertexList& verts, IndexList& indexes, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	Vec3 normal = CrossProduct3D( ( bottomRight - bottomLeft ), ( topLeft - bottomLeft) ).GetNormalized();
	Vec3 tangent = ( bottomRight - bottomLeft ).GetNormalized();
	Vec3 bitangent = ( topLeft - bottomLeft ).GetNormalized();

	Vertex bL = Vertex( bottomLeft, color, UVs.m_mins, tangent, bitangent, normal );
	Vertex bR = Vertex( bottomRight, color, Vec2( UVs.m_maxs.x, UVs.m_mins.y ), tangent, bitangent, normal );
	Vertex tR = Vertex( topRight, color, UVs.m_maxs, tangent, bitangent, normal );
	Vertex tL = Vertex( topLeft, color, Vec2( UVs.m_mins.x, UVs.m_maxs.y), tangent, bitangent, normal );

	unsigned int startIndex = static_cast<unsigned int>( verts.size() );

	verts.push_back( bL );
	unsigned int bLVertIndex = startIndex;
	verts.push_back( bR );
	unsigned int bRVertIndex = startIndex + 1;
	verts.push_back( tR );
	unsigned int tRVertIndex = startIndex + 2;
	verts.push_back( tL );
	unsigned int tLVertIndex = startIndex + 3;

	indexes.push_back( bLVertIndex );
	indexes.push_back( bRVertIndex );
	indexes.push_back( tRVertIndex );
	indexes.push_back( bLVertIndex );
	indexes.push_back( tRVertIndex );
	indexes.push_back( tLVertIndex );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForDoubleQuad3D( VertexList& verts, IndexList& indexes, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	// TO-DO: Add tangent and bitangent
	Vec3 bottomMiddle = ( ( bottomRight - bottomLeft ) * 0.5f ) + bottomLeft;
	Vec3 topMiddle = ( ( topRight - topLeft ) * 0.5f ) + topLeft;
	Vec2 bottomMiddleUVs = Vec2( UVs.GetCenter().x, UVs.m_mins.y );
	Vec2 topMiddleUVs = Vec2( UVs.GetCenter().x, UVs.m_maxs.y );

	Vec3 normal = CrossProduct3D( ( bottomRight - bottomLeft ), ( topLeft - bottomLeft ) ).GetNormalized();
	Vec3 rightNormal = normal.GetRotated90DegreesAboutZ();
	Vec3 leftNormal = -rightNormal;

	Vertex bL = Vertex( bottomLeft, color, UVs.m_mins, Vec3(), Vec3(), leftNormal );
	Vertex bM = Vertex( bottomMiddle, color, bottomMiddleUVs, Vec3(), Vec3(), normal );
	Vertex bR = Vertex( bottomRight, color, Vec2( UVs.m_maxs.x, UVs.m_mins.y ), Vec3(), Vec3(), rightNormal );
	Vertex tR = Vertex( topRight, color, UVs.m_maxs, Vec3(), Vec3(), rightNormal );
	Vertex tM = Vertex( topMiddle, color, topMiddleUVs, Vec3(), Vec3(), normal );
	Vertex tL = Vertex( topLeft, color, Vec2( UVs.m_mins.x, UVs.m_maxs.y ), Vec3(), Vec3(), leftNormal );

	verts.push_back( bL );
	verts.push_back( bM );
	verts.push_back( tM );

	verts.push_back( bL );
	verts.push_back( tM );
	verts.push_back( tL );

	verts.push_back( bM );
	verts.push_back( bR );
	verts.push_back( tR );

	verts.push_back( bM );
	verts.push_back( tR );
	verts.push_back( tM );

	indexes.push_back( 0 );
	indexes.push_back( 1 );
	indexes.push_back( 2 );
	indexes.push_back( 3 );
	indexes.push_back( 4 );
	indexes.push_back( 5 );
	indexes.push_back( 6 );
	indexes.push_back( 7 );
	indexes.push_back( 8 );
	indexes.push_back( 9 );
	indexes.push_back( 10 );
	indexes.push_back( 11 );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForCube( VertexList& verts, const AABB3& bounds, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2 UVs /*= AABB2::ZERO_TO_ONE */ )
{
	// +X Face
	AddVertsForQuad3D( verts, Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z ), Vec3( bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z ), bounds.m_maxs, Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z ), color, UVs );
	// -X Face
	AddVertsForQuad3D( verts, Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z ), bounds.m_mins, Vec3( bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z ), Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z ), color, UVs );
	// +Y Face
	AddVertsForQuad3D( verts, Vec3( bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z ), Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z ), Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z ), bounds.m_maxs, color, UVs );
	// -Y Face
	AddVertsForQuad3D( verts, bounds.m_mins, Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z ), Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z ), Vec3( bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z ), color, UVs );
	// +Z Face
	AddVertsForQuad3D( verts, Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z ), Vec3( bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z ), Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z ), bounds.m_maxs, color, UVs );
	// -Z Face
	AddVertsForQuad3D( verts, Vec3( bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z ), Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z ), bounds.m_mins, Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z ), color, UVs );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForCube( VertexList& verts, IndexList& indexes, AABB3 const& bounds, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2 UVs /*= AABB2::ZERO_TO_ONE */ )
{
	// +X Face
	AddVertsForQuad3D( verts, indexes, Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z ), Vec3( bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z ), bounds.m_maxs, Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z ), color, UVs );
	// -X Face
	AddVertsForQuad3D( verts, indexes, Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z ), bounds.m_mins, Vec3( bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z ), Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z ), color, UVs );
	// +Y Face
	AddVertsForQuad3D( verts, indexes, Vec3( bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z ), Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z ), Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z ), bounds.m_maxs, color, UVs );
	// -Y Face
	AddVertsForQuad3D( verts, indexes, bounds.m_mins, Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z ), Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z ), Vec3( bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z ), color, UVs );
	// +Z Face
	AddVertsForQuad3D( verts, indexes, Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z ), Vec3( bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z ), Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z ), bounds.m_maxs, color, UVs );
	// -Z Face
	AddVertsForQuad3D( verts, indexes, Vec3( bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z ), Vec3( bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z ), bounds.m_mins, Vec3( bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z ), color, UVs );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForOBB3( VertexList& verts, const OBB3& bounds, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2 UVs /*= AABB2::ZERO_TO_ONE */ )
{
	Vec3 cornerPoints[ 8 ];
	bounds.GetCornerPoints( cornerPoints );

	// +X Face
	AddVertsForQuad3D( verts, cornerPoints[ 0 ], cornerPoints[ 1 ], cornerPoints[ 2 ], cornerPoints[ 3 ], color, UVs);
	// -X Face
	AddVertsForQuad3D( verts, cornerPoints[ 4 ], cornerPoints[ 5 ], cornerPoints[ 6 ], cornerPoints[ 7 ], color, UVs);
	// +Y Face
	AddVertsForQuad3D( verts, cornerPoints[ 1 ], cornerPoints[ 4 ], cornerPoints[ 7 ], cornerPoints[ 2 ], color, UVs);
	// -Y Face
	AddVertsForQuad3D( verts, cornerPoints[ 5 ], cornerPoints[ 0 ], cornerPoints[ 3 ], cornerPoints[ 6 ], color, UVs);
	// +Z Face
	AddVertsForQuad3D( verts, cornerPoints[ 7 ], cornerPoints[ 6 ], cornerPoints[ 3 ], cornerPoints[ 2 ], color, UVs);
	// -Z Face
	AddVertsForQuad3D( verts, cornerPoints[ 1 ], cornerPoints[ 0 ], cornerPoints[ 5 ], cornerPoints[ 4 ], color, UVs);
}

//-----------------------------------------------------------------------------------------------
void AddVertsForOBB3( VertexList& verts, IndexList& indexes, OBB3& bounds, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2 UVs /*= AABB2::ZERO_TO_ONE */ )
{
	Vec3 cornerPoints[ 8 ];
	bounds.GetCornerPoints( cornerPoints );

	// +X Face
	AddVertsForQuad3D( verts, indexes, cornerPoints[ 0 ], cornerPoints[ 1 ], cornerPoints[ 2 ], cornerPoints[ 3 ], color, UVs );
	// -X Face
	AddVertsForQuad3D( verts, indexes, cornerPoints[ 4 ], cornerPoints[ 5 ], cornerPoints[ 6 ], cornerPoints[ 7 ], color, UVs );
	// +Y Face
	AddVertsForQuad3D( verts, indexes, cornerPoints[ 1 ], cornerPoints[ 4 ], cornerPoints[ 7 ], cornerPoints[ 2 ], color, UVs );
	// -Y Face
	AddVertsForQuad3D( verts, indexes, cornerPoints[ 5 ], cornerPoints[ 0 ], cornerPoints[ 3 ], cornerPoints[ 6 ], color, UVs );
	// +Z Face
	AddVertsForQuad3D( verts, indexes, cornerPoints[ 7 ], cornerPoints[ 6 ], cornerPoints[ 3 ], cornerPoints[ 2 ], color, UVs );
	// -Z Face
	AddVertsForQuad3D( verts, indexes, cornerPoints[ 1 ], cornerPoints[ 0 ], cornerPoints[ 5 ], cornerPoints[ 4 ], color, UVs );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForSphere( VertexList& verts, const Vec3& center, float radius, int numSlices /*= 32*/, int numStacks /*= 16*/, const Rgba8& color /*= Rgba8::WHITE*/, [[maybe_unused]] const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	// TO-DO: Add normal, tangent, and bitangent
	float degreesPerStack = 180 / static_cast<float>( numStacks );
	float degreesPerSlice = 360 / static_cast<float>( numSlices );

	for( int stack = 0; stack < numStacks; stack++ )
	{
		for( int slice = 0; slice < numSlices; slice++ )
		{
			float leftDegrees = slice * degreesPerSlice;
			float rightDegrees = ( slice + 1 ) * degreesPerSlice;
			float bottomDegrees = ( stack * degreesPerStack ) - 90.f;
			float topDegrees = ( ( stack + 1 ) * degreesPerStack ) - 90.f;

			Vec3 bottomLeft = center + Vec3::MakeFromPolarDegrees( bottomDegrees, leftDegrees, radius );
			Vec3 bottomRight = center + Vec3::MakeFromPolarDegrees( bottomDegrees, rightDegrees, radius );
			Vec3 topRight =	center + Vec3::MakeFromPolarDegrees( topDegrees, rightDegrees, radius );
			Vec3 topLeft = center + Vec3::MakeFromPolarDegrees( topDegrees, leftDegrees, radius );

			float bottomV = 1.f - static_cast<float>( stack ) / static_cast<float>( numStacks );
			float topV = 1.f - ( static_cast<float>( stack + 1 ) ) / static_cast<float>( numStacks );
			float leftU = static_cast<float>( slice ) / static_cast<float>( numSlices );
			float rightU = ( static_cast<float>( slice + 1 ) ) / static_cast<float>( numSlices );

			if( stack == numStacks - 1 )
			{
				verts.push_back( Vertex( bottomLeft, color, Vec2( leftU, bottomV ) ) );
				verts.push_back( Vertex( topRight, color, Vec2( rightU, topV ) ) );
				verts.push_back( Vertex( bottomRight, color, Vec2( rightU, bottomV ) ) );

			}
			else if( stack == 0 )
			{
				verts.push_back( Vertex( bottomLeft, color, Vec2( leftU, bottomV ) ) );
				verts.push_back( Vertex( topLeft, color, Vec2( leftU, topV ) ) );
				verts.push_back( Vertex( topRight, color, Vec2( rightU, topV ) ) );
			}
			else
			{
				verts.push_back( Vertex( bottomLeft, color, Vec2( leftU, bottomV ) ) );
				verts.push_back( Vertex( topRight, color, Vec2( rightU, topV ) ) );
				verts.push_back( Vertex( bottomRight, color, Vec2( rightU, bottomV ) ) );

				verts.push_back( Vertex( bottomLeft, color, Vec2( leftU, bottomV ) ) );
				verts.push_back( Vertex( topLeft, color, Vec2( leftU, topV ) ) );
				verts.push_back( Vertex( topRight, color, Vec2( rightU, topV ) ) );
			}	
		}
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertsForSphere( VertexList& verts, IndexList& indexes, const Vec3& center, float radius, int numSlices /*= 32*/, int numStacks /*= 16*/, const Rgba8& color /*= Rgba8::WHITE*/, [[maybe_unused]] const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	float degreesPerStack = 180 / static_cast<float>( numStacks );
	float degreesPerSlice = 360 / static_cast<float>( numSlices );
	int stride = numSlices + 1;
	int startingIndex = static_cast<int>( verts.size() );

	// Add verts
	for( int stack = 0; stack <= numStacks; stack++ )
	{
		for( int slice = 0; slice <= numSlices; slice++ )
		{
			float leftDegrees = slice * degreesPerSlice;
			float rightDegrees = ( slice + 1 ) * degreesPerSlice;
			float bottomDegrees = ( stack * degreesPerStack ) - 90.f;
			float topDegrees = ( ( stack + 1 ) * degreesPerStack ) - 90.f;

			Vec3 bottomLeft = center + Vec3::MakeFromPolarDegrees( bottomDegrees, leftDegrees, radius );
			Vec3 bottomRight = center + Vec3::MakeFromPolarDegrees( bottomDegrees, rightDegrees, radius );
			Vec3 topLeft = center + Vec3::MakeFromPolarDegrees( topDegrees, leftDegrees, radius );

			float bottomV = 1.f - static_cast<float>( stack ) / static_cast<float>( numStacks );
			float leftU = static_cast<float>( slice ) / static_cast<float>( numSlices );

			Vec3 bottomLeftNormal = ( bottomLeft - center ).GetNormalized();
			Vec3 tangent = ( bottomRight - bottomLeft ).GetNormalized();
			Vec3 bitangent = ( bottomLeft - topLeft ).GetNormalized();
			verts.push_back( Vertex( bottomLeft, color, Vec2( leftU, bottomV ), tangent, bitangent, bottomLeftNormal ) );
		}
	}
	// Add indexes
	for( int stack = 0; stack < numStacks; stack++ )
	{
		for( int slice = 0; slice < numSlices; slice++ )
		{
 			int bLVertIndex = ( stack * stride ) + slice + startingIndex;
			int bRVertIndex = bLVertIndex + 1;
			int tRVertIndex = bLVertIndex + stride + 1;
			int tLVertIndex = bLVertIndex + stride;

			if( stack == numStacks - 1 )
			{
				indexes.push_back( bLVertIndex );
				indexes.push_back( tRVertIndex );
				indexes.push_back( bRVertIndex );
			}
			else if( stack == 0 )
			{
				indexes.push_back( bLVertIndex );
				indexes.push_back( tLVertIndex );
				indexes.push_back( tRVertIndex );
			}
			else
			{
				indexes.push_back( bLVertIndex );
				indexes.push_back( tRVertIndex );
				indexes.push_back( bRVertIndex );
				indexes.push_back( bLVertIndex );
				indexes.push_back( tLVertIndex );
				indexes.push_back( tRVertIndex );
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertsForCylinder3D( VertexList& verts, const Vec3& start, const Vec3& end, float radius, int numSlices /*= 32 */, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2& UVs /*= AABB2::ZERO_TO_ONE*/ )
{
	// TO-DO: Add normal, tangent, and bitangent
	Mat44 lookAtMatrix = Mat44::MakeLookAtTransform( start, end );
	float degreesPerSlice = 360.f / static_cast<float>( numSlices );

	for( int sliceNum = 0; sliceNum < numSlices; sliceNum++ )
	{
		float leftDegrees = degreesPerSlice * static_cast<float>( sliceNum );
		float rightDegrees = degreesPerSlice * static_cast<float>( sliceNum + 1 );

		float leftDegCos = CosDegrees( leftDegrees );
		float leftDegSin = SinDegrees( leftDegrees );
		float rightDegCos = CosDegrees( rightDegrees );
		float rightDegSin = SinDegrees( rightDegrees );

		Vec3 left = ( radius * leftDegCos * lookAtMatrix.GetJBasis3D() ) + ( radius * leftDegSin * lookAtMatrix.GetKBasis3D() );
		Vec3 right = ( radius * rightDegCos * lookAtMatrix.GetJBasis3D() ) + ( radius * rightDegSin * lookAtMatrix.GetKBasis3D() );

		Vertex bottomCenter = Vertex( start, color, Vec2() );
		Vertex topCenter = Vertex( end, color, Vec2() );
		Vertex bottomLeft = Vertex( Vec3( start + left ), color, Vec2() );
		Vertex bottomRight = Vertex( Vec3( start + right ), color, Vec2() );
		Vertex topLeft = Vertex( Vec3( end + left ), color, Vec2() );
		Vertex topRight = Vertex( Vec3( end + right ), color, Vec2() );

		// Cap UVs
		float leftU = leftDegCos;
		leftU = RangeMapClamped( leftU, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x );
		float leftV = leftDegSin;
		leftV = RangeMapClamped( leftV, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y );
		float rightU = rightDegCos;
		rightU = RangeMapClamped( rightU, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x );
		float rightV = rightDegSin;
		rightV = RangeMapClamped( rightV, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y );

		topCenter.m_uvTexCoords = UVs.GetCenter();
		topLeft.m_uvTexCoords = Vec2( leftU, leftV );
		topRight.m_uvTexCoords = Vec2( rightU, rightV );

		bottomCenter.m_uvTexCoords = UVs.GetCenter();
		bottomLeft.m_uvTexCoords = Vec2( leftU, 1.f - leftV );
		bottomRight.m_uvTexCoords = Vec2( rightU, 1.f - rightV );

		// Bottom
		verts.push_back( bottomCenter );
		verts.push_back( bottomRight );
		verts.push_back( bottomLeft );

		// Top
		verts.push_back( topCenter );
		verts.push_back( topLeft );
		verts.push_back( topRight );

		// Side UVs
		leftU = static_cast<float>( sliceNum ) / static_cast<float>( numSlices );
		rightU = static_cast<float>( sliceNum + 1 ) / static_cast<float>( numSlices );

		bottomLeft.m_uvTexCoords = Vec2( leftU, 0.f );
		topLeft.m_uvTexCoords = Vec2( leftU, 1.f );
		bottomRight.m_uvTexCoords = Vec2( rightU, 0.f );
		topRight.m_uvTexCoords = Vec2( rightU, 1.f );

		// Side
		verts.push_back( bottomLeft );
		verts.push_back( bottomRight );
		verts.push_back( topRight );

		verts.push_back( bottomLeft );
		verts.push_back( topRight );
		verts.push_back( topLeft );
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertsForCylinder3D( VertexList& verts, IndexList& indexes, const Vec3& start, const Vec3& end, float radius, int numSlices /*= 32*/, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	Mat44 lookAtMatrix = Mat44::MakeLookAtTransform( start, end );
	Vec3 lookAtIBasis = lookAtMatrix.GetIBasis3D();
	float degreesPerSlice = 360.f / static_cast<float>( numSlices );

	Vertex bottomCenter = Vertex( start, color, Vec2() );
	Vertex topCenter = Vertex( end, color, Vec2() );

	bottomCenter.m_uvTexCoords = UVs.GetCenter();
	bottomCenter.m_normal = Vec3( 0.f, 0.f, -1.f );
	bottomCenter.m_tangent = Vec3( -1.f, 0.f, 0.f );
	bottomCenter.m_bitangent = Vec3( 0.f, -1.f, 0.f );

	topCenter.m_uvTexCoords = UVs.GetCenter();
	topCenter.m_normal = Vec3( 0.f, 0.f, 1.f );
	topCenter.m_tangent = Vec3( 1.f, 0.f, 0.f );
	topCenter.m_bitangent = Vec3( 0.f, 1.f, 0.f );

	int stride = 4;
	int startingIndex = static_cast<int>( verts.size() );

	verts.push_back( bottomCenter );
	verts.push_back( topCenter );

	int bCVertIndex = startingIndex;
	int tCVertIndex = startingIndex + 1;

	// Add verts
	for( int slice = 0; slice <= numSlices; slice++ )
	{
		float leftDegrees = degreesPerSlice * static_cast<float>( slice );
		float leftDegCos = CosDegrees( leftDegrees );
		float leftDegSin = SinDegrees( leftDegrees );

		float rightDegrees = degreesPerSlice * static_cast<float>( slice + 1 );
		float rightDegCos = CosDegrees( rightDegrees );
		float rightDegSin = SinDegrees( rightDegrees );

		Vec3 left = ( radius * leftDegCos * lookAtMatrix.GetJBasis3D() ) + ( radius * leftDegSin * lookAtMatrix.GetKBasis3D() );
		Vec3 right = ( radius * rightDegCos * lookAtMatrix.GetJBasis3D() ) + ( radius * rightDegSin * lookAtMatrix.GetKBasis3D() );

		Vertex bottomLeft = Vertex( Vec3( start + left ), color, Vec2() );
		Vertex topLeft = Vertex( Vec3( end + left ), color, Vec2() );

		// Cap UVs
		float leftU = leftDegCos;
		leftU = RangeMapClamped( leftU, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x );
		float leftV = leftDegSin;
		leftV = RangeMapClamped( leftV, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y );

		topLeft.m_uvTexCoords = Vec2( leftU, leftV );
		bottomLeft.m_uvTexCoords = Vec2( leftU, 1.f - leftV );

		// TO-DO: Add tangent and biTangent
		// Bottom
		bottomLeft.m_normal = Vec3( 0.f, 0.f, -1.f ) * -lookAtIBasis;
		bottomLeft.m_tangent = Vec3( -1.f, 0.f, 0.f );
		bottomLeft.m_bitangent = Vec3( 0.f, -1.f, 0.f );
		verts.push_back( bottomLeft );

		// Top
		topLeft.m_normal = Vec3( 0.f, 0.f, 1.f ) * lookAtIBasis;
		topLeft.m_tangent = Vec3( 1.f, 0.f, 0.f );
		topLeft.m_bitangent = Vec3( 0.f, 1.f, 0.f );
		verts.push_back( topLeft );

		// Side UVs
		leftU = static_cast<float>( slice ) / static_cast<float>( numSlices );

		bottomLeft.m_uvTexCoords = Vec2( leftU, 0.f );
		topLeft.m_uvTexCoords = Vec2( leftU, 1.f );

		// Side
		Vec3 sideNormal = left.GetNormalized();
		Vec3 sideTangent = ( ( start + right ) - ( start + left ) ).GetNormalized();
		Vec3 sideBitangent = lookAtIBasis;

		bottomLeft.m_normal = sideNormal;
		bottomLeft.m_tangent = sideTangent;
		bottomLeft.m_bitangent = sideBitangent;
		topLeft.m_normal = sideNormal;
		topLeft.m_tangent = sideTangent;
		topLeft.m_bitangent = sideBitangent;

		verts.push_back( bottomLeft );
		verts.push_back( topLeft );
	}
	// Add indexes
	for( int slice = 0; slice < numSlices; slice++ )
	{
		// Bottom Cap
		int capBLIndex = ( slice * stride ) + 2 + bCVertIndex;
		int	capBRIndex = capBLIndex + stride;

		indexes.push_back( bCVertIndex );
		indexes.push_back( capBRIndex );
		indexes.push_back( capBLIndex );

		// Top Cap
		int capTLIndex = capBLIndex + 1;
		int capTRIndex = capTLIndex + stride;

		indexes.push_back( tCVertIndex );
		indexes.push_back( capTLIndex );
		indexes.push_back( capTRIndex );

		// Side
		int sideBLIndex = ( slice * stride ) + stride + bCVertIndex;
		int sideTLIndex = sideBLIndex + 1;
		int sideBRIndex = sideBLIndex + stride;
		int sideTRIndex = sideBRIndex + 1;

		indexes.push_back( sideBLIndex );
		indexes.push_back( sideBRIndex );
		indexes.push_back( sideTRIndex );
		indexes.push_back( sideBLIndex );
		indexes.push_back( sideTRIndex );
		indexes.push_back( sideTLIndex );
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertsForCone3D( VertexList& verts, const Vec3& start, const Vec3& end, float radius, int numSlices /*= 32 */, const Rgba8& color /*= Rgba8::WHITE*/, [[maybe_unused]] const AABB2& UVs /*= AABB2::ZERO_TO_ONE*/ )
{
	Mat44 lookAtMatrix = Mat44::MakeLookAtTransform( start, end );
	float degreesPerSlice = 360.f / static_cast<float>( numSlices );

	for( int sliceNum = 0; sliceNum < numSlices; sliceNum++ )
	{
		float leftDegrees = degreesPerSlice * static_cast<float>( sliceNum );
		float rightDegrees = degreesPerSlice * static_cast<float>( sliceNum + 1 );

		Vec3 left = ( radius * CosDegrees( leftDegrees ) * lookAtMatrix.GetJBasis3D() ) + ( radius * SinDegrees( leftDegrees ) * lookAtMatrix.GetKBasis3D() );
		Vec3 right = ( radius * CosDegrees( rightDegrees ) * lookAtMatrix.GetJBasis3D() ) + ( radius * SinDegrees( rightDegrees ) * lookAtMatrix.GetKBasis3D() );

		Vertex bottomCenter = Vertex( start, color, Vec2() );
		Vertex point = Vertex( end, color, Vec2() );
		Vertex bottomLeft = Vertex( Vec3( start + left ), color, Vec2() );
		Vertex bottomRight = Vertex( Vec3( start + right ), color, Vec2() );

		// Bottom
		verts.push_back( bottomCenter );
		verts.push_back( bottomRight );
		verts.push_back( bottomLeft );

		// Side
		verts.push_back( bottomLeft );
		verts.push_back( bottomRight );
		verts.push_back( point );
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertsForArrow3D( VertexList& verts, const Vec3& start, const Vec3& end, float radius, int numSlices /*= 32 */, const Rgba8& color /*= Rgba8::WHITE*/ )
{
	Vec3 halfwayPoint = ( start + end ) * 0.5f;
	float halfRadius = radius * 0.5f;

	AddVertsForCylinder3D( verts, start, halfwayPoint, halfRadius, numSlices, color );
	AddVertsForCone3D( verts, halfwayPoint, end, radius, numSlices, color );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForArrow3D( VertexList& verts, Vec3 const& start, Vec3 const& midpoint, Vec3 const& end, float radius, int numSlices /*= 32*/, Rgba8 const& rodColor /*= Rgba8::WHITE */, Rgba8 const& coneColor /*= Rgba8::WHITE*/ )
{
	float halfRadius = radius * 0.5f;

	AddVertsForCylinder3D( verts, start, midpoint, halfRadius, numSlices, rodColor );
	AddVertsForCone3D( verts, midpoint, end, radius, numSlices, coneColor );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForBone( VertexList& verts, IndexList& indexes, const Vec3& start, const Vec3& end, float thickness, const Rgba8& color /*= Rgba8::WHITE*/, [[maybe_unused]] const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	int startingIndex = static_cast<int>( verts.size() );

	// Start and End Points
	Vertex startPoint = Vertex( start, color, Vec2() );
	Vertex endPoint = Vertex( end, color, Vec2() );

	// Calculate base center position
	float length = GetDistance3D( start, end );
	Vec3 startToEnd = ( end - start ).GetNormalized();
	float baseLength = length * 0.1f;
	Vec3 basePoint = ( startToEnd * baseLength ) + start;
	float halfThickness = thickness * 0.5f;

	// Calculate base points
	Mat44 lookAtMatrix = Mat44::MakeLookAtTransform( start, end );
	Vec3 lookAtJBasis = lookAtMatrix.GetJBasis3D();
	Vec3 lookAtKBasis = lookAtMatrix.GetKBasis3D();

	Vec3 basePointBackLeft = basePoint + ( halfThickness * lookAtJBasis ) + ( -halfThickness * lookAtKBasis );
	Vec3 basePointBackRight = basePoint + ( -halfThickness * lookAtJBasis ) + ( -halfThickness * lookAtKBasis );
	Vec3 basePointFrontLeft = basePoint + ( halfThickness * lookAtJBasis ) + ( halfThickness * lookAtKBasis );
	Vec3 basePointFrontRight = basePoint + ( -halfThickness * lookAtJBasis ) + ( halfThickness * lookAtKBasis );

	Vertex backLeftVert = Vertex( basePointBackLeft, color, Vec2() );
	Vertex backRightVert = Vertex( basePointBackRight, color, Vec2() );
	Vertex frontLeftVert = Vertex( basePointFrontLeft, color, Vec2() );
	Vertex frontRightVert = Vertex( basePointFrontRight, color, Vec2() );

	// Push back verts
	verts.push_back( startPoint ); // startingIndex
	verts.push_back( backLeftVert ); // startingIndex + 1
	verts.push_back( backRightVert ); // startingIndex + 2
	verts.push_back( frontLeftVert ); // startingIndex + 3
	verts.push_back( frontRightVert ); // startingIndex + 4
	verts.push_back( endPoint ); // startingIndex + 5

	// Push back indices
	int backLeftIndex = startingIndex + 1;
	int backRightIndex = startingIndex + 2;
	int frontLeftIndex = startingIndex + 3;
	int frontRightIndex = startingIndex + 4;
	int endingIndex = startingIndex + 5;

	indexes.push_back( startingIndex );
	indexes.push_back( backRightIndex );
	indexes.push_back( backLeftIndex );

	indexes.push_back( startingIndex );
	indexes.push_back( frontRightIndex );
	indexes.push_back( backRightIndex );

	indexes.push_back( startingIndex );
	indexes.push_back( frontLeftIndex );
	indexes.push_back( frontRightIndex );

	indexes.push_back( startingIndex );
	indexes.push_back( backLeftIndex );
	indexes.push_back( frontLeftIndex );

	indexes.push_back( backLeftIndex );
	indexes.push_back( backRightIndex );
	indexes.push_back( frontRightIndex );

	indexes.push_back( backLeftIndex );
	indexes.push_back( frontRightIndex );
	indexes.push_back( frontLeftIndex );

	indexes.push_back( endingIndex );
	indexes.push_back( backLeftIndex );
	indexes.push_back( backRightIndex );

	indexes.push_back( endingIndex );
	indexes.push_back( backRightIndex );
	indexes.push_back( frontRightIndex );

	indexes.push_back( endingIndex );
	indexes.push_back( frontRightIndex );
	indexes.push_back( frontLeftIndex );

	indexes.push_back( endingIndex );
	indexes.push_back( frontLeftIndex );
	indexes.push_back( backLeftIndex );
}

//-----------------------------------------------------------------------------------------------
void AddVertsForSkinnedSphere( SkinVertexList& verts, IndexList& indexes, const Vec3& center, float radius, unsigned char jointIndices[ 4 ], float jointWeights[ 3 ], int numSlices /*= 32*/, int numStacks /*= 16*/, const Rgba8& color /*= Rgba8::WHITE*/, [[maybe_unused]] const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	float degreesPerStack = 180 / static_cast<float>( numStacks );
	float degreesPerSlice = 360 / static_cast<float>( numSlices );
	int stride = numSlices + 1;
	int startingIndex = static_cast<int>( verts.size() );

	// Add verts
	for( int stack = 0; stack <= numStacks; stack++ )
	{
		for( int slice = 0; slice <= numSlices; slice++ )
		{
			float leftDegrees = slice * degreesPerSlice;
			float rightDegrees = ( slice + 1 ) * degreesPerSlice;
			float bottomDegrees = ( stack * degreesPerStack ) - 90.f;
			float topDegrees = ( ( stack + 1 ) * degreesPerStack ) - 90.f;

			Vec3 bottomLeft = center + Vec3::MakeFromPolarDegrees( bottomDegrees, leftDegrees, radius );
			Vec3 bottomRight = center + Vec3::MakeFromPolarDegrees( bottomDegrees, rightDegrees, radius );
			Vec3 topLeft = center + Vec3::MakeFromPolarDegrees( topDegrees, leftDegrees, radius );

			float bottomV = 1.f - static_cast<float>( stack ) / static_cast<float>( numStacks );
			float leftU = static_cast<float>( slice ) / static_cast<float>( numSlices );

			Vec3 bottomLeftNormal = ( bottomLeft - center ).GetNormalized();
			Vec3 tangent = ( bottomRight - bottomLeft ).GetNormalized();
			Vec3 bitangent = ( bottomLeft - topLeft ).GetNormalized();
			verts.push_back( SkinnedVertex( bottomLeft, color, Vec2( leftU, bottomV ), 
				jointIndices[ 0 ], jointIndices[ 1 ], jointIndices[ 2 ], jointIndices[ 3 ],
				jointWeights[ 0 ], jointWeights[ 1 ], jointWeights[ 2 ],
				tangent, bitangent, bottomLeftNormal ) );
		}
	}
	// Add indexes
	for( int stack = 0; stack < numStacks; stack++ )
	{
		for( int slice = 0; slice < numSlices; slice++ )
		{
			int bLVertIndex = ( stack * stride ) + slice + startingIndex;
			int bRVertIndex = bLVertIndex + 1;
			int tRVertIndex = bLVertIndex + stride + 1;
			int tLVertIndex = bLVertIndex + stride;

			if( stack == numStacks - 1 )
			{
				indexes.push_back( bLVertIndex );
				indexes.push_back( tRVertIndex );
				indexes.push_back( bRVertIndex );
			}
			else if( stack == 0 )
			{
				indexes.push_back( bLVertIndex );
				indexes.push_back( tLVertIndex );
				indexes.push_back( tRVertIndex );
			}
			else
			{
				indexes.push_back( bLVertIndex );
				indexes.push_back( tRVertIndex );
				indexes.push_back( bRVertIndex );
				indexes.push_back( bLVertIndex );
				indexes.push_back( tLVertIndex );
				indexes.push_back( tRVertIndex );
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertsForSkinnedCylinder3D( SkinVertexList& verts, IndexList& indexes, const Vec3& start, const Vec3& end, float radius, unsigned char startJointIndices[ 4 ], float startJointWeights[ 3 ], unsigned char endJointIndices[ 4 ], float endJointWeights[ 3 ], int numSlices /*= 32*/, const Rgba8& color /*= Rgba8::WHITE*/, const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	Mat44 lookAtMatrix = Mat44::MakeLookAtTransform( start, end );
	Vec3 lookAtIBasis = lookAtMatrix.GetIBasis3D();
	float degreesPerSlice = 360.f / static_cast<float>( numSlices );

	SkinnedVertex startCenter = SkinnedVertex( start, color, Vec2(), 
		startJointIndices[ 0 ], startJointIndices[ 1 ], startJointIndices[ 2 ], startJointIndices[ 3 ],
		startJointWeights[ 0 ], startJointWeights[ 1 ], startJointWeights[ 2 ] );
	SkinnedVertex endCenter = SkinnedVertex( end, color, Vec2(),
		endJointIndices[ 0 ], endJointIndices[ 1 ], endJointIndices[ 2 ], endJointIndices[ 3 ],
		endJointWeights[ 0 ], endJointWeights[ 1 ], endJointWeights[ 2 ] );

	startCenter.m_uvTexCoords = UVs.GetCenter();
	startCenter.m_normal = Vec3( 0.f, 0.f, -1.f );
	startCenter.m_tangent = Vec3( -1.f, 0.f, 0.f );
	startCenter.m_bitangent = Vec3( 0.f, -1.f, 0.f );

	endCenter.m_uvTexCoords = UVs.GetCenter();
	endCenter.m_normal = Vec3( 0.f, 0.f, 1.f );
	endCenter.m_tangent = Vec3( 1.f, 0.f, 0.f );
	endCenter.m_bitangent = Vec3( 0.f, 1.f, 0.f );

	int stride = 4;
	int startingIndex = static_cast<int>( verts.size() );

	verts.push_back( startCenter );
	verts.push_back( endCenter );

	int bCVertIndex = startingIndex;
	int tCVertIndex = startingIndex + 1;

	// Add verts
	for( int slice = 0; slice <= numSlices; slice++ )
	{
		float leftDegrees = degreesPerSlice * static_cast<float>( slice );
		float leftDegCos = CosDegrees( leftDegrees );
		float leftDegSin = SinDegrees( leftDegrees );

		float rightDegrees = degreesPerSlice * static_cast<float>( slice + 1 );
		float rightDegCos = CosDegrees( rightDegrees );
		float rightDegSin = SinDegrees( rightDegrees );

		Vec3 left = ( radius * leftDegCos * lookAtMatrix.GetJBasis3D() ) + ( radius * leftDegSin * lookAtMatrix.GetKBasis3D() );
		Vec3 right = ( radius * rightDegCos * lookAtMatrix.GetJBasis3D() ) + ( radius * rightDegSin * lookAtMatrix.GetKBasis3D() );

		SkinnedVertex startLeft = SkinnedVertex( Vec3( start + left ), color, Vec2(),
			startJointIndices[ 0 ], startJointIndices[ 1 ], startJointIndices[ 2 ], startJointIndices[ 3 ],
			startJointWeights[ 0 ], startJointWeights[ 1 ], startJointWeights[ 2 ] );
		SkinnedVertex endLeft = SkinnedVertex( Vec3( end + left ), color, Vec2(),
			endJointIndices[ 0 ], endJointIndices[ 1 ], endJointIndices[ 2 ], endJointIndices[ 3 ],
			endJointWeights[ 0 ], endJointWeights[ 1 ], endJointWeights[ 2 ] );

		// Cap UVs
		float leftU = leftDegCos;
		leftU = RangeMapClamped( leftU, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x );
		float leftV = leftDegSin;
		leftV = RangeMapClamped( leftV, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y );

		endLeft.m_uvTexCoords = Vec2( leftU, leftV );
		startLeft.m_uvTexCoords = Vec2( leftU, 1.f - leftV );

		// TO-DO: Add tangent and biTangent
		// Bottom
		startLeft.m_normal = Vec3( 0.f, 0.f, -1.f ) * -lookAtIBasis;
		startLeft.m_tangent = Vec3( -1.f, 0.f, 0.f );
		startLeft.m_bitangent = Vec3( 0.f, -1.f, 0.f );
		verts.push_back( startLeft );

		// Top
		endLeft.m_normal = Vec3( 0.f, 0.f, 1.f ) * lookAtIBasis;
		endLeft.m_tangent = Vec3( 1.f, 0.f, 0.f );
		endLeft.m_bitangent = Vec3( 0.f, 1.f, 0.f );
		verts.push_back( endLeft );

		// Side UVs
		leftU = static_cast<float>( slice ) / static_cast<float>( numSlices );

		startLeft.m_uvTexCoords = Vec2( leftU, 0.f );
		endLeft.m_uvTexCoords = Vec2( leftU, 1.f );

		// Side
		Vec3 sideNormal = left.GetNormalized();
		Vec3 sideTangent = ( ( start + right ) - ( start + left ) ).GetNormalized();
		Vec3 sideBitangent = lookAtIBasis;

		startLeft.m_normal = sideNormal;
		startLeft.m_tangent = sideTangent;
		startLeft.m_bitangent = sideBitangent;
		endLeft.m_normal = sideNormal;
		endLeft.m_tangent = sideTangent;
		endLeft.m_bitangent = sideBitangent;

		verts.push_back( startLeft );
		verts.push_back( endLeft );
	}
	// Add indexes
	for( int slice = 0; slice < numSlices; slice++ )
	{
		// Bottom Cap
		int capBLIndex = ( slice * stride ) + 2 + bCVertIndex;
		int	capBRIndex = capBLIndex + stride;

		indexes.push_back( bCVertIndex );
		indexes.push_back( capBRIndex );
		indexes.push_back( capBLIndex );

		// Top Cap
		int capTLIndex = capBLIndex + 1;
		int capTRIndex = capTLIndex + stride;

		indexes.push_back( tCVertIndex );
		indexes.push_back( capTLIndex );
		indexes.push_back( capTRIndex );

		// Side
		int sideBLIndex = ( slice * stride ) + stride + bCVertIndex;
		int sideTLIndex = sideBLIndex + 1;
		int sideBRIndex = sideBLIndex + stride;
		int sideTRIndex = sideBRIndex + 1;

		indexes.push_back( sideBLIndex );
		indexes.push_back( sideBRIndex );
		indexes.push_back( sideTRIndex );
		indexes.push_back( sideBLIndex );
		indexes.push_back( sideTRIndex );
		indexes.push_back( sideTLIndex );
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertsForSkinnedBone( SkinVertexList& verts, IndexList& indexes, const Vec3& start, const Vec3& end, float thickness, unsigned char startJointIndices[ 4 ], float startJointWeights[ 3 ], unsigned char endJointIndices[ 4 ], float endJointWeights[ 3 ], const Rgba8& color /*= Rgba8::WHITE*/, [[maybe_unused]] const AABB2& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	int startingIndex = static_cast<int>( verts.size() );

	// Start and End Points
	SkinnedVertex startPoint = SkinnedVertex( start, color, Vec2(),
		startJointIndices[ 0 ], startJointIndices[ 1 ], startJointIndices[ 2 ], startJointIndices[ 3 ],
		startJointWeights[ 0 ], startJointWeights[ 1 ], startJointWeights[ 2 ] );
	SkinnedVertex endPoint = SkinnedVertex( end, color, Vec2(),
		endJointIndices[ 0 ], endJointIndices[ 1 ], endJointIndices[ 2 ], endJointIndices[ 3 ],
		endJointWeights[ 0 ], endJointWeights[ 1 ], endJointWeights[ 2 ] );

	// Calculate base center position
	float length = GetDistance3D( start, end );
	Vec3 startToEnd = ( end - start ).GetNormalized();
	float baseLength = length * 0.1f;
	Vec3 basePoint = ( startToEnd * baseLength ) + start;
	float halfThickness = thickness * 0.5f;

	// Calculate base points
	Mat44 lookAtMatrix = Mat44::MakeLookAtTransform( start, end );
	Vec3 lookAtJBasis = lookAtMatrix.GetJBasis3D();
	Vec3 lookAtKBasis = lookAtMatrix.GetKBasis3D();

	Vec3 basePointBackLeft = basePoint + ( halfThickness * lookAtJBasis ) + ( -halfThickness * lookAtKBasis );
	Vec3 basePointBackRight = basePoint + ( -halfThickness * lookAtJBasis ) + ( -halfThickness * lookAtKBasis );
	Vec3 basePointFrontLeft = basePoint + ( halfThickness * lookAtJBasis ) + ( halfThickness * lookAtKBasis );
	Vec3 basePointFrontRight = basePoint + ( -halfThickness * lookAtJBasis ) + ( halfThickness * lookAtKBasis );

	SkinnedVertex backLeftVert = SkinnedVertex( basePointBackLeft, color, Vec2(),
		startJointIndices[ 0 ], startJointIndices[ 1 ], startJointIndices[ 2 ], startJointIndices[ 3 ],
		startJointWeights[ 0 ], startJointWeights[ 1 ], startJointWeights[ 2 ] );
	SkinnedVertex backRightVert = SkinnedVertex( basePointBackRight, color, Vec2(),
		startJointIndices[ 0 ], startJointIndices[ 1 ], startJointIndices[ 2 ], startJointIndices[ 3 ],
		startJointWeights[ 0 ], startJointWeights[ 1 ], startJointWeights[ 2 ] );
	SkinnedVertex frontLeftVert = SkinnedVertex( basePointFrontLeft, color, Vec2(),
		startJointIndices[ 0 ], startJointIndices[ 1 ], startJointIndices[ 2 ], startJointIndices[ 3 ],
		startJointWeights[ 0 ], startJointWeights[ 1 ], startJointWeights[ 2 ] );
	SkinnedVertex frontRightVert = SkinnedVertex( basePointFrontRight, color, Vec2(),
		startJointIndices[ 0 ], startJointIndices[ 1 ], startJointIndices[ 2 ], startJointIndices[ 3 ],
		startJointWeights[ 0 ], startJointWeights[ 1 ], startJointWeights[ 2 ] );

	// Push back verts
	verts.push_back( startPoint ); // startingIndex
	verts.push_back( backLeftVert ); // startingIndex + 1
	verts.push_back( backRightVert ); // startingIndex + 2
	verts.push_back( frontLeftVert ); // startingIndex + 3
	verts.push_back( frontRightVert ); // startingIndex + 4
	verts.push_back( endPoint ); // startingIndex + 5

	// Push back indices
	int backLeftIndex = startingIndex + 1;
	int backRightIndex = startingIndex + 2;
	int frontLeftIndex = startingIndex + 3;
	int frontRightIndex = startingIndex + 4;
	int endingIndex = startingIndex + 5;

	indexes.push_back( startingIndex );
	indexes.push_back( backRightIndex );
	indexes.push_back( backLeftIndex );

	indexes.push_back( startingIndex );
	indexes.push_back( frontRightIndex );
	indexes.push_back( backRightIndex );

	indexes.push_back( startingIndex );
	indexes.push_back( frontLeftIndex );
	indexes.push_back( frontRightIndex );

	indexes.push_back( startingIndex );
	indexes.push_back( backLeftIndex );
	indexes.push_back( frontLeftIndex );

	indexes.push_back( backLeftIndex );
	indexes.push_back( backRightIndex );
	indexes.push_back( frontRightIndex );

	indexes.push_back( backLeftIndex );
	indexes.push_back( frontRightIndex );
	indexes.push_back( frontLeftIndex );

	indexes.push_back( endingIndex );
	indexes.push_back( backLeftIndex );
	indexes.push_back( backRightIndex );

	indexes.push_back( endingIndex );
	indexes.push_back( backRightIndex );
	indexes.push_back( frontRightIndex );

	indexes.push_back( endingIndex );
	indexes.push_back( frontRightIndex );
	indexes.push_back( frontLeftIndex );

	indexes.push_back( endingIndex );
	indexes.push_back( frontLeftIndex );
	indexes.push_back( backLeftIndex );
}

//-----------------------------------------------------------------------------------------------
void GenerateNormalsPerSurface( VertexList& verts )
{
	for( unsigned int triIndex = 0; triIndex < verts.size(); triIndex += 3 )
	{
		Vec3 edge1 = verts[ triIndex + 1 ].m_position - verts[ triIndex ].m_position;
		Vec3 edge2 = verts[ triIndex + 2 ].m_position - verts[ triIndex ].m_position;
		Vec3 normal = CrossProduct3D( edge1.GetNormalized(), edge2.GetNormalized() ).GetNormalized();

		verts[ triIndex ].m_normal = normal;
		verts[ triIndex + 1 ].m_normal = normal;
		verts[ triIndex + 2 ].m_normal = normal;
	}
}

//-----------------------------------------------------------------------------------------------
void GenerateNormalsPerVertex( VertexList& verts, IndexList const& indices )
{
	for( unsigned int triIndex = 0; triIndex < indices.size(); triIndex += 3 )
	{
		Vertex& vert1 = verts[ indices[ triIndex ] ];
		Vertex& vert2 = verts[ indices[ triIndex + 1 ] ];
		Vertex& vert3 = verts[ indices[ triIndex + 2 ] ];

		Vec3 edge1 = vert2.m_position - vert1.m_position;
		Vec3 edge2 = vert3.m_position - vert1.m_position;
		Vec3 normal = CrossProduct3D( edge1.GetNormalized(), edge2.GetNormalized() ).GetNormalized();

		vert1.m_normal += normal;
		vert2.m_normal += normal;
		vert3.m_normal += normal;

		vert1.m_normal.Normalize();
		vert2.m_normal.Normalize();
		vert3.m_normal.Normalize();
	}
}

//-----------------------------------------------------------------------------------------------
void GenerateTangentsFromUVs( VertexList& verts, IndexList const& indices )
{
	for( unsigned int triIndex = 0; triIndex < verts.size(); triIndex += 3 )
	{
		Vertex& vert1 = verts[ indices[ triIndex ] ];
		Vertex& vert2 = verts[ indices[ triIndex + 1 ] ];
		Vertex& vert3 = verts[ indices[ triIndex + 2 ] ];

		Vec3 edge1 = ( vert2.m_position - vert1.m_position ).GetNormalized();
		Vec3 edge2 = ( vert3.m_position - vert1.m_position ).GetNormalized();

		float deltaU1 = vert2.m_uvTexCoords.x - vert1.m_uvTexCoords.x;
		float deltaU2 = vert3.m_uvTexCoords.x - vert1.m_uvTexCoords.x;

		float deltaV1 = vert2.m_uvTexCoords.y - vert1.m_uvTexCoords.y;
		float deltaV2 = vert3.m_uvTexCoords.y - vert1.m_uvTexCoords.y;

		float reciprocal = 1.f / ( ( deltaU1 * deltaV2 ) - ( deltaU2 * deltaV1 ) );

		Vec3 tangent = ( reciprocal * ( ( deltaV2 * edge1 ) - ( deltaV1 * edge2 ) ) ).GetNormalized();
		Vec3 bitangent = ( reciprocal * ( ( deltaU1 * edge2 ) - ( deltaU2 * edge1 ) ) ).GetNormalized();

		vert1.m_tangent += tangent;
		vert2.m_tangent += tangent;
		vert3.m_tangent += tangent;

		vert1.m_bitangent += bitangent;
		vert2.m_bitangent += bitangent;
		vert3.m_bitangent += bitangent;

		vert1.m_tangent.Normalize();
		vert2.m_tangent.Normalize();
		vert3.m_tangent.Normalize();

		vert1.m_bitangent.Normalize();
		vert2.m_bitangent.Normalize();
		vert3.m_bitangent.Normalize();
	}

	for( unsigned int vertIndex = 0; vertIndex < verts.size(); vertIndex++ )
	{
		verts[ vertIndex ].m_normal.Normalize();
		verts[ vertIndex ].m_tangent.Normalize();
		verts[ vertIndex ].m_bitangent.Normalize();

		// Normalize normal
		Vec3 normal = verts[ vertIndex ].m_normal;

		// Normalize tangent
		Vec3 Tn = normal * DotProduct3D( verts[ vertIndex ].m_tangent, normal );
		verts[ vertIndex ].m_tangent -= Tn;
		verts[ vertIndex ].m_tangent.Normalize();
		Vec3 tangentNormal = verts[ vertIndex ].m_tangent;

		// Normalize bitangent
		Vec3 Bn = normal * DotProduct3D( verts[ vertIndex ].m_bitangent, normal );
		verts[ vertIndex ].m_bitangent -= Bn;
		verts[ vertIndex ].m_bitangent.Normalize();
		Vec3 bt = tangentNormal * DotProduct3D( verts[ vertIndex ].m_bitangent, tangentNormal );
		verts[ vertIndex ].m_bitangent -= bt;
		verts[ vertIndex ].m_bitangent.Normalize();
	}
}

//-----------------------------------------------------------------------------------------------
void GenerateTangentsArbitrary( VertexList& verts )
{
	for( unsigned int vertIndex = 0; vertIndex < verts.size(); vertIndex++ )
	{
		Vec3 normal = verts[ vertIndex ].m_normal;
		Vec3 tangent = CrossProduct3D( Vec3( 0.f, 0.f, 1.f ), normal );
		Vec3 bitangent = CrossProduct3D( normal, tangent );

		verts[ vertIndex ].m_tangent = tangent;
		verts[ vertIndex ].m_bitangent = bitangent;
	}
}

//-----------------------------------------------------------------------------------------------
void Indexify( VertexList& vertsInOut, IndexList& indicesOut )
{
 	VertexList newVertexList;
	if( !indicesOut.empty() )
	{
		indicesOut.clear();
	}

	for( int i = 0; i < static_cast<int>( vertsInOut.size() ); i++ )
	{
		bool wasVertFound = false;

		for( int j = 0; j < static_cast<int>( newVertexList.size() ); j++ )
		{
			if( vertsInOut[ i ] == newVertexList[ j ] )
			{
				wasVertFound = true;
				indicesOut.push_back( j );
			}
		}

		if( !wasVertFound )
		{
			indicesOut.push_back( static_cast<int>( newVertexList.size() ) );
			newVertexList.push_back( vertsInOut[ i ] );
		}
	}

	vertsInOut = newVertexList;
}

//-----------------------------------------------------------------------------------------------
void Indexify( SkinVertexList& vertsInOut, IndexList& indicesOut )
{
	SkinVertexList newVertexList;
	if( !indicesOut.empty() )
	{
		indicesOut.clear();
	}

	for( int i = 0; i < static_cast<int>( vertsInOut.size() ); i++ )
	{
		bool wasVertFound = false;

		for( int j = 0; j < static_cast<int>( newVertexList.size() ); j++ )
		{
			if( vertsInOut[ i ] == newVertexList[ j ] )
			{
				wasVertFound = true;
				indicesOut.push_back( j );
			}
		}

		if( !wasVertFound )
		{
			indicesOut.push_back( static_cast<int>( newVertexList.size() ) );
			newVertexList.push_back( vertsInOut[ i ] );
		}
	}

	vertsInOut = newVertexList;
}
