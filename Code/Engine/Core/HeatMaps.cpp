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
float TileHeatMap::GetHeatValue( int tileIndex )
{
	return m_values[ tileIndex ];
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::SetAllValues( float heatValue )
{
	int numTiles = m_dimensions.x * m_dimensions.y;
	for( int tileIndex = 0; tileIndex < numTiles; tileIndex++ )
	{
		m_values[ tileIndex ] = heatValue;
	}
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::SetHeatValue( int tileIndex, float heatValue )
{
	m_values[ tileIndex ] = heatValue;
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::AddHeat( int tileIndex, float heatToAdd )
{
	m_values[ tileIndex ] += heatToAdd;
}

