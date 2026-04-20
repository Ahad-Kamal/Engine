#include "Engine/Math/RandomNumberGenerator.hpp"
#include "Engine/Math/AABB2.hpp"
#include <stdlib.h>


//-----------------------------------------------------------------------------------------------
int RandomNumberGenerator::RollRandomIntLessThan(int maxValue) // Not Inclusive
{
	return rand() % maxValue;
}

//-----------------------------------------------------------------------------------------------
int RandomNumberGenerator::RollRandomIntInRange(int minValue, int maxValue) // Inclusive
{
	return minValue + (rand() % (maxValue - minValue + 1));
}

//-----------------------------------------------------------------------------------------------
float RandomNumberGenerator::RollRandomFloatZeroToOne() // Inclusive
{
	return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

//-----------------------------------------------------------------------------------------------
float RandomNumberGenerator::RollRandomFloatInRange(float minValue, float maxValue) // Inclusive
{
	float zeroToOneValue = RollRandomFloatZeroToOne();
	return minValue + zeroToOneValue * (maxValue - minValue);
}

//-----------------------------------------------------------------------------------------------
Vec2 RandomNumberGenerator::RollRandomVec2InRange( Vec2 mins, Vec2 maxs )
{
	float xPos = RollRandomFloatInRange( mins.x, maxs.x );
	float yPos = RollRandomFloatInRange( mins.y, maxs.y );

	return Vec2( xPos, yPos );
}

//-----------------------------------------------------------------------------------------------
Vec2 RandomNumberGenerator::RollRandomVec2InRange( AABB2 const& box )
{
	float xPos = RollRandomFloatInRange( box.m_mins.x, box.m_maxs.x );
	float yPos = RollRandomFloatInRange( box.m_mins.y, box.m_maxs.y );

	return Vec2( xPos, yPos );
}