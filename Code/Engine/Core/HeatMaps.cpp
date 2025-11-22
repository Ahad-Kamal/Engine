#include "Engine/Core/HeatMaps.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/MathUtils.hpp"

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

void TileHeatMap::AddVertsForDebugDraw( std::vector<Vertex>& verts, AABB2 totalBounds, FloatRange valueRange /*= FloatRange( 0.f, 1.f )*/,
	 Rgba8 lowColor /*= Rgba8( 0, 0, 0, 100 )*/, Rgba8 highColor /*= Rgba8( 255, 255, 255, 100 )*/, float specialValue /*= 999999.f*/, Rgba8 specialColor /*= Rgba8( 255, 0, 255 ) */ )
{
	for( int tileIndex = 0; tileIndex < m_dimensions.x * m_dimensions.y; tileIndex++ )
	{
		Rgba8 colorValue;
		if( m_values[ tileIndex ] == specialValue )
		{
			colorValue = specialColor;
		}
		else
		{
			float valueFromZeroToOne = GetFractionWithinRange( m_values[ tileIndex ], valueRange.m_min, valueRange.m_max );
			colorValue = Rgba8::InterpolateValues( lowColor, highColor, valueFromZeroToOne );
		}

		float minX = static_cast<float>( tileIndex % static_cast<int>( totalBounds.m_maxs.x ) );
		float maxX = minX + 1.f;
		float minY = static_cast<float>( tileIndex / static_cast<int>( totalBounds.m_maxs.x ) );
		float maxY = minY + 1.f;
		AABB2 box = AABB2( minX, minY, maxX, maxY );
		AddVertsForAABB2D( verts, box, colorValue );
	}
}

//-----------------------------------------------------------------------------------------------
float TileHeatMap::GetHeatValue( int tileIndex )
{
	return m_values[ tileIndex ];
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::SetAllValues( float heatValue )
{
	for( int tileIndex = 0; tileIndex < m_dimensions.x * m_dimensions.y; tileIndex++ )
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

