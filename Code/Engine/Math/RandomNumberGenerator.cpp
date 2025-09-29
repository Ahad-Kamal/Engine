#include "Engine/Math/RandomNumberGenerator.hpp"

#include <stdlib.h>

int RandomNumberGenerator::RollRandomIntLessThan(int maxValue) // Not Inclusive
{
	return rand() % maxValue;
}

int RandomNumberGenerator::RollRandomIntInRange(int minValue, int maxValue) // Inclusive
{
	return minValue + (rand() % (maxValue - minValue + 1));
}

float RandomNumberGenerator::RollRandomFloatZeroToOne() // Inclusive
{
	return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

float RandomNumberGenerator::RollRandomFloatInRange(float minValue, float maxValue) // Inclusive
{
	float zeroToOneValue = RollRandomFloatZeroToOne();
	return minValue + zeroToOneValue * (maxValue - minValue);
}
