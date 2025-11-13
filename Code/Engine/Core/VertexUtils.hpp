#pragma once
#include "Engine/Core/Vertex.hpp"
#include <vector>

//-----------------------------------------------------------------------------------------------
struct AABB2;
struct OBB2;
typedef  std::vector<Vertex> VertexList;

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
void AddVertsForArrow2D( VertexList& verts, Vec2 startTail, Vec2 endTip, float thinkness, float arrowRadius, Rgba8 color );