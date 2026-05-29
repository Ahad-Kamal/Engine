#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/Vec3.hpp"

Vertex::Vertex()
{
	m_position = Vec3( 0.f, 0.f, 0.f );
	m_color = Rgba8( 255, 255, 255, 255 );
	m_uvTexCoords = Vec2( 0.f, 0.f );
}

Vertex::Vertex(Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords)
{
	m_position = position;
	m_color = color;
	m_uvTexCoords = uvTexCoords;
}

Vertex::Vertex( Vec2 const& position, Rgba8 const& color, Vec2 const& uvTexCoords )
{
	m_position = Vec3( position );
	m_color = color;
	m_uvTexCoords = uvTexCoords;
}
