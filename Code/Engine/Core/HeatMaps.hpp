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


	void SetAllValues( float heatValue );

private:
	float* m_values;
	IntVec2 m_dimensions;
};