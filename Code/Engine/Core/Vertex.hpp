#pragma once
#include <Engine/Math/Vec3.hpp>
#include "Rgba8.hpp"
#include <Engine/Math/Vec2.hpp>

struct Vertex
{
	Vec3 m_position;
	Rgba8 m_color;
	Vec2 m_uvTexCoords;
	Vec3 m_tangent;
	Vec3 m_bitangent;
	Vec3 m_normal;

	Vertex() = default;
	Vertex( Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords,
		Vec3 const& tangent = Vec3( 1.f, 0.f, 0.f ), Vec3 const& bitangent = Vec3( 0.f, 1.f, 0.f ), Vec3 const& normal = Vec3( 0.f, 0.f, 1.f ) )
		: m_position( position )
		, m_color( color )
		, m_uvTexCoords( uvTexCoords )
		, m_tangent( tangent )
		, m_bitangent( bitangent )
		, m_normal( normal )
	{
	}

	Vertex( float px, float py, float pz,
		unsigned char r, unsigned char g, unsigned char b, unsigned char a,
		float u, float v,
		float tx, float ty, float tz,
		float bx, float by, float bz,
		float nx, float ny, float nz )
		: m_position( px, py, pz )
		, m_color( r, g, b, a )
		, m_uvTexCoords( u, v )
		, m_tangent( tx, ty, tz )
		, m_bitangent( bx, by, bz )
		, m_normal( nx, ny, nz )
	{
	}

	Vertex( Vertex const& copyFrom )
		: m_position( copyFrom.m_position )
		, m_color( copyFrom.m_color )
		, m_uvTexCoords( copyFrom.m_uvTexCoords )
		, m_tangent( copyFrom.m_tangent )
		, m_bitangent( copyFrom.m_bitangent )
		, m_normal( copyFrom.m_normal )
	{
	}

	Vertex( Vec2 const& position, Rgba8 const& color, Vec2 const& uvTexCoords,
		Vec3 const& tangent = Vec3( 1.f, 0.f, 0.f ), Vec3 const& bitangent = Vec3( 0.f, 1.f, 0.f ), Vec3 const& normal = Vec3( 0.f, 0.f, 1.f ) )
		: m_color( color )
		, m_uvTexCoords( uvTexCoords )
		, m_tangent( tangent )
		, m_bitangent( bitangent )
		, m_normal( normal )
	{
		m_position = Vec3( position );
	}

	bool operator==( Vertex const& compare ) const
	{
		bool positionsMatch = ( m_position == compare.m_position );
		bool colorsMatch = ( m_color == compare.m_color );
		bool uvsMatch = ( m_uvTexCoords == compare.m_uvTexCoords );
		bool tangentsMatch = ( m_tangent == compare.m_tangent );
		bool bitangentsMatch = ( m_bitangent == compare.m_bitangent );
		bool normalsMatch = ( m_normal == compare.m_normal );

		return( positionsMatch && colorsMatch && uvsMatch && tangentsMatch && bitangentsMatch && normalsMatch );
	}
};