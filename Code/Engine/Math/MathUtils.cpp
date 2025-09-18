#define _USE_MATH_DEFINES
#include <math.h>
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/Vertex.hpp"


float ConvertDegreesToRadians(float degrees)
{
	return (degrees * ( static_cast<float>(M_PI) / 180.f));
}

float ConvertRadiansToDegrees(float radians)
{
	return (radians * (180.f / static_cast<float>(M_PI) ));
}

float CosDegrees(float degrees)
{
	float angleInRadians = ConvertDegreesToRadians(degrees);
	return cosf(angleInRadians);
}

float SinDegrees(float degrees)
{
	float angleInRadians = ConvertDegreesToRadians(degrees);
	return sinf(angleInRadians);
}

float Atan2Degrees(float y, float x)
{
	float radians = atan2f(y,x);
	return ConvertRadiansToDegrees(radians);
}



float GetShortestAngularDispDegrees( float startDegrees, float endDegrees )
{

}

float GetTurnedTowardDegrees( float currentDegrees, float goalDegrees, float maxDeltaDegrees )
{

}

float DotProduct2D( Vec2 const& a, Vec2 const& b )
{

}

float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB)
{
	float distance = sqrtf(((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y)));
	return distance;
}

float GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB)
{
	float distanceSquared = ((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y));
	return distanceSquared;
}

float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float distance = sqrtf(((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y)) + ((positionB.z - positionA.z) * (positionB.z - positionA.z)));
	return distance;
}

float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float distance = sqrtf(((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y)));
	return distance;
}

float GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float distanceSquared = ((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y)) + ((positionB.z - positionA.z) * (positionB.z - positionA.z));
	return distanceSquared;
}

float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float distanceSquared = ((positionB.x - positionA.x) * (positionB.x - positionA.x)) + ((positionB.y - positionA.y) * (positionB.y - positionA.y));
	return distanceSquared;
}



bool DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB)
{
	float distanceBetweenCenters = GetDistance2D(centerA, centerB);
	
	if (distanceBetweenCenters <= radiusA - radiusB ||
		distanceBetweenCenters <= radiusB - radiusA ||
		distanceBetweenCenters < radiusA + radiusB)
	{
		return true;
	}
	else
	{
		return false;
	}	
}

bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB)
{
	float distanceBetweenCenters = GetDistance3D(centerA, centerB);

	if (distanceBetweenCenters <= radiusA - radiusB ||
		distanceBetweenCenters <= radiusB - radiusA ||
		distanceBetweenCenters < radiusA + radiusB)
	{
		return true;
	}
	else
	{
		return false;
	}
}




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

void TransformVertexArrayXY3D( int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY )
{
	for( int vertIndex = 0; vertIndex < numVerts; vertIndex++ )
	{
		Vec3& pos = verts[vertIndex].m_pos;
		TransformPositionXY3D(pos, scaleXY, rotationDegreesAboutZ, translationXY);
	}
}

float Interpolate( float start, float end, float fractionTowardsEnd )
{

}

float GetFractionWithinRange( float value, float rangeStart, float rangeEnd )
{

}

float RangeMap( float inValue, float inStart, float inEnd, float outStart, float outEnd )
{

}

float RangeMapClamped( float inValue, float inStart, float inEnd, float outStart, float outEnd )
{

}

float GetClamped( float value, float minValue, float maxValue )
{

}

float GetClampedZeroToOne( float value )
{

}

int RoundDownToInt( float value )
{

}

