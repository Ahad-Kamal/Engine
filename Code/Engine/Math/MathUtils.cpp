#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Plane3D.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Quaternions.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/DebugRender.hpp"
#define _USE_MATH_DEFINES
#include <math.h>
#include <algorithm>
#include <cmath>
#include "../Core/ErrorWarningAssert.hpp"
#include "../Core/StringUtils.hpp"


// Angle Utilities
//-----------------------------------------------------------------------------------------------
float ConvertDegreesToRadians(float degrees)
{
	return (degrees * ( static_cast<float>(M_PI) / 180.f));
}

//-----------------------------------------------------------------------------------------------
float ConvertRadiansToDegrees(float radians)
{
	return (radians * (180.f / static_cast<float>(M_PI) ));
}

//-----------------------------------------------------------------------------------------------
float CosDegrees(float degrees)
{
	float angleInRadians = ConvertDegreesToRadians(degrees);
	return cosf(angleInRadians);
}

//-----------------------------------------------------------------------------------------------
float SinDegrees(float degrees)
{
	float angleInRadians = ConvertDegreesToRadians(degrees);
	return sinf(angleInRadians);
}

//-----------------------------------------------------------------------------------------------
float Atan2Degrees(float y, float x)
{
	float radians = atan2f(y,x);
	return ConvertRadiansToDegrees(radians);
}

//-----------------------------------------------------------------------------------------------
float GetShortestAngularDispDegrees( float startDegrees, float endDegrees )
{
	float displacement = fmodf( ( endDegrees - startDegrees + 180.f ), 360.f ) - 180.f;

	if( displacement < -180.f )
	{
		return displacement + 360.f;
	}

	return displacement;
}

//-----------------------------------------------------------------------------------------------
float GetTurnedTowardDegrees( float currentDegrees, float goalDegrees, float maxDeltaDegrees )
{
	currentDegrees = fmodf( currentDegrees, 360.f );
	goalDegrees = fmodf( goalDegrees, 360.f );
	
	float displacement = GetShortestAngularDispDegrees( currentDegrees, goalDegrees );
	displacement = GetClamped( displacement, -maxDeltaDegrees, maxDeltaDegrees );

	return currentDegrees + displacement;
}

//-----------------------------------------------------------------------------------------------
float GetAngleDegreesBetweenVectors2D( Vec2 const& vectorA, Vec2 const& vectorB )
{
	return fabsf( GetShortestAngularDispDegrees( vectorA.GetOrientationDegrees(), vectorB.GetOrientationDegrees() ) );
}

//-----------------------------------------------------------------------------------------------
float GetAngleDegreesBetweenVectors3D( Vec3 const& vectorA, Vec3 const& vectorB )
{
	float numerator = DotProduct3D( vectorA, vectorB );
	float denominator = vectorA.GetLength() * vectorB.GetLength();

	if( denominator == 0.f )
	{
		return 0.f;
	}

	float theta = acosf( numerator / denominator );
	return ConvertRadiansToDegrees( theta );
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNormalFromDegrees( float degrees )
{
	return Vec2( CosDegrees( degrees ), SinDegrees( degrees ) );
}

// Euler and Quaternion Utilities
//-----------------------------------------------------------------------------------------------
EulerAngles GetQuaternionAsEuler( Quaternion const& quaternion )
{
	return quaternion.GetAsEulerAngle_IFwd_JLeft_KUp();
}

//-----------------------------------------------------------------------------------------------
EulerAngles GetQuaternionAsEuler( float x, float y, float z, float w )
{
	Quaternion quaternion = Quaternion( x, y, z, w );
	return quaternion.GetAsEulerAngle_IFwd_JLeft_KUp();
}

//-----------------------------------------------------------------------------------------------
Quaternion GetEulerAsQuaternion( EulerAngles const& euler )
{
	return euler.GetAsQuaternion_IFwd_JLeft_KUp();
}

//-----------------------------------------------------------------------------------------------
Quaternion GetEulerAsQuaternion( float yawDegrees, float pitchDegrees, float rollDegrees )
{
	EulerAngles euler = EulerAngles( yawDegrees, pitchDegrees, rollDegrees );
	return euler.GetAsQuaternion_IFwd_JLeft_KUp();
}

//----------------------------------------------------------------------------------------------- Broken???
Quaternion GetRotationFromTo( Vec3 const& fromVector, Vec3 const& toVector )
{
	float dotResult = DotProduct3D( fromVector, toVector );

	if( dotResult > 0.999999f ) // Parallel vectors 
	{
		return Quaternion();
	}
	if( dotResult < -0.999999f ) // Opposite vectors
	{
		Vec3 axisOfRotation = CrossProduct3D( Vec3( 1.f, 0.f, 0.f ), fromVector );
		if( axisOfRotation.GetLengthXYSquared() < 0.000001f ) // If the axis of rotation is parallel to the x plane, cross with the y axis instead
		{
			axisOfRotation = CrossProduct3D( Vec3( 0.f, 1.f, 0.f ), fromVector );
		}
		axisOfRotation.Normalize();

		return Quaternion( axisOfRotation.x, axisOfRotation.y, axisOfRotation.z, 0.f );
	}

	Vec3 axisOfRotation = CrossProduct3D( fromVector, toVector );
	float scalar = sqrtf( ( 1.f + dotResult ) * 2.f );
	float inverseScaler = 1.f / scalar;

	return Quaternion( axisOfRotation.x * inverseScaler, axisOfRotation.y * inverseScaler, axisOfRotation.z * inverseScaler, 0.5f * scalar );
}

//-----------------------------------------------------------------------------------------------
Vec3 GetVecRotatedByQuat( Quaternion const& quaternion, Vec3 const& vecToRotate )
{
	Quaternion qNormalized = quaternion.GetNormalized();
	Vec3 qVectorComponents = Vec3( qNormalized.x, qNormalized.y, qNormalized.z );
	float scaler = qNormalized.w;

	Vec3 result = ( 2.f * DotProduct3D( vecToRotate, qVectorComponents ) * qVectorComponents ) +
				  ( scaler * scaler - DotProduct3D( qVectorComponents, qVectorComponents ) ) * vecToRotate +
				  ( 2.f * scaler * CrossProduct3D( qVectorComponents, vecToRotate ) );

	return result;
}

// 2D Utilities
//-----------------------------------------------------------------------------------------------
float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB)
{
	float distance = sqrtf(((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y)));
	return distance;
}

//-----------------------------------------------------------------------------------------------
float GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB)
{
	float distanceSquared = ( ( positionB.x - positionA.x ) * ( positionB.x - positionA.x ) ) + ( ( positionB.y - positionA.y ) * ( positionB.y - positionA.y ) );
	return distanceSquared;
}

//-----------------------------------------------------------------------------------------------
int GetDistanceSquared2D( IntVec2 const& positionA, IntVec2 const& positionB )
{
	int distanceSquared = ( ( positionB.x - positionA.x ) * ( positionB.x - positionA.x ) ) + ( ( positionB.y - positionA.y ) * ( positionB.y - positionA.y ) );
	return distanceSquared;
}

//-----------------------------------------------------------------------------------------------
int GetTaxicabDistance2D( IntVec2 const& pointA, IntVec2 const& pointB )
{
	return ( abs( pointB.x - pointA.x ) + abs( pointB.y - pointA.y ) );
}

//-----------------------------------------------------------------------------------------------
float GetProjectedLength2D( Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto )
{
	Vec2 projectedOntoNormalized = vectorToProjectOnto / vectorToProjectOnto.GetLength();

	float projection = DotProduct2D( vectorToProject, projectedOntoNormalized );

	return projection;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetProjectedVector2D( Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto )
{
	Vec2 projectedOntoNormalized = vectorToProjectOnto / vectorToProjectOnto.GetLength();

	float projection = DotProduct2D( vectorToProject, projectedOntoNormalized );

	Vec2 projectedVector = projection * projectedOntoNormalized;

	return projectedVector;
}

// 3D Utilities
//-----------------------------------------------------------------------------------------------
float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float distance = sqrtf(((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y)) + ((positionB.z - positionA.z) * (positionB.z - positionA.z)));
	return distance;
}

//-----------------------------------------------------------------------------------------------
float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float distance = sqrtf(((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y)));
	return distance;
}

//-----------------------------------------------------------------------------------------------
float GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float distanceSquared = ((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y)) + ((positionB.z - positionA.z) * (positionB.z - positionA.z));
	return distanceSquared;
}

//-----------------------------------------------------------------------------------------------
float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float distanceSquared = ((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y));
	return distanceSquared;
}

//-----------------------------------------------------------------------------------------------
float GetProjectedLength3D( Vec3 const& vectorToProject, Vec3 const& vectorToProjectOnto )
{
	Vec3 projectedOntoNormalized = vectorToProjectOnto / vectorToProjectOnto.GetLength();

	float projection = DotProduct3D( vectorToProject, projectedOntoNormalized );

	return projection;
}

//-----------------------------------------------------------------------------------------------
Vec3 GetProjectedVector3D( Vec3 const& vectorToProject, Vec3 const& vectorToProjectOnto )
{
	Vec3 projectedOntoNormalized = vectorToProjectOnto / vectorToProjectOnto.GetLength();

	float projection = DotProduct3D( vectorToProject, projectedOntoNormalized );

	Vec3 projectedVector = projection * projectedOntoNormalized;

	return projectedVector;
}

//-----------------------------------------------------------------------------------------------
Vec3 GetVectorProjectedOntoPlane( Vec3 const& vectorToProject, Vec3 const& planeNormal )
{
	Vec3 projectedVector = vectorToProject - ( ( DotProduct3D( vectorToProject, planeNormal ) / ( planeNormal.GetLengthSquared() ) ) * planeNormal );
	return projectedVector;
}

//-----------------------------------------------------------------------------------------------
Vec3 GetVectorProjectedOntoYZPlane( Vec3 const& vectorToProject )
{
	return Vec3( 0.f, vectorToProject.y, vectorToProject.z );
}

//-----------------------------------------------------------------------------------------------
Vec3 GetVectorProjectedOntoXZPlane( Vec3 const& vectorToProject )
{
	return Vec3( vectorToProject.x, 0.f, vectorToProject.z );
}

//-----------------------------------------------------------------------------------------------
Vec3 GetVectorProjectedOntoXYPlane( Vec3 const& vectorToProject )
{
	return Vec3( vectorToProject.x, vectorToProject.y, 0.f );
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideDisc2D( Vec2 const& point, Vec2 const& discCenter, float discRadius )
{
	float distanceFromCenterToPointSquared = GetDistanceSquared2D( discCenter, point );

	if( distanceFromCenterToPointSquared < ( discRadius * discRadius ) )
	{
		return true;
	}
	
	return false;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideAABB2D( Vec2 const& point, AABB2 const& alignedBox )
{
	return alignedBox.IsPointInside( point );
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideOBB2D( Vec2 const& point, OBB2 const& orientedBox )
{
	Vec2 pointInLocalSpace = orientedBox.GetLocalPosFromWorldPos( point );

	if( pointInLocalSpace.x >= orientedBox.m_halfDimensions.x )
	{
		return false;
	}
	if( pointInLocalSpace.x <= -orientedBox.m_halfDimensions.x )
	{
		return false;
	}

	if( pointInLocalSpace.y >= orientedBox.m_halfDimensions.y )
	{
		return false;
	}
	if( pointInLocalSpace.y <= -orientedBox.m_halfDimensions.y )
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideCapsule2D( Vec2 const& point, Vec2 const& boneStartPoint, Vec2 const& boneEndPoint, float radius )
{
	radius *= 0.5f;

	Vec2 boneStartToPoint = point - boneStartPoint;
	Vec2 boneStartToEnd = boneEndPoint - boneStartPoint;

	// Region 1: First Semi Circle
	if( boneStartToPoint.GetLengthSquared() < ( radius * radius ) )
	{
		return true;
	}
	
	// Region 2: Second Semi Circle
	Vec2 boneEndToPoint = point - boneEndPoint;
	if( boneEndToPoint.GetLengthSquared() < ( radius * radius ) )
	{
		return true;
	}

	// Region 3: Bone Area
	float pointDotBone = DotProduct2D( boneStartToPoint, boneStartToEnd ) / boneStartToEnd.GetLengthSquared();
	pointDotBone = GetClamped( pointDotBone, 0.f, 1.f );
	Vec2 closestPoint = boneStartPoint + ( boneStartToEnd * pointDotBone );
	if( GetDistanceSquared2D( point, closestPoint ) < ( radius * radius ) )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideTriangle2D( Vec2 const& point, Vec2 const& trianglePointA, Vec2 const& trianglePointB, Vec2 const& trianglePointC )
{
	// Region A
	Vec2 trianglePointAToPoint = Vec2( point.x - trianglePointA.x, point.y - trianglePointA.y );
	Vec2 trianglePointAToTrianglePointB = Vec2( trianglePointB.x - trianglePointA.x, trianglePointB.y - trianglePointA.y );
	Vec2 pointAToTrianglePointBPerp = trianglePointAToTrianglePointB.GetRotatedByMinus90Degrees();
	float distFromPointToAB = DotProduct2D( pointAToTrianglePointBPerp, trianglePointAToPoint );

	// Region B
	Vec2 trianglePointBToPoint = Vec2( point.x - trianglePointB.x, point.y - trianglePointB.y );
	Vec2 trianglePointBToTrianglePointC = Vec2( trianglePointC.x - trianglePointB.x, trianglePointC.y - trianglePointB.y );
	Vec2 pointBToTrianglePointCPerp = trianglePointBToTrianglePointC.GetRotatedByMinus90Degrees();
	float distFromPointToBC = DotProduct2D( pointBToTrianglePointCPerp, trianglePointBToPoint );

	// Region C
	Vec2 trianglePointCToPoint = Vec2( point.x - trianglePointC.x, point.y - trianglePointC.y );
	Vec2 trianglePointCToTrianglePointA = Vec2( trianglePointA.x - trianglePointC.x, trianglePointA.y - trianglePointC.y );
	Vec2 pointCToTrianglePointAPerp = trianglePointCToTrianglePointA.GetRotatedByMinus90Degrees();
	float distFromPointToCA = DotProduct2D( pointCToTrianglePointAPerp, trianglePointCToPoint );

	if( distFromPointToAB >= 0.f && distFromPointToBC >= 0.f && distFromPointToCA >= 0.f )
	{
		return true;
	}
	if( distFromPointToAB <= 0.f && distFromPointToBC <= 0.f && distFromPointToCA <= 0.f )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideOrientedSector2D( Vec2 const& point, Vec2 const& sectorTip, float sectorForwardDegrees, float sectorApertureDegrees, float sectorRadius )
{
	if( !IsPointInsideDisc2D( point, sectorTip, sectorRadius ) )
	{
		return false;
	}

	Vec2 tipToPoint = point - sectorTip;
	float angularDisplacementDegrees = GetShortestAngularDispDegrees( tipToPoint.GetOrientationDegrees(), sectorForwardDegrees );

	if( fabs( angularDisplacementDegrees ) >= sectorApertureDegrees * 0.5f )
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideDirectedSector2D( Vec2 const& point, Vec2 const& sectorTip, Vec2 const& sectorForwardNormal, float sectorApertureDegrees, float sectorRadius )
{
	sectorRadius *= 0.5f;

	if( !IsPointInsideDisc2D( point, sectorTip, sectorRadius ) )
	{
		return false;
	}

	Vec2 tipToPoint = point - sectorTip;
	float angularDisplacementDegrees = GetShortestAngularDispDegrees( tipToPoint.GetOrientationDegrees(), sectorForwardNormal.GetOrientationDegrees() );

	if( fabs( angularDisplacementDegrees ) >= sectorApertureDegrees * 0.5f )
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnDisc2D( Vec2 const& referencePosition, Vec2 const& discCenter, float discRadius )
{
	if( IsPointInsideDisc2D( referencePosition, discCenter, discRadius ) )
	{
		return referencePosition;
	}

	float angleToPoint = Atan2Degrees( referencePosition.y - discCenter.y, referencePosition.x - discCenter.x );
	Vec2 nearestPoint = discCenter + Vec2::MakeFromPolarDegrees( angleToPoint, discRadius );

	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnAABB2D( Vec2 const& referencePosition, AABB2 const& alignedBox )
{
	return alignedBox.GetNearestPoint( referencePosition );
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnOBB2D( Vec2 const& referencePosition, OBB2 const& orientedBox )
{
	Vec2 centerToRef = Vec2( referencePosition.x - orientedBox.m_center.x, referencePosition.y - orientedBox.m_center.y );
	float iDistFromCenterToRef = DotProduct2D( centerToRef, orientedBox.m_iBasisNormal );
	float jDistFromCenerToRef = DotProduct2D( centerToRef, orientedBox.m_iBasisNormal.GetRotatedBy90Degrees() );

	iDistFromCenterToRef = GetClamped( iDistFromCenterToRef, -orientedBox.m_halfDimensions.x, orientedBox.m_halfDimensions.x );
	jDistFromCenerToRef = GetClamped( jDistFromCenerToRef, -orientedBox.m_halfDimensions.y, orientedBox.m_halfDimensions.y );

	Vec2 nearestPoint = orientedBox.m_center + ( iDistFromCenterToRef * orientedBox.m_iBasisNormal ) + ( jDistFromCenerToRef * orientedBox.m_iBasisNormal.GetRotatedBy90Degrees() );
	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnInfiniteLine2D( Vec2 const& referencePosition, Vec2 const& pointOnLine,  Vec2 const& anotherPointOnLine )
{
	Vec2 pointToRef = Vec2( referencePosition.x - pointOnLine.x, referencePosition.y - pointOnLine.y );
	Vec2 pointToAnotherPoint = Vec2( anotherPointOnLine.x - pointOnLine.x, anotherPointOnLine.y - pointOnLine.y );
	Vec2 pointToNearestPoint = GetProjectedVector2D( pointToRef, pointToAnotherPoint );
	Vec2 nearestPoint = pointOnLine + pointToNearestPoint;
	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnLineSegment2D( Vec2 const& referencePosition, Vec2 const& startPoint, Vec2 const& endPoint )
{
	// Region 1: behind starting point
	Vec2 startToRef = Vec2( referencePosition.x - startPoint.x, referencePosition.y - startPoint.y );
	Vec2 startToEnd = Vec2( endPoint.x - startPoint.x, endPoint.y - startPoint.y );
	if( DotProduct2D( startToEnd, startToRef ) <= 0.f )
	{
		return startPoint;
	}

	// Region 2: behind ending point
	Vec2 endToRef = Vec2( referencePosition.x - endPoint.x, referencePosition.y - endPoint.y );
	if( DotProduct2D( startToEnd, endToRef ) >= 0.f )
	{
		return endPoint;
	}

	// Region 3: between start and end points
	return GetNearestPointOnInfiniteLine2D( referencePosition, startPoint, endPoint );
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideSphere( Vec3 const& point, Vec3 const& center, float radius )
{
	float distanceFromCenterToPointSquared = GetDistanceSquared3D( center, point );

	if( distanceFromCenterToPointSquared < ( radius * radius ) )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideAABB3D( Vec3 const& point, AABB3 const& alignedBox )
{
	return alignedBox.IsPointInside( point );
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideOBB3D( Vec3 const& point, OBB3 const& orientedBox )
{
	Vec3 pointInLocalSpace = orientedBox.GetLocalPosFromWorldPos( point );

	if( pointInLocalSpace.x < orientedBox.m_halfDimensions.x && pointInLocalSpace.x > -orientedBox.m_halfDimensions.x &&
		pointInLocalSpace.y < orientedBox.m_halfDimensions.y && pointInLocalSpace.y > -orientedBox.m_halfDimensions.y &&
		pointInLocalSpace.z < orientedBox.m_halfDimensions.z && pointInLocalSpace.z > -orientedBox.m_halfDimensions.z )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideYZPlaneSector( Vec3 const& point, Vec3 const& sectorTip, EulerAngles const& sectorForwardNormal, float sectorApertureDegrees )
{
	sectorApertureDegrees = GetClamped( sectorApertureDegrees, 0.f, 360.f );
	Vec3 tipToPoint = point - sectorTip;

	Mat44 sectorMatrix = sectorForwardNormal.GetAsMatrix_IFwd_JLeft_KUp().GetInverse();
	Vec3 localVector = sectorMatrix.TransformVectorQuantity3D( tipToPoint );
	Vec3 rollVector = GetVectorProjectedOntoYZPlane( localVector ).GetNormalized();

	//float angularDisplacementDegrees = GetAngleDegreesBetweenVectors3D( rollVector, Vec3( 0.f, 0.f, 1.f ) );
	float angularDisplacementDegrees = Atan2Degrees( rollVector.z, rollVector.y );

	if( fabs( angularDisplacementDegrees ) > sectorApertureDegrees * 0.5f )
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideXZPlaneSector( Vec3 const& point, Vec3 const& sectorTip, EulerAngles const& sectorForwardNormal, float sectorApertureDegrees )
{
	sectorApertureDegrees = GetClamped( sectorApertureDegrees, 0.f, 360.f );
	Vec3 tipToPoint = point - sectorTip;

	Mat44 sectorMatrix = sectorForwardNormal.GetAsMatrix_IFwd_JLeft_KUp().GetInverse();
	Vec3 localVector = sectorMatrix.TransformVectorQuantity3D( tipToPoint );
	Vec3 pitchVector = GetVectorProjectedOntoXZPlane( localVector ).GetNormalized();

	//float angularDisplacementDegrees = GetAngleDegreesBetweenVectors3D( pitchVector, Vec3( 1.f, 0.f, 0.f ) );
	float angularDisplacementDegrees = Atan2Degrees( pitchVector.z, pitchVector.x );

	if( fabs( angularDisplacementDegrees ) > sectorApertureDegrees * 0.5f )
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideXYPlaneSector( Vec3 const& point, Vec3 const& sectorTip, EulerAngles const& sectorForwardNormal, float sectorApertureDegrees )
{
	sectorApertureDegrees = GetClamped( sectorApertureDegrees, 0.f, 360.f );
	Vec3 tipToPoint = point - sectorTip;

	Mat44 sectorMatrix = sectorForwardNormal.GetAsMatrix_IFwd_JLeft_KUp().GetInverse();
	Vec3 localVector = sectorMatrix.TransformVectorQuantity3D( tipToPoint );
	Vec3 yawVector = GetVectorProjectedOntoXYPlane( localVector ).GetNormalized();

	//float angularDisplacementDegrees = GetAngleDegreesBetweenVectors3D( yawVector, Vec3( 1.f, 0.f, 0.f ) );
	float angularDisplacementDegrees = Atan2Degrees( yawVector.y, yawVector.x );

	if( fabs( angularDisplacementDegrees ) > sectorApertureDegrees * 0.5f )
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnSphere( Vec3 const& referencePosition, Vec3 const& center, float radius )
{
	if( IsPointInsideSphere( referencePosition, center, radius ) )
	{
		return referencePosition;
	}

	Vec3 nearestPoint = center + ( ( referencePosition - center ).GetNormalized() ) * radius;

	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnAABB3D( Vec3 const& referencePosition, AABB3 const& alignedBox )
{
	return alignedBox.GetNearestPoint( referencePosition );
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnZCylinder( Vec3 const& referencePosition, Vec3 const& bottomCenter, float radius, float height )
{
	Vec2 nearestPointXY = GetNearestPointOnDisc2D( Vec2( referencePosition.x, referencePosition.y ), Vec2( bottomCenter.x, bottomCenter.y ), radius );
	float nearestPointZ = GetClamped( referencePosition.z, bottomCenter.z, bottomCenter.z + height );

	return Vec3( nearestPointXY.x, nearestPointXY.y, nearestPointZ );
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnOBB3D( Vec3 const& point, OBB3 const& orientedBox )
{
	Vec3 pointInLocalSpace = orientedBox.GetLocalPosFromWorldPos( point );

	Vec3 closestPoint;
	closestPoint.x = GetClamped( pointInLocalSpace.x, -orientedBox.m_halfDimensions.x, orientedBox.m_halfDimensions.x );
	closestPoint.y = GetClamped( pointInLocalSpace.y, -orientedBox.m_halfDimensions.y, orientedBox.m_halfDimensions.y );
	closestPoint.z = GetClamped( pointInLocalSpace.z, -orientedBox.m_halfDimensions.z, orientedBox.m_halfDimensions.z );

	closestPoint = orientedBox.GetWorldPosFromLocalPos( closestPoint );
	return closestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnPlane3D( Vec3 const& point, Plane3D const& plane )
{
	float altitude = DotProduct3D( point, plane.m_normal ) - plane.m_distance;
	Vec3 nearestPoint = point - ( plane.m_normal * altitude );
	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsDisc2D( Vec2 rayStart, Vec2 rayFwdNormal, float rayLength, Vec2 discCenter, float discRadius )
{
	RaycastResult2D result; // defaults to miss
	result.m_rayStartPos = rayStart;
	result.m_rayFwdNormal = rayFwdNormal;
	result.m_rayMaxLength = rayLength;

	Vec2 rayLeftNormal = rayFwdNormal.GetRotatedBy90Degrees();
	Vec2 startToDisc = discCenter - rayStart;

	// Check if too far left or right
	float leftDistRayToDisc = DotProduct2D( startToDisc, rayLeftNormal );
	if( leftDistRayToDisc >= discRadius )
	{
		return result; // miss on the left
	}
	if( leftDistRayToDisc <= -discRadius )
	{
		return result; // miss on the right
	}

	// Check if too far front or back
	float fwdDistRayToDisc = DotProduct2D( startToDisc, rayFwdNormal );
	if( fwdDistRayToDisc >= rayLength + discRadius )
	{
		return result; // miss in front
	}
	if( fwdDistRayToDisc <= -discRadius )
	{
		return result; // miss in back
	}

	// Check if starting inside disc
	if( IsPointInsideDisc2D( rayStart, discCenter, discRadius ) )
	{
		result.m_didImpact = true;
		result.m_implactDist = 0.f;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -rayFwdNormal;
		return result;
	}

	// Calculate adjustment from impact point to nearest point to ray using Pythagorean theorem
	float adjustmentDistance = sqrtf( ( discRadius * discRadius ) - ( leftDistRayToDisc * leftDistRayToDisc ) );
 	float impactDistance = fwdDistRayToDisc - adjustmentDistance; 

	// Check if slightly far front or back
	if( impactDistance >= rayLength )
	{
		return result; // miss slightly in front
	}
	if( impactDistance <= 0.f )
	{
		return result; // miss slightly in the back
	}

	result.m_didImpact = true;
	result.m_implactDist = impactDistance;
	result.m_impactPos = rayStart + ( rayFwdNormal * impactDistance );
	result.m_impactNormal = ( result.m_impactPos - discCenter ).GetNormalized();

	return result;	
}

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsLines2D( Vec2 rayStart, Vec2 rayFwdNormal, float rayLength, Vec2 lineStart, Vec2 lineEnd )
{
	RaycastResult2D result; // defaults to miss
	result.m_rayStartPos = rayStart;
	result.m_rayFwdNormal = rayFwdNormal;
	result.m_rayMaxLength = rayLength;

	Vec2 rayLeftNormal = rayFwdNormal.GetRotatedBy90Degrees();
	Vec2 rayStartToLineStart = lineStart - rayStart;
	Vec2 rayStartToLineEnd = lineEnd - rayStart;

	// Check if both line points are to the right or left of the ray
	float rayLeftProjStart = DotProduct2D( rayStartToLineStart, rayLeftNormal );
	float rayLeftProjEnd = DotProduct2D( rayStartToLineEnd, rayLeftNormal );
	if( rayLeftProjStart * rayLeftProjEnd >= 0.f )
	{
		return result; // miss too far left or right
	}

	// Check if both points are in front or behind the ray
	float rayFwdProjStart = DotProduct2D( rayStartToLineStart, rayFwdNormal );
	float rayFwdProjEnd = DotProduct2D( rayStartToLineEnd, rayFwdNormal );
	if( rayFwdProjStart >= rayLength && rayFwdProjEnd >= rayLength )
	{
		return result; // miss too far in front
	}
	if( rayFwdProjStart <= 0.f && rayFwdProjEnd <= 0.f )
	{
		return result; // miss too far behind
	}

	// Check for near miss
	float lineSegHitFraction = rayLeftProjStart / ( rayLeftProjStart - rayLeftProjEnd );
	float impactDistance = rayFwdProjStart + ( lineSegHitFraction * ( rayFwdProjEnd - rayFwdProjStart ) );
	if( impactDistance >= rayLength )
	{
		return result; // miss slightly in front
	}
	if( impactDistance <= 0.f )
	{
		return result; // miss slightly behind
	}

	result.m_didImpact = true;
	result.m_implactDist = impactDistance;
	result.m_impactPos = rayStart + ( rayFwdNormal * impactDistance );
	result.m_impactNormal = ( lineEnd - lineStart ).GetNormalized().GetRotatedBy90Degrees();

	if( DotProduct2D( result.m_impactNormal, rayFwdNormal ) > 0.f )
	{
		result.m_impactNormal *= -1.f;
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsAABB2D( Vec2 rayStart, Vec2 rayFwdNormal, float rayLength, AABB2 const& box )
{
	RaycastResult2D result; // defaults to miss
	result.m_rayStartPos = rayStart;
	result.m_rayFwdNormal = rayFwdNormal;
	result.m_rayMaxLength = rayLength;

	// Check if ray is even near the box
	AABB2 rayBox = AABB2( rayStart, rayStart );
	Vec2 rayEnd = rayStart + rayFwdNormal * rayLength;
	rayBox.StretchToIncludePoint( rayEnd );
	if( !DoAABB2sOverlap( box, rayBox ) )
	{
		return result;
	}

	// Get the ranges when the ray's axis enter the box's
	Vec2 rayDir = rayFwdNormal * rayLength;

	float tXEnter = ( box.m_mins.x - rayStart.x ) / rayDir.x;
	float tXExit = ( box.m_maxs.x - rayStart.x ) / rayDir.x;

	float tYEnter = ( box.m_mins.y - rayStart.y ) / rayDir.y;
	float tYExit = ( box.m_maxs.y - rayStart.y ) / rayDir.y;

	if( tXEnter > tXExit )
	{
		std::swap( tXEnter, tXExit );
	}
	if( tYEnter > tYExit )
	{
		std::swap( tYEnter, tYExit );
	}
	float tEnter = std::max( tXEnter, tYEnter );

	// If the ranges overlap, there was an impact
	if( tYEnter > tXEnter && tYEnter < tXExit )
	{
		result.m_didImpact = true;
		result.m_impactPos = rayStart + rayDir * tEnter;

		if( box.m_mins.y >= rayStart.y )
		{
			result.m_impactNormal = Vec2( 0.f, -1.f );
		}
		else
		{
			result.m_impactNormal = Vec2( 0.f, 1.f );
		}

		result.m_implactDist = GetDistance2D( rayStart, result.m_impactPos );

		return result;
	}

	if( ( tXEnter > tYEnter && tXEnter < tYExit ) )
	{
		result.m_didImpact = true;
		result.m_impactPos = rayStart + rayDir * tEnter;

		if( box.m_mins.x >= rayStart.x )
		{
			result.m_impactNormal = Vec2( -1.f, 0.f );
		}
		else
		{
			result.m_impactNormal = Vec2( 1.f, 0.f );
		}

		result.m_implactDist = GetDistance2D( rayStart, result.m_impactPos );

		return result;
	}

	// The ray does not enter both the box's x and y zones at the same time
	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsSphere( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, Vec3 const& center, float radius )
{
	RaycastResult3D result; // defaults to miss
	result.m_rayStartPos = rayStart;
	result.m_rayFwdNormal = rayFwdNormal;
	result.m_rayMaxLength = rayLength;

	Vec3 startToSphere = center - rayStart;
	Vec3 rayCrossSphere = CrossProduct3D( rayFwdNormal, startToSphere );
	Vec3 rayLeftNormal = CrossProduct3D( rayCrossSphere, rayFwdNormal ).GetNormalized();

	// Check if too far left or right
	float leftDistRayToDisc = DotProduct3D( startToSphere, rayLeftNormal );
	if( leftDistRayToDisc >= radius )
	{
		return result; // miss on the left
	}
	if( leftDistRayToDisc <= -radius )
	{
		return result; // miss on the right
	}

	// Check if too far front or back
	float fwdDistRayToDisc = DotProduct3D( startToSphere, rayFwdNormal );
	if( fwdDistRayToDisc >= rayLength + radius )
	{
		return result; // miss in front
	}
	if( fwdDistRayToDisc <= -radius )
	{
		return result; // miss in back
	}

	// Check if starting inside disc
	if( IsPointInsideSphere( rayStart, center, radius ) )
	{
		result.m_didImpact = true;
		result.m_implactDist = 0.f;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -rayFwdNormal;
		return result;
	}

	// Calculate adjustment from impact point to nearest point to ray using Pythagorean theorem
	float adjustmentDistance = sqrtf( ( radius * radius ) - ( leftDistRayToDisc * leftDistRayToDisc ) );
	float impactDistance = fwdDistRayToDisc - adjustmentDistance;

	// Check if slightly far front or back
	if( impactDistance >= rayLength )
	{
		return result; // miss slightly in front
	}
	if( impactDistance <= 0.f )
	{
		return result; // miss slightly in the back
	}

	result.m_didImpact = true;
	result.m_implactDist = impactDistance;
	result.m_impactPos = rayStart + ( rayFwdNormal * impactDistance );
	result.m_impactNormal = ( result.m_impactPos - center ).GetNormalized();

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsAABB3D( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, AABB3 const& box )
{
	RaycastResult3D result;
	result.m_rayStartPos = rayStart;
	result.m_rayFwdNormal = rayFwdNormal;
	result.m_rayMaxLength = rayLength;

	Vec3 rayEnd = rayStart + ( rayFwdNormal * rayLength );

	// Raycast along XY
	float zDiff = rayEnd.z - rayStart.z;
	AABB2 box2D = AABB2( box.m_mins.x, box.m_mins.y, box.m_maxs.x, box.m_maxs.y );

	// Get projected ray length
	float rayXYLength = sqrtf( ( rayLength * rayLength ) - ( zDiff * zDiff ) );

	// Renormalize projected forward vector
	Vec2 rayXYFwd = Vec2( rayFwdNormal.x, rayFwdNormal.y ).GetNormalized();

	RaycastResult2D resultXY = RaycastVsAABB2D( Vec2( rayStart.x, rayStart.y ), rayXYFwd, rayXYLength, box2D );

	float tXYEnter = resultXY.m_implactDist / rayXYLength;
	float actualDist = tXYEnter * rayLength;

	// Raycast along Z
	if( resultXY.m_didImpact )
	{
		if( rayStart.z < box.m_mins.z && rayEnd.z < box.m_mins.z )
		{
			return result;
		}
		if( rayStart.z > box.m_maxs.z && rayEnd.z > box.m_maxs.z )
		{
			return result;
		}

		// Check if we hit the AABB3 from the side
		float impactZ = rayStart.z + ( rayFwdNormal.z * actualDist );
		if( impactZ >= box.m_mins.z && impactZ <= box.m_maxs.z )
		{
			result.m_didImpact = true;
			result.m_implactDist = actualDist;
			result.m_impactPos = rayStart + ( rayFwdNormal * actualDist );
			result.m_impactNormal = Vec3( resultXY.m_impactNormal.x, resultXY.m_impactNormal.y, 0.f );

			return result;
		}
	}

	// Check if we hit the AABB3 from the top
	float tTop = ( box.m_maxs.z - rayStart.z ) / rayFwdNormal.z;
	Vec3 impactPos = rayStart + ( rayFwdNormal * tTop );
	if( IsPointInsideAABB2D( Vec2( impactPos.x, impactPos.y ), box2D ) && tTop <= rayLength && tTop > 0.f )
	{
		result.m_didImpact = true;
		result.m_implactDist = tTop;
		result.m_impactPos = impactPos;
		result.m_impactNormal = Vec3( 0.f, 0.f, 1.f );

		return result;
	}

	// Check if we hit the AABB3 from the bottom
	float tBottom = ( box.m_mins.z - rayStart.z ) / rayFwdNormal.z;
	impactPos = rayStart + ( rayFwdNormal * tBottom );
	if( IsPointInsideAABB2D( Vec2( impactPos.x, impactPos.y ), box2D ) && tBottom <= rayLength && tBottom > 0.f )
	{
		result.m_didImpact = true;
		result.m_implactDist = tBottom;
		result.m_impactPos = impactPos;
		result.m_impactNormal = Vec3( 0.f, 0.f, -1.f );

		return result;
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsCylinder( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, Vec3 const& cylinderStart, float cylinderRadius, float cylinderHeight )
{
	RaycastResult3D result; // defaults to miss
	result.m_rayStartPos = rayStart;
	result.m_rayFwdNormal = rayFwdNormal;
	result.m_rayMaxLength = rayLength;

	Vec3 rayEnd = rayStart + ( rayFwdNormal * rayLength );
	Vec3 cylinderEnd = Vec3( cylinderStart.x, cylinderStart.y, cylinderStart.z + cylinderHeight );

	// Raycast along XY
	float zDiff = rayEnd.z - rayStart.z;

	// Get projected ray length
	float rayXYLength = sqrtf( ( rayLength * rayLength ) - ( zDiff * zDiff ) );

	// Renormalize projected forward vector
	Vec2 rayXYFwd = Vec2( rayFwdNormal.x, rayFwdNormal.y ).GetNormalized();

	RaycastResult2D resultXY = RaycastVsDisc2D( Vec2( rayStart.x, rayStart.y ), rayXYFwd, rayXYLength, Vec2( cylinderStart.x, cylinderStart.y ), cylinderRadius );
	
	//-----------------------------------------------------------------------------------------------

	float tXYEnter = resultXY.m_implactDist / rayXYLength;
	float actualDist = tXYEnter * rayLength;

	//-----------------------------------------------------------------------------------------------
	// Raycast along Z
	if( resultXY.m_didImpact )
	{
		// Check if ray is entirely below cylinder (NOTE: might not work on oriented cylinders?)
		if( rayStart.z < cylinderStart.z && rayEnd.z < cylinderStart.z )
		{
			return result;
		}
		// Check if ray is entirely above cylinder (NOTE: might not work on oriented cylinders?)
		if( rayStart.z > cylinderEnd.z && rayEnd.z > cylinderEnd.z )
		{
			return result;
		}

		// Check if we hit the cylinder from the side
		float impactZ = rayStart.z + ( rayFwdNormal.z * actualDist );
		if( impactZ >= cylinderStart.z && impactZ <= cylinderEnd.z )
		{
			result.m_didImpact = true;
			result.m_implactDist = actualDist;
			result.m_impactPos = rayStart + ( rayFwdNormal * actualDist );
			result.m_impactNormal = Vec3( resultXY.m_impactNormal.x, resultXY.m_impactNormal.y, 0.f );

			return result;
		}
	}

	// Check if we hit the cylinder from the top
	float tTop = ( cylinderEnd.z - rayStart.z ) / rayFwdNormal.z;
	Vec3 impactPos = rayStart + ( rayFwdNormal * tTop );
	if( IsPointInsideDisc2D( Vec2( impactPos.x, impactPos.y ), Vec2( cylinderEnd.x, cylinderEnd.y ), cylinderRadius ) && tTop <= rayLength && tTop > 0.f )
	{
		result.m_didImpact = true;
		result.m_implactDist = tTop;
		result.m_impactPos = impactPos;
		result.m_impactNormal = Vec3( 0.f, 0.f, 1.f );

		return result;
	}

	// Check if we hit the cylinder from the bottom
	float tBottom = ( cylinderStart.z - rayStart.z ) / rayFwdNormal.z;
	impactPos = rayStart + ( rayFwdNormal * tBottom );
	if( IsPointInsideDisc2D( Vec2( impactPos.x, impactPos.y ), Vec2( cylinderStart.x, cylinderStart.y ), cylinderRadius ) && tBottom <= rayLength && tTop > 0.f )
	{
		result.m_didImpact = true;
		result.m_implactDist = tBottom;
		result.m_impactPos = impactPos;
		result.m_impactNormal = Vec3( 0.f, 0.f, -1.f );

		return result;
	}	

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsOBB3D( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, OBB3 box )
{
	RaycastResult3D result;
	result.m_rayStartPos = rayStart;
	result.m_rayFwdNormal = rayFwdNormal;
	result.m_rayMaxLength = rayLength;

	// Convert To Local Space
	Vec3 rayStartLocal = box.GetLocalPosFromWorldPos( rayStart );
	Vec3 rayFwdNormalLocal = box.GetLocalDirFromWorldDir( rayFwdNormal ).GetNormalized();
	Vec3 rayEndLocal = rayStartLocal + ( rayFwdNormalLocal * rayLength );

	// Raycast along XY
	float zDiff = rayEndLocal.z - rayStartLocal.z;
	AABB2 box2D = AABB2( -box.m_halfDimensions.x, -box.m_halfDimensions.y, box.m_halfDimensions.x, box.m_halfDimensions.y );

	// Get projected ray length
	float rayXYLength = sqrtf( ( rayLength * rayLength ) - ( zDiff * zDiff ) );

	// Renormalize projected forward vector
	Vec2 rayXYFwd = Vec2( rayFwdNormalLocal.x, rayFwdNormalLocal.y ).GetNormalized();

	RaycastResult2D resultXY = RaycastVsAABB2D( Vec2( rayStartLocal.x, rayStartLocal.y ), rayXYFwd, rayXYLength, box2D );

	float tXYEnter = resultXY.m_implactDist / rayXYLength;
	float actualDist = tXYEnter * rayLength;

	// Raycast along Z
	if( resultXY.m_didImpact )
	{
		if( rayStartLocal.z < -box.m_halfDimensions.z && rayEndLocal.z < -box.m_halfDimensions.z )
		{
			return result;
		}
		if( rayStartLocal.z > box.m_halfDimensions.z && rayEndLocal.z > box.m_halfDimensions.z )
		{
			return result;
		}

		// Check if we hit the OBB3 from the side
		float impactZ = rayStartLocal.z + ( rayFwdNormalLocal.z * actualDist );
		if( impactZ >= -box.m_halfDimensions.z && impactZ <= box.m_halfDimensions.z )
		{
			result.m_didImpact = true;
			result.m_implactDist = actualDist;
			result.m_impactPos = box.GetWorldPosFromLocalPos( rayStartLocal + ( rayFwdNormalLocal * actualDist ) );
			result.m_impactNormal = box.GetWorldDirFromLocalDir( Vec3( resultXY.m_impactNormal.x, resultXY.m_impactNormal.y, 0.f ) ).GetNormalized();

			return result;
		}
	}

	// Check if we hit the OB3 from the top
	float tTop = ( box.m_halfDimensions.z - rayStartLocal.z ) / rayFwdNormalLocal.z;
	Vec3 impactPos = rayStartLocal + ( rayFwdNormalLocal * tTop );
	if( IsPointInsideAABB2D( Vec2( impactPos.x, impactPos.y ), box2D ) && tTop <= rayLength && tTop > 0.f )
	{
		result.m_didImpact = true;
		result.m_implactDist = tTop;
		result.m_impactPos = box.GetWorldPosFromLocalPos( impactPos );
		result.m_impactNormal = box.GetWorldDirFromLocalDir( Vec3( 0.f, 0.f, 1.f ) ).GetNormalized();

		return result;
	}

	// Check if we hit the OBB3 from the bottom
	float tBottom = ( -box.m_halfDimensions.z - rayStartLocal.z ) / rayFwdNormalLocal.z;
	impactPos = rayStartLocal + ( rayFwdNormalLocal * tBottom );
	if( IsPointInsideAABB2D( Vec2( impactPos.x, impactPos.y ), box2D ) && tBottom <= rayLength && tTop > 0.f )
	{
		result.m_didImpact = true;
		result.m_implactDist = tBottom;
		result.m_impactPos = box.GetWorldPosFromLocalPos( impactPos );
		result.m_impactNormal = box.GetWorldDirFromLocalDir( Vec3( 0.f, 0.f, -1.f ) ).GetNormalized();

		return result;
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsPlane3D( Vec3 const& rayStart, Vec3 const& rayFwdNormal, float rayLength, Plane3D plane )
{
	RaycastResult3D result;
	result.m_rayStartPos = rayStart;
	result.m_rayFwdNormal = rayFwdNormal;
	result.m_rayMaxLength = rayLength;

	bool isStartInFront = plane.IsPointInFrontOfMe( rayStart );
	Vec3 rayEnd = ( rayFwdNormal * rayLength ) + rayStart;
	bool isEndInFront = plane.IsPointInFrontOfMe( rayEnd );
	if( ( isStartInFront && isEndInFront ) || ( !isStartInFront && !isEndInFront ) )
	{
		return result;
	}

	float altitude = DotProduct3D( rayStart, plane.m_normal ) - plane.m_distance;
	float perpNormLength = -DotProduct3D( rayFwdNormal, plane.m_normal );

	if( altitude > plane.m_distance )
	{
		result.m_didImpact = true;
		result.m_implactDist = altitude / perpNormLength;
		result.m_impactPos = ( rayFwdNormal * result.m_implactDist ) + rayStart;
		result.m_impactNormal = plane.m_normal;
	}
	else
	{
		result.m_didImpact = true;
		result.m_implactDist = altitude / perpNormLength;
		result.m_impactPos = ( rayFwdNormal * result.m_implactDist ) + rayStart;
		result.m_impactNormal = -plane.m_normal;
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnCapsule2D( Vec2 const& referencePosition, Vec2 const& boneStart, Vec2 const& boneEnd, float radius )
{
	radius *= 0.5f;

	Vec2 boneStartToRef = referencePosition - boneStart;
	Vec2 boneStartToEnd = boneEnd - boneStart;

	// Region 1: First Semi Circle
	if( DotProduct2D( boneStartToRef, boneStartToEnd ) <= 0.f )
	{
		return GetNearestPointOnDisc2D( referencePosition, boneStart, radius );
	}

	// Region 2: Second Semi Circle
	Vec2 boneEndToRef = referencePosition - boneEnd;
	if( DotProduct2D( boneEndToRef, boneStartToEnd ) >= 0.f )
	{
		return GetNearestPointOnDisc2D( referencePosition, boneEnd, radius );
	}

	// Region 3: Bone Area
	Vec2 projFromRefToBone = GetProjectedVector2D( boneStartToRef, boneStartToEnd );
	Vec2 nearestPointOnBone = boneStart + projFromRefToBone;
	if( GetDistance2D( referencePosition, nearestPointOnBone ) <= radius )
	{
		return referencePosition;
	}

	Vec2 lineToRadius = ( referencePosition - nearestPointOnBone).GetNormalized();
	Vec2 nearestPoint = nearestPointOnBone + ( lineToRadius * radius );
	return nearestPoint;
}
	
//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnTriangle2D( Vec2 const& referencePosition, Vec2 const& pointA, Vec2 const& pointB, Vec2 const& pointC )
{
	// Region 1: Behind Point A
	Vec2 pointAToRef = referencePosition - pointA;
	Vec2 pointAToPointB = pointB - pointA;
	Vec2 pointAToPointC = pointC - pointA;

	if( DotProduct2D( pointAToPointB, pointAToRef ) <= 0.f && DotProduct2D( pointAToPointC, pointAToRef ) <= 0.f ) // Check if behind Point A
	{
		return pointA;
	}

	// Region 2: Behind Point B
	Vec2 pointBToRef = referencePosition - pointB;
	Vec2 pointBToPointA = pointA - pointB;
	Vec2 pointBToPointC = pointC - pointB;
	if( DotProduct2D( pointBToPointA, pointBToRef ) <= 0.f && DotProduct2D( pointBToPointC, pointBToRef ) <= 0.f ) // Check if behind Point B
	{
		return pointB;
	}

	// Region 3: Behind Point C
	Vec2 pointCToRef = referencePosition - pointC;
	Vec2 pointCToPointA = pointA - pointC;
	Vec2 pointCToPointB = pointB - pointC;
	if( DotProduct2D( pointCToPointA, pointCToRef ) <= 0.f && DotProduct2D( pointCToPointB, pointCToRef ) <= 0.f )	// Check if behind Point C
	{
		return pointC;
	}

	// Region 4: Line AB
	if( DotProduct2D( pointAToPointB.GetRotatedBy90Degrees(), pointAToRef ) <= 0.f && DotProduct2D( pointBToPointA, pointBToRef ) >= 0.f )
	{
		return GetNearestPointOnInfiniteLine2D( referencePosition, pointA, pointB );
	}

	// Region 5: Line BC
	if ( DotProduct2D( pointBToPointC.GetRotatedBy90Degrees(), pointBToRef ) <= 0.f && DotProduct2D( pointCToPointB, pointCToRef ) >= 0.f )
	{
		return GetNearestPointOnInfiniteLine2D( referencePosition, pointB, pointC );
	}

	// Region 6: Line CA
	if( DotProduct2D( pointCToPointA.GetRotatedBy90Degrees(), pointCToRef ) <= 0.f && DotProduct2D( pointAToPointC, pointAToRef ) >= 0.f )
	{
		return GetNearestPointOnInfiniteLine2D( referencePosition, pointC, pointA );
	}

	return referencePosition;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnSector2D( Vec2 const& referencePosition, Vec2 const& sectorTip, Vec2 const& sectorForwardNormal, float sectorApertureDegrees, float sectorRadius )
{
	if( IsPointInsideDirectedSector2D( referencePosition, sectorTip, sectorForwardNormal, sectorApertureDegrees, sectorRadius ) )
	{
		return referencePosition;
	}

	float halfRadius = sectorRadius * 0.5f;
	
	float rightDegrees = sectorForwardNormal.GetOrientationDegrees() - ( sectorApertureDegrees * 0.5f );
	float leftDegrees = sectorForwardNormal.GetOrientationDegrees() + ( sectorApertureDegrees * 0.5f );
	float cosRight = CosDegrees( rightDegrees );
	float sinRight = SinDegrees( rightDegrees );
	float cosLeft = CosDegrees( leftDegrees );
	float sinLeft = SinDegrees( leftDegrees );

	Vec2 rightPoint = Vec2( sectorTip.x + halfRadius * cosRight, sectorTip.y + halfRadius * sinRight );
	Vec2 leftPoint = Vec2( sectorTip.x + halfRadius * cosLeft, sectorTip.y + halfRadius * sinLeft );

	Vec2 tipToPoint = ( referencePosition - sectorTip );
	Vec2 tipToRight = ( rightPoint - sectorTip );
	Vec2 tipToLeft = ( leftPoint - sectorTip );

	float fwdDotRight = DotProduct2D( sectorForwardNormal, tipToRight.GetNormalized() );
	float fwdDotRef = DotProduct2D( sectorForwardNormal, tipToPoint.GetNormalized() );

	if( fwdDotRef >= fwdDotRight && fwdDotRef <= 1.f )
	{
		float r = tipToPoint.GetLength();
		float theta = tipToPoint.GetOrientationDegrees();
		
		r = GetClamped( r, 0.f, halfRadius );
		Vec2 nearestPoint = Vec2::MakeFromPolarDegrees( theta, r ) + sectorTip;
		return nearestPoint;
	}

	Vec2 rightRot = tipToRight.GetRotatedByMinus90Degrees();
	Vec2 leftRot = tipToLeft.GetRotatedBy90Degrees();
		
	Vec2 rightNearest = GetNearestPointOnLineSegment2D( referencePosition, sectorTip, rightPoint );
	Vec2 leftNearest = GetNearestPointOnLineSegment2D( referencePosition, sectorTip, leftPoint );

	float pointToRightNear = ( rightNearest - referencePosition ).GetLengthSquared();
	float pointToLeftNear = ( leftNearest - referencePosition ).GetLengthSquared();
	if( pointToRightNear < pointToLeftNear /*&& pointToRightNear < tipToPoint.GetLengthSquared()*/ )
	{
		return rightNearest;
	}
	if( pointToLeftNear < pointToRightNear/* && pointToLeftNear < tipToPoint.GetLengthSquared()*/ )
	{
		return leftNearest;
	}

	return sectorTip;
}

// Geometric Querys 2D
//-----------------------------------------------------------------------------------------------
bool DoDiscsOverlap( Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB )
{
	float distanceBetweenCentersSqrd = GetDistanceSquared2D( centerA, centerB );

	if( distanceBetweenCentersSqrd < ( radiusA + radiusB ) * ( radiusA + radiusB ) )
	{
		return true;
	}
	else
	{
		return false;
	}
}

//-----------------------------------------------------------------------------------------------
bool DoAABB2sOverlap( AABB2 const& boxA, AABB2 const& boxB )
{
	if( boxA.m_maxs.x < boxB.m_mins.x || boxA.m_mins.x > boxB.m_maxs.x || boxA.m_maxs.y < boxB.m_mins.y || boxA.m_mins.y > boxB.m_maxs.y )
	{
		return false;
	}

	return true;
}

// Push Out Of 2D
//-----------------------------------------------------------------------------------------------
bool PushDiscOutOfFixedPoint2D( Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedPoint )
{
	if( !IsPointInsideDisc2D( fixedPoint, mobileDiscCenter, discRadius ) )
	{
		return false;
	}

	Vec2 pushVectorNormalizied = ( mobileDiscCenter - fixedPoint ).GetNormalized();

	float overlapDistance = discRadius - GetDistance2D( mobileDiscCenter, fixedPoint );

	Vec2 pushVector = pushVectorNormalizied * overlapDistance;

	mobileDiscCenter += pushVector;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscOutOfFixedDisc2D( Vec2& mobileDiscCenter, float mobileDiscRadius, Vec2 const& fixedDiscCenter, float fixedDiscRadius )
{
	if( !DoDiscsOverlap( mobileDiscCenter, mobileDiscRadius, fixedDiscCenter, fixedDiscRadius ) )
	{
		return false;
	} 

	Vec2 pushVectorNormalizied = ( mobileDiscCenter - fixedDiscCenter ).GetNormalized();

	float overlapDepth = mobileDiscRadius + fixedDiscRadius - GetDistance2D( mobileDiscCenter, fixedDiscCenter );

	Vec2 pushVector = pushVectorNormalizied * overlapDepth;

	mobileDiscCenter += pushVector;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscsOutOfEachOther2D( Vec2& centerA, float radiusA, Vec2& centerB, float radiusB )
{
	if( !DoDiscsOverlap( centerA, radiusA, centerB, radiusB ) )
	{
		return false;
	}

	Vec2 pushVectorNormalizied = ( centerA - centerB ).GetNormalized();

	float overlapDepth = radiusA + radiusB - GetDistance2D( centerA, centerB );

	Vec2 pushVector = pushVectorNormalizied * overlapDepth * 0.5f;

	centerA += pushVector;
	centerB -= pushVector;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscOutOfFixedAABB2D( Vec2& mobileDiscCenter, float discRadius, AABB2 const& fixedBox )
{
	Vec2 nearestPoint = fixedBox.GetNearestPoint( mobileDiscCenter );

	if( !IsPointInsideDisc2D( nearestPoint, mobileDiscCenter, discRadius ) )
	{
		return false;
	}

	Vec2 pushVectorNormalizied = ( mobileDiscCenter - nearestPoint ).GetNormalized();

	float overlapDistance = discRadius - GetDistance2D( mobileDiscCenter, nearestPoint );

	Vec2 pushVector = pushVectorNormalizied * overlapDistance;

	mobileDiscCenter += pushVector;

	return true;
}

// Bounce Off Of 2D
//-----------------------------------------------------------------------------------------------
bool BounceDiscOffOfFixedDisc( Vec2& mobileDiscCenter, float mobileDiscRadius, Vec2& mobileDiscVelocity, Vec2 fixedDiscCenter, float fixedDiscRadius, float mobileElasticity /*= 1.f*/, float fixedElasticity /*= 1.f */ )
{
	if( !DoDiscsOverlap( mobileDiscCenter, mobileDiscRadius, fixedDiscCenter, fixedDiscRadius ) )
	{
		return false;
	}

	Vec2 impactNormal = ( mobileDiscCenter - fixedDiscCenter ).GetNormalized();
	float velAlongNormal = DotProduct2D( mobileDiscVelocity, impactNormal );
	Vec2 velProjOntoNormal = velAlongNormal * impactNormal;
	Vec2 velTangent = mobileDiscVelocity - velProjOntoNormal;
	if( velAlongNormal < 0.f )
	{
		float totalElasticity = mobileElasticity * fixedElasticity;
		mobileDiscVelocity = ( velTangent + ( -velProjOntoNormal * totalElasticity ) );
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool BounceDiscOffOfFixedPoint( Vec2& mobileDiscCenter, float mobileDiscRadius, Vec2& mobileDiscVelocity, Vec2 fixedPoint, float mobileElasticity /*= 1.f*/, float fixedElasticity /*= 1.f */ )
{
	if( !IsPointInsideDisc2D( fixedPoint, mobileDiscCenter, mobileDiscRadius ) )
	{
		return false;
	}

	Vec2 impactNormal = ( mobileDiscCenter - fixedPoint ).GetNormalized();
	float velAlongNormal = DotProduct2D( mobileDiscVelocity, impactNormal );
	Vec2 velProjOntoNormal = velAlongNormal * impactNormal;
	Vec2 velTangent = mobileDiscVelocity - velProjOntoNormal;
	if( velAlongNormal < 0.f )
	{
		float totalElasticity = mobileElasticity * fixedElasticity;
		mobileDiscVelocity = ( velTangent + ( -velProjOntoNormal * totalElasticity ) );
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool BounceDiscsOffOfEachOther( Vec2& discCenterA, float discRadiusA, Vec2& discVelocityA, Vec2& discCenterB, float discRadiusB, Vec2& discVelocityB, float elasticityA /*= 1.f*/, float elasticityB /*= 1.f */ )
{
	if( !PushDiscsOutOfEachOther2D( discCenterA, discRadiusA, discCenterB, discRadiusB ) )
	{
		return false;
	}

	float totalElasticity = elasticityA * elasticityB;

	Vec2 impactNormalA = ( discCenterA - discCenterB ).GetNormalized();
	Vec2 impactNormalB = -impactNormalA;

	Vec2 velProjOntoNormalA = DotProduct2D( discVelocityA, impactNormalA ) * impactNormalA;
	Vec2 velProjOntoNormalB = DotProduct2D( discVelocityB, impactNormalB ) * impactNormalB;

	Vec2 velTangentA = discVelocityA - velProjOntoNormalA;
	Vec2 velTangentB = discVelocityB - velProjOntoNormalB;

	if( ArePointsConverging( discCenterA, discVelocityA, discCenterB, discVelocityB ) )
	{
		float relativeSpeed = DotProduct2D( discVelocityA, discVelocityB );
		if( relativeSpeed > 0.f )
		{
			if( discVelocityA.GetLengthSquared() > discVelocityB.GetLengthSquared() )
			{
				velProjOntoNormalB *= -1.f;
			}
			else
			{
				velProjOntoNormalA *= -1.f;
			}
		}

		discVelocityA = ( velTangentA + ( -velProjOntoNormalA * totalElasticity ) );
		discVelocityB = ( velTangentB + ( -velProjOntoNormalB * totalElasticity ) );
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool ArePointsConverging( Vec2 pointAPosition, Vec2 pointAVelocity, Vec2 pointBPosition, Vec2 pointBVelocity )
{
	Vec2 impactNormal = ( pointBPosition - pointAPosition ).GetNormalized();
	Vec2 relativeVelocity = ( pointBVelocity - pointAVelocity );

	float velAlongNormal = DotProduct2D( relativeVelocity, impactNormal );

	if( velAlongNormal < 0.f )
	{
		return true;
	}

	return false;
}

// Geometric Querys 3D
//-----------------------------------------------------------------------------------------------
bool DoAABB3sOverlap( AABB3 const& boxA, AABB3 const& boxB )
{
	if( boxA.m_maxs.x < boxB.m_mins.x || boxA.m_mins.x > boxB.m_maxs.x || 
		boxA.m_maxs.y < boxB.m_mins.y || boxA.m_mins.y > boxB.m_maxs.y ||
		boxA.m_maxs.z < boxB.m_mins.z || boxA.m_mins.z > boxB.m_maxs.z )
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool DoSpheresOverlap( Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB )
{
	float distanceBetweenCenters = GetDistance3D( centerA, centerB );

	if( distanceBetweenCenters <= radiusA - radiusB ||
		distanceBetweenCenters <= radiusB - radiusA ||
		distanceBetweenCenters < radiusA + radiusB )
	{
		return true;
	}
	else
	{
		return false;
	}
}

//-----------------------------------------------------------------------------------------------
bool DoZCylindersOverlap( Vec3 const& bottomCenterA, float radiusA, float heightA, Vec3 const& bottomCenterB, float radiusB, float heightB )
{
	// Check for XY Overlap
	if( !DoDiscsOverlap( Vec2( bottomCenterA ), radiusA, Vec2( bottomCenterB ), radiusB ) )
	{
		return false;
	}

	// Check for Z Overlap
	if( bottomCenterA.z > bottomCenterB.z && bottomCenterA.z < bottomCenterB.z + heightB )
	{
		return true;
	}
	if( bottomCenterB.z > bottomCenterA.z && bottomCenterB.z < bottomCenterA.z + heightA )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool DoAABB3AndSphereOverlap( AABB3 const& box, Vec3 const& sphereCenter, float sphereRadius )
{
	Vec3 nearestPoint = box.GetNearestPoint( sphereCenter );
	if( IsPointInsideSphere( nearestPoint, sphereCenter, sphereRadius ) )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool DoAAABB3AndZCylinderOverlap( AABB3 const& box, Vec3 const& cylinderBottomCenter, float cylinderRadius, float cylinderHeight )
{
	// Check for XY Overlap
	Vec2 nearestPointXY = GetNearestPointOnAABB2D( Vec2( cylinderBottomCenter ), AABB2( box ) );
	if( !IsPointInsideDisc2D( nearestPointXY, Vec2( cylinderBottomCenter ), cylinderRadius ) )
	{
		return false;
	}

	// Check for Z Overlap
	if( box.m_mins.z > cylinderBottomCenter.z && box.m_mins.z < cylinderBottomCenter.z + cylinderHeight )
	{
		return true;
	}
	if( box.m_maxs.z > cylinderBottomCenter.z && box.m_maxs.z < cylinderBottomCenter.z + cylinderHeight )
	{
		return true;
	}
	if( cylinderBottomCenter.z > box.m_mins.z && cylinderBottomCenter.z + cylinderHeight < box.m_maxs.z )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool DoSphereAndZCylinderOverlap( Vec3 const& sphereCenter, float sphereRadius, Vec3 const& cylinderBottomCenter, float cylinderRadius, float cylinderHeight )
{
	Vec3 nearestPoint = GetNearestPointOnZCylinder( sphereCenter, cylinderBottomCenter, cylinderRadius, cylinderHeight );
	if( IsPointInsideSphere( nearestPoint, sphereCenter, sphereRadius ) )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool DoOBB3AndSphereOverlap( OBB3 const& box, Vec3 const& sphereCenter, float sphereRadius )
{
	Vec3 nearestPoint = GetNearestPointOnOBB3D( sphereCenter, box );
	if( IsPointInsideSphere( nearestPoint, sphereCenter, sphereRadius ) )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool DoPlaneAndSphereOverlap( Plane3D const& plane, Vec3 const& sphereCenter, float sphereRadius )
{
	Vec3 planeNearestPoint = GetNearestPointOnPlane3D( sphereCenter, plane );
	Vec3 sphereNearestPoint = GetNearestPointOnSphere( planeNearestPoint, sphereCenter, sphereRadius );
	if( planeNearestPoint == sphereNearestPoint )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool DoPlaneAndAABB3Overlap( Plane3D const& plane, AABB3 const& box )
{
	Vec3 cornerPoints[ 8 ];
	box.GetCornerPoints( cornerPoints );

	bool isInFront = plane.IsPointInFrontOfMe( cornerPoints[ 0 ] );
	for( int cornerIndex = 1; cornerIndex < 8; cornerIndex++ )
	{
		if( plane.IsPointInFrontOfMe( cornerPoints[ cornerIndex ] ) != isInFront )
		{
			return true;
		}
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool DoPlaneAndOBB3Overlap( Plane3D const& plane, OBB3 const& box )
{
	Vec3 cornerPoints[ 8 ];
	box.GetCornerPoints( cornerPoints );

	bool isInFront = plane.IsPointInFrontOfMe( cornerPoints[ 0 ] );
	for( int cornerIndex = 1; cornerIndex < 8; cornerIndex++ )
	{
		if( plane.IsPointInFrontOfMe( cornerPoints[ cornerIndex ] ) != isInFront )
		{
			return true;
		}
	}

	return false;
}

// Push Out Of 3D
//-----------------------------------------------------------------------------------------------
bool PushCylinderOutOfFixedCylinder( Vec3& mobileDiscCenter, float mobileDiscHeight, float mobileDiscRadius, Vec3 const& fixedDiscCenter, float fixedDiscHeight, float fixedDiscRadius )
{
	// XY
	Vec2 mobileCenterXY = Vec2( mobileDiscCenter );
	Vec2 fixedCenterXY = Vec2( fixedDiscCenter );

	if( !DoDiscsOverlap( mobileCenterXY, mobileDiscRadius, fixedCenterXY, fixedDiscRadius ) )
	{
		return false;
	}

	Vec2 pushVectorNormalizied = ( mobileCenterXY - fixedCenterXY ).GetNormalized();
	Vec3 pushVectorNormaliziedXY = Vec3( pushVectorNormalizied.x, pushVectorNormalizied.y, 0.f );

	float overlapDepthXY = mobileDiscRadius + fixedDiscRadius - GetDistance2D( mobileCenterXY, fixedCenterXY );

	// Z
	float mobileTop = mobileDiscCenter.z + mobileDiscHeight;
	float fixedTop = fixedDiscCenter.z + fixedDiscHeight;
	float overlapDepthZ;

	if( mobileTop > fixedDiscCenter.z && mobileTop <= fixedTop )
	{
		overlapDepthZ = mobileTop - fixedDiscCenter.z;
	}
	else if( fixedTop > mobileDiscCenter.z && fixedTop <= mobileTop )
	{
		overlapDepthZ = fixedTop - mobileDiscCenter.z;
	}
	else
	{
		return false;
	}

	if( overlapDepthXY < overlapDepthZ )
	{
		Vec3 pushVector = pushVectorNormaliziedXY * overlapDepthXY;
		mobileDiscCenter += pushVector;
	}
	else
	{
		float pushAmount = overlapDepthZ;
		if( mobileDiscCenter.z < fixedDiscCenter.z )
		{
			mobileDiscCenter.z -= pushAmount;
		}
		else
		{
			mobileDiscCenter.z += pushAmount;
		}
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushCylindersOutOfEachOther( Vec3& centerA, float heightA, float radiusA, Vec3& centerB, float heightB, float radiusB )
{
	// XY
	Vec2 centerAXY = Vec2( centerA );
	Vec2 centerBXY = Vec2( centerB );

	if( !DoDiscsOverlap( centerAXY, radiusA, centerBXY, radiusB ) )
	{
		return false;
	}

	Vec2 pushVectorNormalizied = ( centerAXY - centerBXY ).GetNormalized();
	Vec3 pushVectorNormaliziedXY = Vec3( pushVectorNormalizied.x, pushVectorNormalizied.y, 0.f );

	float overlapDepthXY = radiusA + radiusB - GetDistance2D( centerAXY, centerBXY );

	// Z
	float aTop = centerA.z + heightA;
	float bTop = centerB.z + heightB;
	float overlapDepthZ;

	if( aTop > centerB.z && aTop <= bTop )
	{
		overlapDepthZ = aTop - centerB.z;
	}
	else if( bTop > centerA.z && bTop <= aTop )
	{
		overlapDepthZ = bTop - centerA.z;
	}
	else
	{
		return false;
	}

	if( overlapDepthXY < overlapDepthZ )
	{
		Vec3 pushVector = pushVectorNormaliziedXY * overlapDepthXY * 0.5f;
		centerA += pushVector;
		centerB -= pushVector;
	}
	else
	{
		float pushAmount = overlapDepthZ * 0.5f;
		if( centerA.z < centerB.z )
		{
			centerA.z -= pushAmount;
			centerB.z += pushAmount;
		}
		else
		{
			centerA.z += pushAmount;
			centerB.z -= pushAmount;
		}
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushCylinderOutOfFixedAABB2D( Vec3& mobileDiscCenter, float discRadius, AABB2 const& fixedBox )
{
	Vec2 nearestPoint = fixedBox.GetNearestPointXY( mobileDiscCenter );
	Vec2 mobileDiscCenterXY = Vec2( mobileDiscCenter.x, mobileDiscCenter.y );

	if( !IsPointInsideDisc2D( nearestPoint, mobileDiscCenterXY, discRadius ) )
	{
		return false;
	}

	Vec2 pushVectorNormalizied = ( mobileDiscCenterXY - nearestPoint ).GetNormalized();
	Vec3 pushVectorNormalizied3D = Vec3( pushVectorNormalizied.x, pushVectorNormalizied.y, 0.f );

	float overlapDistance = discRadius - GetDistance2D( mobileDiscCenterXY, nearestPoint );

	Vec3 pushVector = pushVectorNormalizied3D * overlapDistance;

	mobileDiscCenter += pushVector;

	return true;
}

// Transformations
//-----------------------------------------------------------------------------------------------
void TransformPosition2D(Vec2& posToTransform, float uniformScale, float rotationDegrees, Vec2 const& translation)
{
	// Scale
	posToTransform.x *= uniformScale;
	posToTransform.y *= uniformScale;

	// Rotate
	posToTransform.RotateDegrees(rotationDegrees);

	// Translate
	posToTransform.x += translation.x;
	posToTransform.y += translation.y;
}

//-----------------------------------------------------------------------------------------------
void TransformPosition2D( Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation )
{
	posToTransform = ( posToTransform.x * iBasis ) + ( posToTransform.y * jBasis ) + translation;
}

//-----------------------------------------------------------------------------------------------
void TransformPositionXY3D(Vec3& posToTransform, float xyScale, float zRotationDegrees, Vec2 xyTranslation)
{
	// Scale
	posToTransform.x *= xyScale;
	posToTransform.y *= xyScale;

	// Rotate
	posToTransform.RotateZDegrees(zRotationDegrees);

	// Translate
	posToTransform.x += xyTranslation.x;
	posToTransform.y += xyTranslation.y;
}

//-----------------------------------------------------------------------------------------------
void TransformPositionXY3D( Vec3& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation )
{
	Vec3 iBasis3D = Vec3( iBasis.x, iBasis.y, 0.f );
	Vec3 jBasis3D = Vec3( jBasis.x, jBasis.y, 0.f );
	Vec3 translation3D = Vec3( translation.x, translation.y, posToTransform.z );

	posToTransform = ( posToTransform.x * iBasis3D ) + ( posToTransform.y * jBasis3D ) + translation3D;
}

//-----------------------------------------------------------------------------------------------
void TransformPosition3D( Vec3& posToTransform, float uniformScale, float zRotationDegrees, Vec3 const& translation )
{
	// Scale
	posToTransform.x *= uniformScale;
	posToTransform.y *= uniformScale;
	posToTransform.z *= uniformScale;

	// Rotate
	posToTransform.RotateZDegrees( zRotationDegrees );

	// Translate
	posToTransform.x += translation.x;
	posToTransform.y += translation.y;
	posToTransform.z += translation.z;
}

//-----------------------------------------------------------------------------------------------
void TransformVertexArrayXY3D( int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY )
{
	Vec2 iBasis = Vec2( CosDegrees( rotationDegreesAboutZ ) * scaleXY, SinDegrees( rotationDegreesAboutZ ) * scaleXY );
	Vec2 jBasis = iBasis.GetRotatedBy90Degrees();
	
	for( int vertIndex = 0; vertIndex < numVerts; vertIndex++ )
	{
		Vec3& pos = verts[vertIndex].m_position;
		TransformPositionXY3D(pos, iBasis, jBasis, translationXY);
	}
}

// Dot and Cross Product
//-----------------------------------------------------------------------------------------------
float DotProduct2D( Vec2 const& a, Vec2 const& b )
{
	return ( a.x * b.x ) + ( a.y * b.y );
}

//-----------------------------------------------------------------------------------------------
float DotProduct3D( Vec3 const& a, Vec3 const& b )
{
	return ( a.x * b.x ) + ( a.y * b.y ) + ( a.z * b.z );
}

//-----------------------------------------------------------------------------------------------
float DotProduct4D( Vec4 const& a, Vec4 const& b )
{
	return ( a.x * b.x ) + ( a.y * b.y ) + ( a.z * b.z ) + ( a.w * b.w );
}

//-----------------------------------------------------------------------------------------------
float DotProductQuat( Quaternion const& a, Quaternion const& b )
{
	return ( a.x * b.x ) + ( a.y * b.y ) + ( a.z * b.z ) + ( a.w * b.w );
}

//-----------------------------------------------------------------------------------------------
float CrossProduct2D( Vec2 const& a, Vec2 const& b )
{
	return ( a.x * b.y ) - ( a.y * b.x );
}

//-----------------------------------------------------------------------------------------------
Vec3 CrossProduct3D( Vec3 const& a, Vec3 const& b )
{
	float newX = ( a.y * b.z ) - ( a.z * b.y );
	float newY = ( a.z * b.x ) - ( a.x * b.z );
	float newZ = ( a.x * b.y ) - ( a.y * b.x );

	return Vec3( newX, newY, newZ );
}

// Clamp and Lerp
//-----------------------------------------------------------------------------------------------
float Interpolate( float start, float end, float fractionTowardsEnd )
{
	return start + fractionTowardsEnd * ( end - start );
}

//-----------------------------------------------------------------------------------------------
Vec2 Interpolate( Vec2 startPoint, Vec2 endPoint, float fractionTowardsEnd )
{
	return startPoint + fractionTowardsEnd * ( endPoint - startPoint );
}

//-----------------------------------------------------------------------------------------------
Vec3 Interpolate( Vec3 startPoint, Vec3 endPoint, float fractionTowardsEnd )
{
	return startPoint + fractionTowardsEnd * ( endPoint - startPoint );
}

//-----------------------------------------------------------------------------------------------
float GetFractionWithinRange( float value, float rangeStart, float rangeEnd )
{
	if( rangeStart == rangeEnd )
	{
		return 0.5f;
	}

	float denominator = 1 / ( rangeEnd - rangeStart );
	return ( value - rangeStart ) * denominator;
}

//-----------------------------------------------------------------------------------------------
float RangeMap( float inValue, float inStart, float inEnd, float outStart, float outEnd )
{
	float valueFromZeroToOne = GetFractionWithinRange( inValue, inStart, inEnd );
	float outValue = Interpolate( outStart, outEnd, valueFromZeroToOne );

	return outValue;
}

//-----------------------------------------------------------------------------------------------
float RangeMap( int inValue, int inStart, int inEnd, float outStart, float outEnd )
{
	float valueFromZeroToOne = GetFractionWithinRange( static_cast<float>( inValue ), static_cast<float>( inStart ), static_cast<float>( inEnd ) );
	float outValue = Interpolate( outStart, outEnd, valueFromZeroToOne );

	return outValue;
}

//-----------------------------------------------------------------------------------------------
float RangeMapClamped( float inValue, float inStart, float inEnd, float outStart, float outEnd )
{
	float valueFromZeroToOne = GetFractionWithinRange( inValue, inStart, inEnd );
	float clampedValue = GetClampedZeroToOne( valueFromZeroToOne );
	float outValue = Interpolate( outStart, outEnd, clampedValue );

	return outValue;
}

//-----------------------------------------------------------------------------------------------
float RangeMapClamped( int inValue, int inStart, int inEnd, float outStart, float outEnd )
{
	float valueFromZeroToOne = GetFractionWithinRange( static_cast<float>( inValue ), static_cast<float>( inStart ), static_cast<float>( inEnd ) );
	float clampedValue = GetClampedZeroToOne( valueFromZeroToOne );
	float outValue = Interpolate( outStart, outEnd, clampedValue );

	return outValue;
}

//-----------------------------------------------------------------------------------------------
float GetClamped( float value, float minValue, float maxValue )
{
	if( value < minValue )
	{
		return minValue;
	}
	else if( value > maxValue )
	{
		return maxValue;
	}
	else
	{
		return value;
	}
}

//-----------------------------------------------------------------------------------------------
int GetClamped( int value, int minValue, int maxValue )
{
	if( value < minValue )
	{
		return minValue;
	}
	else if( value > maxValue )
	{
		return maxValue;
	}
	else
	{
		return value;
	}
}

//-----------------------------------------------------------------------------------------------
float GetClampedZeroToOne( float value )
{
	if( value < 0 )
	{
		return 0.f;
	}
	else if( value > 1 )
	{
		return 1.f;
	}
	else
	{
		return value;
	}
}

//-----------------------------------------------------------------------------------------------
float GetClampedMax( float value, float maxValue )
{
	if( value > maxValue )
	{
		return maxValue;
	}

	return value;
}

//-----------------------------------------------------------------------------------------------
float GetClampedMin( float value, float minValue )
{
	if( value < minValue )
	{
		return minValue;
	}

	return value;
}

//-----------------------------------------------------------------------------------------------
int RoundDownToInt( float value )
{
	return static_cast<int>( floor( value ) );
}

//-----------------------------------------------------------------------------------------------
int RoundTowardsZero( float value )
{
	return static_cast<int>( value );
}

// Bezier Functions
//-----------------------------------------------------------------------------------------------
float ComputeCubicBezier1D( float A, float B, float C, float D, float t )
{
	float oneMinusT = 1 - t;
	float partA = A * ( oneMinusT * oneMinusT * oneMinusT );
	float partB = 3 * B * t * ( oneMinusT * oneMinusT );
	float partC = 3 * C * ( t * t ) * oneMinusT;
	float partD = D * ( t * t * t );

	return partA + partB + partC + partD;
}

//-----------------------------------------------------------------------------------------------
float ComputeQuinticBezier1D( float A, float B, float C, float D, float E, float F, float t )
{
	float oneMinusT = 1 - t;
	float partA = A * ( oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT );
	float partB = 5 * B * t * ( oneMinusT * oneMinusT * oneMinusT * oneMinusT );
	float partC = 10 * C * ( t * t ) * ( oneMinusT * oneMinusT * oneMinusT );
	float partD = 10 * D * ( t * t * t ) * ( oneMinusT * oneMinusT );
	float partE = 5 * E * ( t * t * t * t ) * oneMinusT;
	float partF = F * ( t * t * t * t * t );

	return partA + partB + partC + partD + partE + partF;
}

// Easing Functions
//-----------------------------------------------------------------------------------------------
float SmoothStart2( float t )
{
	return t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart3( float t )
{
	return t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart4( float t )
{
	return t * t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart5( float t )
{
	return t * t * t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart6( float t )
{
	return t * t * t * t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStop2( float t )
{
	float oneMinusT = 1 - t;
	return 1 - oneMinusT * oneMinusT;
}

//-----------------------------------------------------------------------------------------------
float SmoothStop3( float t )
{
	float oneMinusT = 1 - t;
	return 1 - oneMinusT * oneMinusT * oneMinusT;
}

//-----------------------------------------------------------------------------------------------
float SmoothStop4( float t )
{
	float oneMinusT = 1 - t;
	return 1 - oneMinusT * oneMinusT * oneMinusT * oneMinusT;
}

//-----------------------------------------------------------------------------------------------
float SmoothStop5( float t )
{
	float oneMinusT = 1 - t;
	return 1 - oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT;
}

//-----------------------------------------------------------------------------------------------
float SmoothStop6( float t )
{
	float oneMinusT = 1 - t;
	return 1 - oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT;
}

//-----------------------------------------------------------------------------------------------
float SmoothStep3( float t )
{
	float partC = 3 * ( t * t ) * ( 1 - t );
	float partD = t * t * t;
	return partC + partD;
}

//-----------------------------------------------------------------------------------------------
float SmoothStep5( float t )
{
	float oneMinusT = 1 - t;
	float partD = 10 * ( t * t * t ) * ( oneMinusT * oneMinusT );
	float partE = 5 * ( t * t * t * t ) * oneMinusT;
	float partF = t * t * t * t * t;
	return partD + partE + partF;
}

//-----------------------------------------------------------------------------------------------
float Hesitate3( float t )
{
	float oneMinusT = 1 - t;
	float partB = 3 * t * ( oneMinusT * oneMinusT );
	float partD = t * t * t;
	return partB + partD;
}

//-----------------------------------------------------------------------------------------------
float Hesitate5( float t )
{
	float oneMinusT = 1 - t;
	float partB = 5 * t * ( oneMinusT * oneMinusT * oneMinusT * oneMinusT );
	float partD = 10 * ( t * t * t ) * ( oneMinusT * oneMinusT );
	float partF = t * t * t * t * t;
	return partB + partD + partF;
}

// Inverse Kinematics
//-----------------------------------------------------------------------------------------------
void SolveTwoBoneIK( Vec3 const& target, Vec3 const& rootPosition, Quaternion& rootRotation, Vec3& midPosition, Quaternion& midRotation, Vec3& endPosition, Quaternion& endRotation )
{
	Vec3 in_midPosition = midPosition;
	Vec3 in_endPosition = endPosition;

	float boneRMLength = ( midPosition - rootPosition ).GetLength(); // "Upper" Bone
	float boneMELength = ( endPosition - midPosition ).GetLength(); // "Lower" Bone
	float maxArmLength = boneRMLength + boneMELength; // clamp max length
	float minArmLength = fabsf( boneRMLength - boneMELength );

	Vec3 rootToEnd = ( endPosition - rootPosition ).GetNormalized();
	Vec3 projectedAxis = ( midPosition - rootPosition ) - GetProjectedVector3D( midPosition - rootPosition, rootToEnd );
	projectedAxis.Normalize();

	Vec3 targetOffset = target - rootPosition;
	float toTargetDist = targetOffset.GetLength();
	Vec3 toTarget;

	// Adjust target if it is too far or too close
	if( toTargetDist > 0.000001f )
	{
		toTarget = targetOffset / toTargetDist;
	}
	else
	{
		toTarget = rootToEnd;
	}
	toTargetDist = GetClamped( toTargetDist, minArmLength, maxArmLength );
	targetOffset = toTarget * toTargetDist;

	// Check for perpendicular axis to bend around. If the axis is parallel, bend around a different axis
	Vec3 bendNormal = CrossProduct3D( midPosition - rootPosition, endPosition - rootPosition );
	if( bendNormal.GetLengthSquared() > 0.000001f )
	{
		bendNormal.Normalize();
	}
	else
	{
		Vec3 fallbackAxis = Vec3( 0.f, 0.f, 1.f );
		if( fabsf( DotProduct3D( fallbackAxis, rootToEnd ) ) > 0.999f )
		{
			fallbackAxis = Vec3( 0.f, 1.f, 0.f );
		}

		bendNormal = CrossProduct3D( rootToEnd, fallbackAxis ).GetNormalized();
	}

	Vec3 axisOfRotation = CrossProduct3D( bendNormal, toTarget );
	if( axisOfRotation.GetLengthSquared() > 0.000001f )
	{
		axisOfRotation.Normalize();
	}
	else
	{
		axisOfRotation = CrossProduct3D( bendNormal, rootToEnd ).GetNormalized();
	}

	// Law of Cosines
	float numerator = ( ( toTargetDist * toTargetDist ) + ( boneRMLength * boneRMLength ) - ( boneMELength * boneMELength ) );
	float denominator = 2.f * boneRMLength * toTargetDist;
	float cosAngle = 0.f;
	if( denominator > 0.000001f )
	{
		cosAngle = GetClamped( numerator / denominator, -1.f, 1.f );
	}
	float angle = acosf( cosAngle );
	float axisDist = boneRMLength * sinf( angle );
	float effectorDist = boneRMLength * cosAngle;

	Vec3 out_endPos = rootPosition + targetOffset;
	Vec3 out_midPos = rootPosition + ( effectorDist * toTarget ) + ( axisDist * axisOfRotation );

	Vec3 in_toMid = ( in_midPosition - rootPosition ).GetNormalized();
	Vec3 out_toMid = ( out_midPos - rootPosition ).GetNormalized();
	Quaternion rootSwing = GetRotationFromTo( in_toMid, out_toMid );

	Vec3 in_endPosAfterSwing = rootPosition + GetVecRotatedByQuat( rootSwing, in_endPosition - rootPosition );
	Vec3 in_toEnd = ( in_endPosAfterSwing - out_midPos ).GetNormalized();
	Vec3 out_toEnd = ( out_endPos - out_midPos ).GetNormalized();
	Quaternion midSwing = GetRotationFromTo( in_toEnd, out_toEnd ) /* rootSwing*/;

	rootRotation = rootSwing * rootRotation;
	midPosition = out_midPos;
	midRotation = midSwing * midRotation;
	endPosition = out_endPos;
	endRotation = midSwing * endRotation;
}

//-----------------------------------------------------------------------------------------------
// Positions are assumed to be in the correct hierarchy
void SolveFABRIK( std::vector<Vec3*>& jointPositions, Vec3 const& targetPos )
{
	if( jointPositions.size() < 2 )
	{
		return;
	}

	int numPositions = static_cast<int>( jointPositions.size() );
	Vec3 rootPos = *jointPositions[ 0 ];

	// Store bone lengths
	std::vector<float> boneLengths;
	for( int boneIndex = 0; boneIndex < numPositions - 1; boneIndex++ )
	{
		Vec3 currPos = *jointPositions[ boneIndex ];
		Vec3 nextPos = *jointPositions[ boneIndex + 1 ];

		float length = ( nextPos - currPos ).GetLength();
		boneLengths.push_back( length );
	}

	// Backwards Solve
	*jointPositions[ numPositions - 1 ] = targetPos; // Set the end to the target
	for( int jointIndex = numPositions - 1; jointIndex > 0; jointIndex-- )
	{
		Vec3 currPos = *jointPositions[ jointIndex ]; // Current Position, Already moved
		Vec3* prevPos = jointPositions[ jointIndex - 1 ]; // Previous Position, Needs to be moved

		float boneLength = boneLengths[ jointIndex - 1 ];
		Vec3 currToPrev = *prevPos - currPos;

		Vec3 newPos = currPos + ( currToPrev.GetNormalized() * boneLength );
		*prevPos = newPos;
	}

	// Forwards Solve
	*jointPositions[ 0 ] = rootPos; // Set the beginning back to the root
	for( int jointIndex = 0; jointIndex < numPositions - 1; jointIndex++ )
	{
		Vec3 currPos = *jointPositions[ jointIndex ]; // Current Position, Already moved
		Vec3* nextPos = jointPositions[ jointIndex + 1 ]; // Next Position, Needs to be moved

		float boneLength = boneLengths[ jointIndex ];
		Vec3 currToNext = *nextPos - currPos;

		Vec3 newPos = currPos + ( currToNext.GetNormalized() * boneLength );
		*nextPos = newPos;
	}
}

//-----------------------------------------------------------------------------------------------
// Positions are assumed to be in the correct hierarchy
void SolveFABRIK( std::vector<Mat44>& jointMatrices, Vec3 const& targetPos )
{
	if( jointMatrices.empty() )
	{
		return;
	}

	int numPositions = static_cast<int>( jointMatrices.size() );
	Vec3 rootPos = jointMatrices[ 0 ].GetTranslation3D();

	// Store bone lengths
	std::vector<float> boneLengths;
	for( int boneIndex = 0; boneIndex < numPositions - 1; boneIndex++ )
	{
		Vec3 currPos = jointMatrices[ boneIndex ].GetTranslation3D();
		Vec3 nextPos = jointMatrices[ boneIndex + 1 ].GetTranslation3D();

		float length = ( nextPos - currPos ).GetLength();
		boneLengths.push_back( length );
	}

	// Backwards Solve
	jointMatrices[ numPositions - 1 ].SetTranslation3D( targetPos ); // Set the end to the target
	for( int jointIndex = numPositions - 1; jointIndex > 0; jointIndex-- )
	{
		Vec3 currPos = jointMatrices[ jointIndex ].GetTranslation3D(); // Current Position, Already moved
		Vec3 prevPos = jointMatrices[ jointIndex - 1 ].GetTranslation3D(); // Previous Position, Needs to be moved

		float boneLength = boneLengths[ jointIndex - 1 ];
		Vec3 currToPrev = prevPos - currPos;

		Vec3 newPos = currPos + ( currToPrev.GetNormalized() * boneLength );
		jointMatrices[ jointIndex - 1 ].SetTranslation3D( newPos );
	}

	// Forwards Solve
	jointMatrices[ 0 ].SetTranslation3D( rootPos ); // Set the beginning back to the root
	for( int jointIndex = 0; jointIndex < numPositions - 1; jointIndex++ )
	{
		Vec3 currPos = jointMatrices[ jointIndex ].GetTranslation3D(); // Current Position, Already moved
		Vec3 nextPos = jointMatrices[ jointIndex + 1 ].GetTranslation3D(); // Next Position, Needs to be moved

		float boneLength = boneLengths[ jointIndex ];
		Vec3 currToNext = nextPos - currPos;

		Vec3 newPos = currPos + ( currToNext.GetNormalized() * boneLength );
		jointMatrices[ jointIndex + 1 ].SetTranslation3D( newPos );
	}
}

//-----------------------------------------------------------------------------------------------
// Positions are assumed to be in the correct hierarchy
void SolveFABRIKWithConstraints( std::vector<Vec3*>& jointPositions, Vec3 const& targetPos, std::vector<EulerAngles> const& constraints, std::vector<EulerAngles> const& jointFwds )
{
	if( jointPositions.size() < 2 )
	{
		return;
	}

	int numPositions = static_cast<int>( jointPositions.size() );
	Vec3 rootPos = *jointPositions[ 0 ];

	// Store bone lengths
	std::vector<float> boneLengths;
	for( int boneIndex = 0; boneIndex < numPositions - 1; boneIndex++ )
	{
		Vec3 currPos = *jointPositions[ boneIndex ];
		Vec3 nextPos = *jointPositions[ boneIndex + 1 ];

		float length = ( nextPos - currPos ).GetLength();
		boneLengths.push_back( length );
	}

	// Backwards Solve
	*jointPositions[ numPositions - 1 ] = targetPos; // Set the end to the target
	for( int jointIndex = numPositions - 1; jointIndex > 0; jointIndex-- )
	{
		Vec3 currPos = *jointPositions[ jointIndex ]; // Current Position, Already moved
		Vec3* prevPos = jointPositions[ jointIndex - 1 ]; // Previous Position, Needs to be moved

		float boneLength = boneLengths[ jointIndex - 1 ];
		EulerAngles jointFwd = jointFwds[ jointIndex - 1 ];
		EulerAngles constraint = constraints[ jointIndex - 1 ];

		Vec3 currToPrev = *prevPos - currPos;
		Vec3 newPos = currPos + ( currToPrev.GetNormalized() * boneLength );

		//bool constrainRoll = !IsPointInsideYZPlaneSector( currPos, newPos, jointFwd, constraint.m_rollDegrees );
		bool constrainPitch = !IsPointInsideXZPlaneSector( currPos, newPos, jointFwd, constraint.m_pitchDegrees );
		bool constrainYaw =	!IsPointInsideXYPlaneSector( currPos, newPos, jointFwd, constraint.m_yawDegrees );

		if( constrainYaw )
		{
			Vec3 parentToChild = currPos - newPos;
			Vec3 newFwd = ClampYaw( parentToChild, jointFwd, constraint.m_yawDegrees );
			newPos = currPos - ( newFwd * boneLength );
		}
		if( constrainPitch )
		{
			Vec3 parentToChild = currPos - newPos;
			Vec3 newFwd = ClampPitch( parentToChild, jointFwd, constraint.m_pitchDegrees );
			newPos = currPos - ( newFwd * boneLength );
		}
		/*if( constrainRoll )
		{
			Vec3 parentToChild = currPos - newPos;
			Vec3 newFwd = ClampRoll( parentToChild, jointFwd, constraint.m_rollDegrees );
			newPos = currPos - ( newFwd * boneLength );
		}*/

		*prevPos = newPos;
	}

	// Forwards Solve
	*jointPositions[ 0 ] = rootPos; // Set the beginning back to the root
	for( int jointIndex = 0; jointIndex < numPositions - 1; jointIndex++ )
	{
		Vec3 currPos = *jointPositions[ jointIndex ]; // Current Position, Already moved
		Vec3* nextPos = jointPositions[ jointIndex + 1 ]; // Next Position, Needs to be moved

		float boneLength = boneLengths[ jointIndex ];
		EulerAngles jointFwd = jointFwds[ jointIndex ];
		EulerAngles constraint = constraints[ jointIndex ];

		Vec3 currToNext = *nextPos - currPos;
		Vec3 newPos = currPos + ( currToNext.GetNormalized() * boneLength );

		//bool constrainRoll = !IsPointInsideYZPlaneSector( newPos, currPos, jointFwd, constraint.m_rollDegrees );
		bool constrainPitch = !IsPointInsideXZPlaneSector( newPos, currPos, jointFwd, constraint.m_pitchDegrees );
		bool constrainYaw = !IsPointInsideXYPlaneSector( newPos, currPos, jointFwd, constraint.m_yawDegrees );

		if( constrainYaw )
		{
			Vec3 parentToChild = newPos - currPos;
			Vec3 newFwd = ClampYaw( parentToChild, jointFwd, constraint.m_yawDegrees );
			newPos = currPos + ( newFwd * boneLength );
		}
		if( constrainPitch )
		{
			Vec3 parentToChild = newPos - currPos;
			Vec3 newFwd = ClampPitch( parentToChild, jointFwd, constraint.m_pitchDegrees );
			newPos = currPos + ( newFwd * boneLength );
		}
		/*if( constrainRoll )
		{
			Vec3 parentToChild = newPos - currPos;
			Vec3 newFwd = ClampRoll( parentToChild, jointFwd, constraint.m_rollDegrees );
			newPos = currPos + ( newFwd * boneLength );
		}*/

		*nextPos = newPos;
	}
}

//-----------------------------------------------------------------------------------------------
// Positions are assumed to be in the correct hierarchy
void SolveFABRIKWithConstraints( std::vector<Mat44>& jointMatrices, Vec3 const& targetPos, std::vector<EulerAngles> const& constraints, std::vector<EulerAngles> const& jointFwds )
{
	if( jointMatrices.empty() )
	{
		return;
	}

	int numPositions = static_cast<int>( jointMatrices.size() );
	Vec3 rootPos = jointMatrices[ 0 ].GetTranslation3D();

	// Store bone lengths
	std::vector<float> boneLengths;
	for( int boneIndex = 0; boneIndex < numPositions - 1; boneIndex++ )
	{
		Vec3 currPos = jointMatrices[ boneIndex ].GetTranslation3D();
		Vec3 nextPos = jointMatrices[ boneIndex + 1 ].GetTranslation3D();

		float length = ( nextPos - currPos ).GetLength();
		boneLengths.push_back( length );
	}

	// Backwards Solve
	jointMatrices[ numPositions - 1 ].SetTranslation3D( targetPos ); // Set the end to the target
	for( int jointIndex = numPositions - 1; jointIndex > 0; jointIndex-- )
	{
		Vec3 currPos = jointMatrices[ jointIndex ].GetTranslation3D(); // Current Position, Already moved
		Vec3 prevPos = jointMatrices[ jointIndex - 1 ].GetTranslation3D(); // Previous Position, Needs to be moved

		float boneLength = boneLengths[ jointIndex - 1 ];
		EulerAngles jointFwd = jointFwds[ jointIndex - 1 ];
		EulerAngles constraint = constraints[ jointIndex - 1 ];

		Vec3 currToPrev = prevPos - currPos;
		Vec3 newPos = currPos + ( currToPrev.GetNormalized() * boneLength );

		//bool constrainRoll = !IsPointInsideYZPlaneSector( currPos, newPos, jointFwd, constraint.m_rollDegrees );
		bool constrainPitch = !IsPointInsideXZPlaneSector( currPos, newPos, jointFwd, constraint.m_pitchDegrees );
		bool constrainYaw =	!IsPointInsideXYPlaneSector( currPos, newPos, jointFwd, constraint.m_yawDegrees );

		if( constrainYaw )
		{
			Vec3 parentToChild = currPos - newPos;
			Vec3 newFwd = ClampYaw( parentToChild, jointFwd, constraint.m_yawDegrees );
			newPos = currPos - ( newFwd * boneLength );
		}
		if( constrainPitch )
		{
			Vec3 parentToChild = currPos - newPos;
			Vec3 newFwd = ClampPitch( parentToChild, jointFwd, constraint.m_pitchDegrees );
			newPos = currPos - ( newFwd * boneLength );
		}
		/*if( constrainRoll )
		{
			Vec3 parentToChild = currPos - newPos;
			Vec3 newFwd = ClampRoll( parentToChild, jointFwd, constraint.m_rollDegrees );
			newPos = currPos - ( newFwd * boneLength );
		}*/
		
		jointMatrices[ jointIndex - 1 ].SetTranslation3D( newPos );
	}

	// Forwards Solve
	jointMatrices[ 0 ].SetTranslation3D( rootPos ); // Set the beginning back to the root
	for( int jointIndex = 0; jointIndex < numPositions - 1; jointIndex++ )
	{
		Vec3 currPos = jointMatrices[ jointIndex ].GetTranslation3D(); // Current Position, Already moved
		Vec3 nextPos = jointMatrices[ jointIndex + 1 ].GetTranslation3D(); // Next Position, Needs to be moved

		float boneLength = boneLengths[ jointIndex ];
		EulerAngles jointFwd = jointFwds[ jointIndex ];
		EulerAngles constraint = constraints[ jointIndex ];

		Vec3 currToNext = nextPos - currPos;
		Vec3 newPos = currPos + ( currToNext.GetNormalized() * boneLength );

		//bool constrainRoll = !IsPointInsideYZPlaneSector( newPos, currPos, jointFwd, constraint.m_rollDegrees );
		bool constrainPitch = !IsPointInsideXZPlaneSector( newPos, currPos, jointFwd, constraint.m_pitchDegrees );
		bool constrainYaw = !IsPointInsideXYPlaneSector( newPos, currPos, jointFwd, constraint.m_yawDegrees );

		if( constrainYaw )
		{
			Vec3 parentToChild = newPos - currPos;
			Vec3 newFwd = ClampYaw( parentToChild, jointFwd, constraint.m_yawDegrees );
			newPos = currPos + ( newFwd * boneLength );
		}
		if( constrainPitch )
		{
			Vec3 parentToChild = newPos - currPos;
			Vec3 newFwd = ClampPitch( parentToChild, jointFwd, constraint.m_pitchDegrees );
			newPos = currPos + ( newFwd * boneLength );
		}
		/*if( constrainRoll )
		{
			Vec3 parentToChild = newPos - currPos;
			Vec3 newFwd = ClampRoll( parentToChild, jointFwd, constraint.m_rollDegrees );
			newPos = currPos + ( newFwd * boneLength );
		}*/

		jointMatrices[ jointIndex + 1 ].SetTranslation3D( newPos );
	}
}

//-----------------------------------------------------------------------------------------------
Vec3 ClampYaw( Vec3 const& worldVector, EulerAngles const& jointFwd, float yawApertureDegrees )
{
	Mat44 worldMatrix = jointFwd.GetAsMatrix_IFwd_JLeft_KUp();
	Mat44 localMatrix = worldMatrix.GetInverse();

	Vec3 localVector = localMatrix.TransformVectorQuantity3D( worldVector ).GetNormalized();

	float yawDegrees = Atan2Degrees( localVector.y, localVector.x );
	float halfMaxYaw = yawApertureDegrees * 0.5f;

	yawDegrees = GetClamped( yawDegrees, -halfMaxYaw, halfMaxYaw );
	float xyLength = sqrtf( ( localVector.x * localVector.x ) + ( localVector.y * localVector.y ) );
	
	localVector.x = xyLength * CosDegrees( yawDegrees );
	localVector.y = xyLength * SinDegrees( yawDegrees );

	Vec3 yawVector = worldMatrix.TransformVectorQuantity3D( localVector ).GetNormalized();
	return yawVector;
}

//-----------------------------------------------------------------------------------------------
Vec3 ClampPitch( Vec3 const& worldVector, EulerAngles const& jointFwd, float pitchApertureDegrees )
{
	Mat44 worldMatrix = jointFwd.GetAsMatrix_IFwd_JLeft_KUp();
	Mat44 localMatrix = worldMatrix.GetInverse();

	Vec3 localVector = localMatrix.TransformVectorQuantity3D( worldVector ).GetNormalized();

	float pitchDegrees = Atan2Degrees( localVector.z, localVector.x );
	float halfMaxPitch = pitchApertureDegrees * 0.5f;

	pitchDegrees = GetClamped( pitchDegrees, -halfMaxPitch, halfMaxPitch );
	float xzLength = sqrtf( ( localVector.x * localVector.x ) + ( localVector.z * localVector.z ) );

	localVector.x = xzLength * CosDegrees( pitchDegrees );
	localVector.z = xzLength * SinDegrees( pitchDegrees );

	Vec3 pitchVector = worldMatrix.TransformVectorQuantity3D( localVector ).GetNormalized();
	return pitchVector;
}

//-----------------------------------------------------------------------------------------------
Vec3 ClampRoll( Vec3 const& worldVector, EulerAngles const& jointFwd, float rollApertureDegrees )
{
	Mat44 worldMatrix = jointFwd.GetAsMatrix_IFwd_JLeft_KUp();
	Mat44 localMatrix = worldMatrix.GetInverse();

	Vec3 localVector = localMatrix.TransformVectorQuantity3D( worldVector ).GetNormalized();

	float rollDegrees = Atan2Degrees( localVector.z, localVector.y );
	float halfMaxRoll = rollApertureDegrees * 0.5f;

	rollDegrees = GetClamped( rollDegrees, -halfMaxRoll, halfMaxRoll );
	float yzLength = sqrtf( ( localVector.y * localVector.y ) + ( localVector.z * localVector.z ) );

	localVector.y = yzLength * CosDegrees( rollDegrees );
	localVector.z = yzLength * SinDegrees( rollDegrees );

	Vec3 rollVector = worldMatrix.TransformVectorQuantity3D( localVector ).GetNormalized();
	return rollVector;
}

// Normalize Bytes
//-----------------------------------------------------------------------------------------------
float NormalizeByte( unsigned char byteValue )
{
	return RangeMapClamped( static_cast<float>( byteValue ), 0.f, 255.f, 0.f, 1.f );
}

//-----------------------------------------------------------------------------------------------
unsigned char DenormalizeByte( float zeroToOne )
{
	float step = 1.f / 256.f;
	float stepCount = zeroToOne / step;

	return static_cast<unsigned char>( GetClamped( stepCount, 0.f, 255.f ) );
}

// Billboarding
//-----------------------------------------------------------------------------------------------
Mat44 GetBillboardTransform( BillboardType billboardType, Mat44 const& targetTransform, Vec3 const& billboardPosition, Vec2 const& billboardScale /*= Vec2( 1.f, 1.f ) */ )
{
	Mat44 transform;
	Vec3 iBasis, jBasis, kBasis;

	switch( billboardType )
	{
		case BillboardType::WORLD_UP_FACING:
			iBasis = ( targetTransform.GetTranslation3D() - billboardPosition );
			iBasis.z = 0.f;
			iBasis.Normalize();
			kBasis = Vec3( 0.f, 0.f, 1.f );
			jBasis = CrossProduct3D( kBasis, iBasis );
			transform = Mat44( iBasis, jBasis, kBasis, billboardPosition );
			break;

		case BillboardType::WORLD_UP_OPPOSING:
			iBasis = -targetTransform.GetIBasis3D();
			iBasis.z = 0.f;
			iBasis.Normalize();
			kBasis = Vec3( 0.f, 0.f, 1.f );
			jBasis = CrossProduct3D( kBasis, iBasis );
			transform = Mat44( iBasis, jBasis, kBasis, billboardPosition );
			break;

		case BillboardType::FULL_FACING:
			transform = Mat44::MakeLookAtTransform( billboardPosition, targetTransform.GetTranslation3D() );
			break;

		case BillboardType::FULL_OPPOSING:
			iBasis = -targetTransform.GetIBasis3D();
			jBasis = -targetTransform.GetJBasis3D();
			kBasis = targetTransform.GetKBasis3D();
			transform = Mat44( iBasis, jBasis, kBasis, billboardPosition );
	}

	transform.AppendScaleNonUniform2D( billboardScale );

	return transform;
}

//-----------------------------------------------------------------------------------------------
BillboardType GetBillboardTypeFromString( std::string billboardType )
{
	if( billboardType == "WORLD_UP_FACING" || billboardType == "World_Up_Facing" || billboardType == "world_up_facing" || billboardType == "WorldUpFacing" )
	{
		return BillboardType::WORLD_UP_FACING;
	}
	if( billboardType == "WORLD_UP_OPPOSING" || billboardType == "World_Up_Opposing" || billboardType == "world_up_opposing" || billboardType == "WorldUpOpposing" )
	{
		return BillboardType::WORLD_UP_OPPOSING;
	}
	if( billboardType == "FULL_FACING" || billboardType == "Full_Facing" || billboardType == "full_facing" || billboardType == "FullFacing" )
	{
		return BillboardType::FULL_FACING;
	}
	if( billboardType == "FULL_OPPOSING" || billboardType == "Full_Opposing" || billboardType == "full_opposing" || billboardType == "FullOpposing" )
	{
		return BillboardType::FULL_OPPOSING;
	}
	else
	{
		return BillboardType::NONE;
	}
}
