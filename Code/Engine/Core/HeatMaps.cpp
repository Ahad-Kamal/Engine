#include "Engine/Core/HeatMaps.hpp"

//-----------------------------------------------------------------------------------------------
TileHeatMap::TileHeatMap( IntVec2 const& dimensions )
	:	m_dimensions( dimensions )
{
	int numTiles = m_dimensions.x * m_dimensions.y;
	m_values = new float[ numTiles ];
	SetAllValues( 0.f );
}

//-----------------------------------------------------------------------------------------------
TileHeatMap::~TileHeatMap()
{
	delete[] m_values;
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::SetAllValues( float heatValue )
{
	int numTiles = m_dimensions.x * m_dimensions.y;
	for( int heatIndex = 0; heatIndex < numTiles; heatIndex++ )
	{
		m_values[ heatIndex ] = heatValue;
	}
}

