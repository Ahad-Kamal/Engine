#pragma once

struct Vec2;
struct IntVec2;
struct Vec3;
struct Vertex;
struct AABB2;

// Angle Utilities
float ConvertDegreesToRadians( float degrees );
float ConvertRadiansToDegrees( float radians );
float CosDegrees( float degrees );
float SinDegrees( float degrees );
float Atan2Degrees( float y, float x );
float GetShortestAngularDispDegrees( float startDegrees, float endDegrees );
float GetTurnedTowardDegrees( float currentDegrees, float goalDegrees, float maxDeltaDegrees );
float GetAngleDegreesBetweenVectors2D( Vec2 const& vectorA, Vec2 const& vectorB );
Vec2  GetNormalFromDegrees( float degrees );

// 2D Utilities
float GetDistance2D( Vec2 const& positionA, Vec2 const& positionB );
float GetDistanceSquared2D( Vec2 const& positionA, Vec2 const& positionB );
int	  GetTaxicabDistance2D( IntVec2 const& pointA, IntVec2 const& pointB );
float GetProjectedLength2D( Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto );
Vec2  GetProjectedVector2D( Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto );

// 3D Utilities
float GetDistance3D( Vec3 const& positionA, Vec3 const& positionB );
float GetDistanceXY3D( Vec3 const& positionA, Vec3 const& positionB );
float GetDistanceSquared3D( Vec3 const& positionA, Vec3 const& positionB );
float GetDistanceXYSquared3D( Vec3 const& positionA, Vec3 const& positionB );

// Geometric Querys
bool DoDiscsOverlap( Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB );
bool DoSpheresOverlap( Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB );
bool IsPointInsideDisc2D( Vec2 const& point, Vec2 const& discCenter, float discRadius );
bool IsPointInsideOrientedSector2D( Vec2 const& point, Vec2 const& sectorTip, float sectorForwardDegrees, float sectorApertureDegrees, float sectorRadius );
bool IsPointInsideDirectedSector2D( Vec2 const& point, Vec2 const& sectorTip, Vec2 const& sectorForwardNormal, float sectorApertureDegrees, float sectorRadius );
Vec2 GetNearestPointOnDisc2D( Vec2 const& referencePosition, Vec2 const& discCenter, float discRadius );
bool PushDiscOutOfFixedPoint2D( Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedPoint );
bool PushDiscOutOfFixedDisc2D( Vec2& mobileDiscCenter, float mobileDiscRadius, Vec2 const& fixedDiscCenter, float fixedDiscRadius );
bool PushDiscsOutOfEachOther2D( Vec2& centerA, float radiusA, Vec2& centerB, float radiusB );
bool PushDiscOutOfFixedAABB2D( Vec2& mobileDiscCenter, float discRadius, AABB2 const& fixedBox );

// Transformations
void TransformPosition2D( Vec2& posToTransform, float uniformScale, float rotationDegrees, Vec2 const& translation );
void TransformPositionXY3D( Vec3& posToTransform, float xyScale, float zRotationDegrees, Vec2 xyTranslation );
void TransformVertexArrayXY3D( int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY );
void TransformPosition2D( Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation );
void TransformPositionXY3D( Vec3& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation );

// Dot and Cross Product
float DotProduct2D( Vec2 const& a, Vec2 const& b );

// Clamp and Lerp
float Interpolate( float start, float end, float fractionTowardsEnd );
float GetFractionWithinRange( float value, float rangeStart, float rangeEnd );
float RangeMap( float inValue, float inStart, float inEnd, float outStart, float outEnd );
float RangeMapClamped( float inValue, float inStart, float inEnd, float outStart, float outEnd );
float GetClamped( float value, float minValue, float maxValue );
float GetClampedZeroToOne( float value );
int RoundDownToInt( float value );