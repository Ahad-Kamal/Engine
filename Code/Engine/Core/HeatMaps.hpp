#pragma once
#include "Engine/Math/IntVec2.hpp"
#include <vector>


//-----------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------
class TileHeatMap
{
public:
	explicit TileHeatMap( IntVec2 const& dimensions );
	~TileHeatMap();

	float GetHeatValue( int tileIndex );
	void SetAllValues( float heatValue );
	void SetHeatValue( int tileIndex, float heatValue );
	void AddHeat( int tileIndex, float heatToAdd );

private:
	float* m_values;
	IntVec2 m_dimensions;
};