#include "Engine/Core/Vertex.hpp"

Vertex::Vertex()
{
	
}

Vertex::Vertex(Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords)
{
	m_pos = position;
	m_color = color;
	m_uvTexCoords = uvTexCoords;
}
