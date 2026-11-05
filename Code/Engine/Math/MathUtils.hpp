#pragma once
#include "Engine/Math/RaycastUtils.hpp"
#include <string>
#include <vector>


//-----------------------------------------------------------------------------------------------
struct Vec2;
struct IntVec2;
struct Vec3;
struct Vec4;
struct Vertex;
struct AABB2;
struct AABB3;
struct OBB2;
struct Mat44;
struct OBB3;
struct Plane3D;
struct EulerAngles;
struct Quaternion;

//-----------------------------------------------------------------------------------------------
// Angle Utilities
float ConvertDegreesToRadians( float degrees );
float ConvertRadiansToDegrees( float radians );
float CosDegrees( float degrees );
float SinDegrees( float degrees );
float Atan2Degrees( float y, float x );
float GetShortestAngularDispDegrees( float startDegrees, float endDegrees );
float GetTurnedTowardDegrees( float currentDegrees, float goalDegrees, float maxDeltaDegrees );
float GetAngleDegreesBetweenVectors2D( Vec2 const& vectorA, Vec2 const& vectorB );
float GetAngleDegreesBetweenVectors3D( Vec3 const& vectorA, Vec3 const& vectorB );
Vec2  GetNormalFromDegrees( float degrees );

// Euler and Quaternion Utilities
EulerAngles GetQuaternionAsEuler( Quaternion const& quaternion );
EulerAngles GetQuaternionAsEuler( float x, float y, float z, float w );
Quaternion GetEulerAsQuaternion( EulerAngles const& euler );
Quaternion GetEulerAsQuaternion( float yawDegrees, float pitchDegrees, float rollDegrees );
Quaternion GetRotationFromTo( Vec3 const& fromVector, Vec3 const& toVector );
Vec3 GetVecRotatedByQuat( Quaternion const& quaternion, Vec3 const& vecToRotate );

// 2D Utilities
float GetDistance2D( Vec2 const& positionA, Vec2 const& positionB );
float GetDistanceSquared2D( Vec2 const& positionA, Vec2 const& positionB );
int   GetDistanceSquared2D( IntVec2 const& positionA, IntVec2 const& positionB );
int	  GetTaxicabDistance2D( IntVec2 const& pointA, IntVec2 const& pointB );
float GetProjectedLength2D( Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto );
Vec2  GetProjectedVector2D( Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto );

// 3D Utilities
float GetDistance3D( Vec3 const& positionA, Vec3 const& positionB );
float GetDistanceXY3D( Vec3 const& positionA, Vec3 const& positionB );
float GetDistanceSquared3D( Vec3 const& positionA, Vec3 const& positionB );
float GetDistanceXYSquared3D( Vec3 const& positionA, Vec3 const& positionB );
float GetProjectedLength3D( Vec3 const& vectorToProject, Vec3 const& vectorToProjectOnto );
Vec3  GetProjectedVector3D( Vec3 const& vectorToProject, Vec3 const& vectorToProjectOnto );
Vec3  GetVectorProjectedOntoPlane( Vec3 const& vectorToProject, Vec3 const& planeNormal );
Vec3  GetVectorProjectedOntoYZPlane( Vec3 const& vectorToProject );
Vec3  GetVectorProjectedOntoXZPlane( Vec3 const& vectorToProject );
Vec3  GetVectorProjectedOntoXYPlane( Vec3 const& vectorToProject );

// Geometric Querys 2D
bool DoDiscsOverlap( Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB );
bool DoAABB2sOverlap( AABB2 const& boxA, AABB2 const& boxB );

// Push Out Of 2D
bool PushDiscOutOfFixedPoint2D( Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedPoint );
bool PushDiscOutOfFixedDisc2D( Vec2& mobileDiscCenter, float mobileDiscRadius, Vec2 const& fixedDiscCenter, float fixedDiscRadius );
bool PushDiscsOutOfEachOther2D( Vec2& centerA, float radiusA, Vec2& centerB, float radiusB );
bool PushDiscOutOfFixedAABB2D( Vec2& mobileDiscCenter, float discRadius, AABB2 const& fixedBox );

// Bounce Off Of 2D
bool BounceDiscOffOfFixedDisc( Vec2& mobileDiscCenter, float mobileDiscRadius, Vec2& mobileDiscVelocity,
	Vec2 fixedDiscCenter, float fixedDiscRadius, float mobileElasticity = 1.f, float fixedElasticity = 1.f );
bool BounceDiscOffOfFixedPoint( Vec2& mobileDiscCenter, float mobileDiscRadius, Vec2& mobileDiscVelocity,
	Vec2 fixedPoint, float mobileElasticity = 1.f, float fixedElasticity = 1.f );
bool BounceDiscsOffOfEachOther( Vec2& discCenterA, float discRadiusA, Vec2& discVelocityA, Vec2& discCenterB,
	float discRadiusB, Vec2& discVelocityB, float elasticityA = 1.f, float elasticityB = 1.f );
bool ArePointsConverging( Vec2 pointAPosition, Vec2 pointAVelocity, Vec2 pointBPosition, Vec2 pointBVelocity );

// Geometric Querys 3D
bool DoAABB3sOverlap( AABB3 const& boxA, AABB3 const& boxB );
bool DoSpheresOverlap( Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB );
bool DoZCylindersOverlap( Vec3 const& bottomCenterA, float radiusA, float heightA, Vec3 const& bottomCenterB, float radiusB, float heightB );
bool DoAABB3AndSphereOverlap( AABB3 const& box, Vec3 const& sphereCenter, float sphereRadius );
bool DoAAABB3AndZCylinderOverlap( AABB3 const& box, Vec3 const& cylinderBottomCenter, float cylinderRadius, float cylinderHeight );
bool DoSphereAndZCylinderOverlap( Vec3 const& sphereCenter, float sphereRadius, Vec3 const& cylinderBottomCenter, float cylinderRadius, float cylinderHeight );
bool DoOBB3AndSphereOverlap( OBB3 const& box, Vec3 const& sphereCenter, float sphereRadius );
bool DoPlaneAndSphereOverlap( Plane3D const& plane, Vec3 const& sphereCenter, float sphereRadius );
bool DoPlaneAndAABB3Overlap( Plane3D const& plane, AABB3 const& box );
bool DoPlaneAndOBB3Overlap( Plane3D const& plane, OBB3 const& box );

// Push Out Of 3D
bool PushCylinderOutOfFixedCylinder( Vec3& mobileDiscCenter, float mobileDiscHeight, float mobileDiscRadius, Vec3 const& fixedDiscCenter, float fixedDiscHeight, float fixedDiscRadius );
bool PushCylindersOutOfEachOther( Vec3& centerA, float heightA, float radiusA, Vec3& centerB, float heightB, float radiusB );
bool PushCylinderOutOfFixedAABB2D( Vec3& mobileDiscCenter, float discRadius, AABB2 const& fixedBox );

// Is Point Inside 2D
bool IsPointInsideDisc2D( Vec2 const& point, Vec2 const& discCenter, float discRadius );
bool IsPointInsideAABB2D( Vec2 const& point, AABB2 const& alignedBox );
bool IsPointInsideOBB2D( Vec2 const& point, OBB2 const& orientedBox );
bool IsPointInsideCapsule2D( Vec2 const& point, Vec2 const& boneStartPoint, Vec2 const& boneEndPoint, float radius );
bool IsPointInsideTriangle2D( Vec2 const& point, Vec2 const& trianglePointA, Vec2 const& trianglePointB, Vec2 const& trianglePointC ); // Counter Clockwise order
bool IsPointInsideOrientedSector2D( Vec2 const& point, Vec2 const& sectorTip, float sectorForwardDegrees, float sectorApertureDegrees, float sectorRadius );
bool IsPointInsideDirectedSector2D( Vec2 const& point, Vec2 const& sectorTip, Vec2 const& sectorForwardNormal, float sectorApertureDegrees, float sectorRadius );

// Get Nearest Point On 2D
Vec2 GetNearestPointOnDisc2D( Vec2 const& referencePosition, Vec2 const& discCenter, float discRadius );
Vec2 GetNearestPointOnAABB2D( Vec2 const& referencePosition, AABB2 const& alignedBox );
Vec2 GetNearestPointOnOBB2D( Vec2 const& referencePosition, OBB2 const& orientedBox );
Vec2 GetNearestPointOnCapsule2D( Vec2 const& referencePosition, Vec2 const& boneStart, Vec2 const& boneEnd, float radius );
Vec2 GetNearestPointOnTriangle2D( Vec2 const& referencePosition, Vec2 const& pointA, Vec2 const& pointB, Vec2 const& pointC ); // Counter Clockwise order
Vec2 GetNearestPointOnSector2D( Vec2 const& referencePosition, Vec2 const& sectorTip, Vec2 const& sectorForwardNormal, float sectorApertureDegrees, float sectorRadius );
Vec2 GetNearestPointOnInfiniteLine2D( Vec2 const& referencePosition, Vec2 const& pointOnLine, Vec2 const& anotherPointOnLine );
Vec2 GetNearestPointOnLineSegment2D( Vec2 const& referencePosition, Vec2 const& startPoint, Vec2 const& endPoint );

// Is Point Inside 3D
bool IsPointInsideSphere( Vec3 const& point, Vec3 const& center, float radius );
bool IsPointInsideAABB3D( Vec3 const& point, AABB3 const& alignedBox );
bool IsPointInsideOBB3D( Vec3 const& point, OBB3 const& orientedBox );
bool IsPointInsideYZPlaneSector( Vec3 const& point, Vec3 const& sectorTip, EulerAngles const& sectorForwardNormal, float sectorApertureDegrees ); // Is point in Roll range
bool IsPointInsideXZPlaneSector( Vec3 const& point, Vec3 const& sectorTip, EulerAngles const& sectorForwardNormal, float sectorApertureDegrees ); // Is point in Pitch range
bool IsPointInsideXYPlaneSector( Vec3 const& point, Vec3 const& sectorTip, EulerAngles const& sectorForwardNormal, float sectorApertureDegrees ); // Is point in Yaw range

// Get Nearest Point On 3D
Vec3 GetNearestPointOnSphere( Vec3 const& referencePosition, Vec3 const& center, float radius );
Vec3 GetNearestPointOnAABB3D( Vec3 const& referencePosition, AABB3 const& alignedBox );
Vec3 GetNearestPointOnZCylinder( Vec3 const& referencePosition, Vec3 const& bottomCenter, float radius, float height );
Vec3 GetNearestPointOnOBB3D( Vec3 const& point, OBB3 const& orientedBox );
Vec3 GetNearestPointOnPlane3D( Vec3 const& point, Plane3D const& plane );

// Raycasts
RaycastResult2D RaycastVsDisc2D( Vec2 rayStart, Vec2 rayFwdNormal, float rayLength, Vec2 discCenter, float discRadius );
RaycastResult2D RaycastVsLines2D( Vec2 rayStart, Vec2 rayFwdNormal, float rayLength, Vec2 lineStart, Vec2 lineEnd );
RaycastResult2D RaycastVsAABB2D( Vec2 rayStart, Vec2 rayFwdNormal, float rayLength, AABB2 const& box );
RaycastResult3D RaycastVsSphere( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, Vec3 const& center, float radius );
RaycastResult3D RaycastVsAABB3D( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, AABB3 const& box );
RaycastResult3D RaycastVsCylinder( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, Vec3 const& cylinderStart, float cylinderRadius, float cylinderHeight );
RaycastResult3D RaycastVsOBB3D( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, OBB3 box );
RaycastResult3D RaycastVsPlane3D( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, Plane3D plane );

// Transformations
void TransformPosition2D( Vec2& posToTransform, float uniformScale, float rotationDegrees, Vec2 const& translation );
void TransformPositionXY3D( Vec3& posToTransform, float xyScale, float zRotationDegrees, Vec2 xyTranslation );
void TransformPosition3D( Vec3& posToTransform, float uniformScale, float zRotationDegrees, Vec3 const& translation );
void TransformVertexArrayXY3D( int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY );
void TransformPosition2D( Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation );
void TransformPositionXY3D( Vec3& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation );

// Dot and Cross Product
float DotProduct2D( Vec2 const& a, Vec2 const& b );
float DotProduct3D( Vec3 const& a, Vec3 const& b );
float DotProduct4D( Vec4 const& a, Vec4 const& b );
float DotProductQuat( Quaternion const& a, Quaternion const& b );
float CrossProduct2D( Vec2 const& a, Vec2 const& b );
Vec3  CrossProduct3D( Vec3 const& a, Vec3 const& b );

// Clamp and Lerp
float Interpolate( float start, float end, float fractionTowardsEnd );
Vec2  Interpolate( Vec2 startPoint, Vec2 endPoint, float fractionTowardsEnd );
Vec3  Interpolate( Vec3 startPoint, Vec3 endPoint, float fractionTowardsEnd );
float GetFractionWithinRange( float value, float rangeStart, float rangeEnd );
float RangeMap( float inValue, float inStart, float inEnd, float outStart, float outEnd );
float RangeMap( int inValue, int inStart, int inEnd, float outStart, float outEnd );
float RangeMapClamped( float inValue, float inStart, float inEnd, float outStart, float outEnd );
float RangeMapClamped( int inValue, int inStart, int inEnd, float outStart, float outEnd );
float GetClamped( float value, float minValue, float maxValue );
int	  GetClamped( int value, int minValue, int maxValue );
float GetClampedZeroToOne( float value );
float GetClampedMax( float value, float maxValue );
float GetClampedMin( float value, float minValue );
int RoundDownToInt( float value );
int RoundTowardsZero( float value );

// Bezier Functions
float ComputeCubicBezier1D( float A, float B, float C, float D, float t );
float ComputeQuinticBezier1D( float A, float B, float C, float D, float E, float F, float t );

// Easing Functions
float SmoothStart2( float t );
float SmoothStart3( float t );
float SmoothStart4( float t );
float SmoothStart5( float t );
float SmoothStart6( float t );
float SmoothStop2( float t );
float SmoothStop3( float t );
float SmoothStop4( float t );
float SmoothStop5( float t );
float SmoothStop6( float t );
float SmoothStep3( float t );
float SmoothStep5( float t );
float Hesitate3( float t );
float Hesitate5( float t );

// Inverse Kinematics
void SolveTwoBoneIK( Vec3 const& target, Vec3 const& rootPosition, Quaternion& rootRotation, 
	Vec3& midPosition, Quaternion& midRotation, Vec3& endPosition, Quaternion& endRotation );
void SolveFABRIK( std::vector<Vec3*>& jointPositions, Vec3 const& targetPos );
void SolveFABRIK( std::vector<Mat44>& jointMatrices, Vec3 const& targetPos );
void SolveFABRIKWithConstraints( std::vector<Vec3*>& jointPositions, Vec3 const& targetPos, std::vector<EulerAngles> const& constraints, std::vector<EulerAngles> const& jointFwds );
void SolveFABRIKWithConstraints( std::vector<Mat44>& jointMatrices, Vec3 const& targetPos, std::vector<EulerAngles> const& constraints, std::vector<EulerAngles> const& jointFwds );
Vec3 ClampYaw( Vec3 const& worldVector, EulerAngles const& jointFwd, float yawApertureDegrees );
Vec3 ClampPitch( Vec3 const& worldVector, EulerAngles const& jointFwd, float pitchApertureDegrees );
Vec3 ClampRoll( Vec3 const& worldVector, EulerAngles const& jointFwd, float rollApertureDegrees );

// Normalize Bytes
float			NormalizeByte( unsigned char byteValue );
unsigned char	DenormalizeByte( float zeroToOne );

// Billboarding
//-----------------------------------------------------------------------------------------------
enum class BillboardType
{
	NONE = -1,
	WORLD_UP_FACING,
	WORLD_UP_OPPOSING,
	FULL_FACING,
	FULL_OPPOSING,
	COUNT
};

Mat44 GetBillboardTransform( BillboardType billboardType, Mat44 const& targetTransform, 
	Vec3 const& billboardPosition, Vec2 const& billboardScale = Vec2( 1.f, 1.f ) );
BillboardType GetBillboardTypeFromString( std::string billboardType );