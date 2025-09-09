#pragma once

class RandomNumberGenerator
{
public:
	int RollRandomIntLessThan( int maxValue ); // Not Inclusive
	int RollRandomIntInRange( int minValue, int maxValue ); // Inclusive
	float RollRandomFloatZeroToOne(); // Inclusive
	float RollRandomFloatInRange( float minValue, float maxValue ); // Inclusive

private:
	// unsigned_int m_seed = 0;
	// int m_position = 0;
};