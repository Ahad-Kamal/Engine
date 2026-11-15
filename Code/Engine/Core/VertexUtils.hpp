#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/SkinnedVertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include <vector>
#include <string>

//-----------------------------------------------------------------------------------------------
struct AABB3;
struct OBB2;
struct Mat44;
struct OBB3;

//-----------------------------------------------------------------------------------------------
typedef std::vector<Vertex> VertexList;
typedef	std::vector<unsigned int> IndexList;
typedef std::vector<SkinnedVertex> SkinVertexList;

//-----------------------------------------------------------------------------------------------
constexpr int DISC_VERTS = 3 * 32;
constexpr int LINE_VERTS = 6;

//-----------------------------------------------------------------------------------------------
void AddVertsForDisc2D( VertexList& verts, Vec2 discCenter, float discRadius, Rgba8 color );
void AddVertsForRing2D( VertexList& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color );
void AddVertsForAABB2D( VertexList& verts, AABB2 const& alignedBox, Rgba8 color, Vec2 uvMins = Vec2( 0.f, 0.f ), Vec2 uvMaxs = Vec2( 1.f, 1.f ) );
void AddVertsForAABB2D( VertexList& verts, AABB2 const& alignedBox, Rgba8 color, AABB2 const& uvCoords );
void AddVertsForOBB22D( VertexList& verts, OBB2 const& orientedBox, Rgba8 color );
void AddVertsForCapsule2D( VertexList& verts, Vec2 boneStart, Vec2 boneEnd, float radius, Rgba8 color );
void AddVertsForTriangle2D( VertexList& verts, Vec2 pointA, Vec2 pointB, Vec2 pointC, Rgba8 color ); // Counter Clockwise order
void AddVertsForLineSegment2D( VertexList& verts, Vec2 startPoint, Vec2 endPoint, float thickness, Rgba8 color );
void AddVertsForSector2D( VertexList& verts, Vec2 sectorTip, float forwardDegrees, float apertureDegrees, float radius, Rgba8 color );
void AddVertsForArrow2D( VertexList& verts, Vec2 tailPos, Vec2 tipPos, float thinkness, float arrowRadius, Rgba8 color );

//-----------------------------------------------------------------------------------------------
void TransformVertexArray3D( VertexList& verts, Mat44 const& transformMatrix );
void RotateVertexArrayNormals3D( VertexList& verts, Mat44 const& rotationMatrix );
AABB2 GetVertexBounds2D( const VertexList& verts );

//-----------------------------------------------------------------------------------------------
// TO-DO: Add normals, tangents, and bitangents 
void AddVertsForQuad3D( VertexList& verts, const Vec3& bottomLeft, const Vec3& bottomRight,
	const Vec3& topRight, const Vec3& topLeft, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForQuad3D( VertexList& verts, IndexList& indexes, const Vec3& bottomLeft, const Vec3& bottomRight,
	const Vec3& topRight, const Vec3& topLeft, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForCube( VertexList& verts, const AABB3& bounds, 
	const Rgba8& color = Rgba8::WHITE, const AABB2 UVs = AABB2::ZERO_TO_ONE );
void AddVertsForCube( VertexList& verts, IndexList& indexes, AABB3 const& bounds,
	const Rgba8& color = Rgba8::WHITE, const AABB2 UVs = AABB2::ZERO_TO_ONE );
void AddVertsForOBB3( VertexList& verts, const OBB3& bounds,
	const Rgba8& color = Rgba8::WHITE, const AABB2 UVs = AABB2::ZERO_TO_ONE );
void AddVertsForOBB3( VertexList& verts, IndexList& indexes, OBB3& bounds,
	const Rgba8& color = Rgba8::WHITE, const AABB2 UVs = AABB2::ZERO_TO_ONE );
void AddVertsForSphere( VertexList& verts, const Vec3& center, float radius, int numSlices = 32,
	int numStacks = 16, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForSphere( VertexList& verts, IndexList& indexes, const Vec3& center, float radius, int numSlices = 32,
	int numStacks = 16, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForCylinder3D( VertexList& verts, const Vec3& start, const Vec3& end, float radius,
	int numSlices = 32, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForCylinder3D( VertexList& verts, IndexList& indexes, const Vec3& start, const Vec3& end, float radius,
	int numSlices = 32, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForCone3D( VertexList& verts, const Vec3& start, const Vec3& end, float radius,
	int numSlices = 32, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForArrow3D( VertexList& verts, const Vec3& start, const Vec3& end, float radius,
	int numSlices = 32, const Rgba8& color = Rgba8::WHITE );
void AddVertsForArrow3D( VertexList& verts, Vec3 const& start, Vec3 const& midpoint, Vec3 const& end, float radius,
	int numSlices = 32, Rgba8 const& rodColor = Rgba8::WHITE, Rgba8 const& coneColor = Rgba8::WHITE );
void AddVertsForBone( VertexList& verts, IndexList& indexes, const Vec3& start, const Vec3& end, 
	float thickness, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );

//-----------------------------------------------------------------------------------------------
void AddVertsForDoubleQuad3D( VertexList& verts, IndexList& indexes, const Vec3& bottomLeft, const Vec3& bottomRight,
	const Vec3& topRight, const Vec3& topLeft, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );

//-----------------------------------------------------------------------------------------------
// Skinned Vertex Utils
void AddVertsForSkinnedSphere( SkinVertexList& verts, IndexList& indexes, const Vec3& center, float radius, 
	unsigned char jointIndices[ 4 ], float jointWeights[ 3 ], int numSlices = 32, int numStacks = 16, 
	const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForSkinnedCylinder3D( SkinVertexList& verts, IndexList& indexes, const Vec3& start, const Vec3& end, float radius,
	unsigned char startJointIndices[ 4 ], float startJointWeights[ 3 ], unsigned char endJointIndices[ 4 ], float endJointWeights[ 3 ],
	int numSlices = 32, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForSkinnedBone( SkinVertexList& verts, IndexList& indexes, const Vec3& start, const Vec3& end, float thickness,
	unsigned char startJointIndices[ 4 ], float startJointWeights[ 3 ], unsigned char endJointIndices[ 4 ], float endJointWeights[ 3 ],
	const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE );


//-----------------------------------------------------------------------------------------------
void GenerateNormalsPerSurface( VertexList& verts );
void GenerateNormalsPerVertex( VertexList& verts, IndexList const& indices );
void GenerateTangentsFromUVs( VertexList& verts, IndexList const& indices );
void GenerateTangentsArbitrary( VertexList& verts );
void Indexify( VertexList& vertsInOut, IndexList& indicesOut );
void Indexify( SkinVertexList& vertsInOut, IndexList& indicesOut );