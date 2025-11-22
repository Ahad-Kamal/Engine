#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/FloatRange.hpp"
#include <vector>


//-----------------------------------------------------------------------------------------------
struct Vertex;
struct AABB2;

//-----------------------------------------------------------------------------------------------
class TileHeatMap
{
public:
	explicit TileHeatMap( IntVec2 const& dimensions );
	~TileHeatMap();

	void AddVertsForDebugDraw( std::vector<Vertex>& verts, AABB2 totalBounds, FloatRange valueRange = FloatRange( 0.f, 1.f ),
		 Rgba8 lowColor = Rgba8( 0, 0, 0, 100 ), Rgba8 highColor = Rgba8( 255, 255, 255, 100 ), float specialValue = 999999.f, Rgba8 specialColor = Rgba8( 255, 0, 255 ) );

	float GetHeatValue( int tileIndex );
	void SetAllValues( float heatValue );
	void SetHeatValue( int tileIndex, float heatValue );
	void AddHeat( int tileIndex, float heatToAdd );

private:
	float* m_values;
	IntVec2 m_dimensions;
};