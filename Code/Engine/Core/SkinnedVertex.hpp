#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"


//-----------------------------------------------------------------------------------------------
struct SkinnedVertex
{
	Vec3 m_position;
	Rgba8 m_color;
	Vec2 m_uvTexCoords;
	Vec3 m_tangent;
	Vec3 m_bitangent;
	Vec3 m_normal;
	unsigned char m_jointIndex1 = 0;
	unsigned char m_jointIndex2 = 0;
	unsigned char m_jointIndex3 = 0;
	unsigned char m_jointIndex4 = 0;
	float m_jointWeight1 = 1.f;
	float m_jointWeight2 = 0.f;
	float m_jointWeight3 = 0.f;

	SkinnedVertex() = default;
	SkinnedVertex( Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords,
		Vec3 const& tangent = Vec3( 1.f, 0.f, 0.f ), Vec3 const& bitangent = Vec3( 0.f, 1.f, 0.f ), Vec3 const& normal = Vec3( 0.f, 0.f, 1.f ) )
		: m_position( position )
		, m_color( color )
		, m_uvTexCoords( uvTexCoords )
		, m_tangent( tangent )
		, m_bitangent( bitangent )
		, m_normal( normal )
	{
	}

	SkinnedVertex( Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords,
		unsigned char jointIndex1, unsigned char jointIndex2, unsigned char jointIndex3, unsigned char jointIndex4,
		float jointWeight1, float jointWeight2, float jointWeight3,
		Vec3 const& tangent = Vec3( 1.f, 0.f, 0.f ), Vec3 const& bitangent = Vec3( 0.f, 1.f, 0.f ), Vec3 const& normal = Vec3( 0.f, 0.f, 1.f ) )
		: m_position( position )
		, m_color( color )
		, m_uvTexCoords( uvTexCoords )
		, m_tangent( tangent )
		, m_bitangent( bitangent )
		, m_normal( normal )
		, m_jointIndex1( jointIndex1 )
		, m_jointIndex2( jointIndex2 )
		, m_jointIndex3( jointIndex3 )
		, m_jointIndex4( jointIndex4 )
		, m_jointWeight1( jointWeight1 )
		, m_jointWeight2( jointWeight2 )
		, m_jointWeight3( jointWeight3 )
	{
	}

	SkinnedVertex( SkinnedVertex const& copyFrom )
		: m_position( copyFrom.m_position )
		, m_color( copyFrom.m_color )
		, m_uvTexCoords( copyFrom.m_uvTexCoords )
		, m_tangent( copyFrom.m_tangent )
		, m_bitangent( copyFrom.m_bitangent )
		, m_normal( copyFrom.m_normal )
		, m_jointIndex1( copyFrom.m_jointIndex1 )
		, m_jointIndex2( copyFrom.m_jointIndex2 )
		, m_jointIndex3( copyFrom.m_jointIndex3 )
		, m_jointIndex4( copyFrom.m_jointIndex4 )
		, m_jointWeight1( copyFrom.m_jointWeight1 )
		, m_jointWeight2( copyFrom.m_jointWeight2 )
		, m_jointWeight3( copyFrom.m_jointWeight3 )
	{
	}

	SkinnedVertex( Vertex const& copyFrom )
		: m_position( copyFrom.m_position )
		, m_color( copyFrom.m_color )
		, m_uvTexCoords( copyFrom.m_uvTexCoords )
		, m_tangent( copyFrom.m_tangent )
		, m_bitangent( copyFrom.m_bitangent )
		, m_normal( copyFrom.m_normal )
	{
	}

	bool operator==( SkinnedVertex const& compare ) const
	{
		bool positionsMatch = ( m_position == compare.m_position );
		bool colorsMatch = ( m_color == compare.m_color );
		bool uvsMatch = ( m_uvTexCoords == compare.m_uvTexCoords );
		bool tangentsMatch = ( m_tangent == compare.m_tangent );
		bool bitangentsMatch = ( m_bitangent == compare.m_bitangent );
		bool normalsMatch = ( m_normal == compare.m_normal );
		bool indicesMatch = ( m_jointIndex1 == compare.m_jointIndex1 ) && ( m_jointIndex2 == compare.m_jointIndex2 ) &&
							( m_jointIndex3 == compare.m_jointIndex3 ) && ( m_jointIndex4 == compare.m_jointIndex4 );
		bool weightsMatch = ( m_jointWeight1 == compare.m_jointWeight1 ) && ( m_jointWeight2 == compare.m_jointWeight2 ) &&
							( m_jointIndex3 == compare.m_jointIndex3 );

		return( positionsMatch && colorsMatch && uvsMatch && tangentsMatch && bitangentsMatch && normalsMatch && indicesMatch && weightsMatch );
	}
};