#pragma once
#include "Engine/Math/Vec2.hpp"


//-----------------------------------------------------------------------------------------------
struct AABB2;

//-----------------------------------------------------------------------------------------------
class RandomNumberGenerator
{
public:
	int RollRandomIntLessThan( int maxValue ); // Not Inclusive
	int RollRandomIntInRange( int minValue, int maxValue ); // Inclusive
	float RollRandomFloatZeroToOne(); // Inclusive
	float RollRandomFloatInRange( float minValue, float maxValue ); // Inclusive
	Vec2 RollRandomVec2InRange( Vec2 mins, Vec2 maxs );
	Vec2 RollRandomVec2InRange( AABB2 const& box );

private:
	// unsigned_int m_seed = 0;
	// int m_position = 0;
};