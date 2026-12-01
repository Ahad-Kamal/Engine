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
	unsigned char m_jointIndices[ 4 ] = { 0, 0, 0, 0 };
	float m_jointWeights[ 3 ] = { 1.f, 0.f, 0.f };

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
	{
		m_jointIndices[ 0 ] = jointIndex1;
		m_jointIndices[ 1 ] = jointIndex2;
		m_jointIndices[ 2 ] = jointIndex3;
		m_jointIndices[ 3 ] = jointIndex4;

		m_jointWeights[ 0 ] = jointWeight1;
		m_jointWeights[ 1 ] = jointWeight2;
		m_jointWeights[ 2 ] = jointWeight3;
	}

	SkinnedVertex( Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords,
		Vec3 const& tangent = Vec3( 1.f, 0.f, 0.f ), Vec3 const& bitangent = Vec3( 0.f, 1.f, 0.f ), Vec3 const& normal = Vec3( 0.f, 0.f, 1.f ),
		Rgba8 indices = Rgba8( 0, 0, 0, 0 ), Vec3 weights = Vec3() )
		: m_position( position )
		, m_color( color )
		, m_uvTexCoords( uvTexCoords )
		, m_tangent( tangent )
		, m_bitangent( bitangent )
		, m_normal( normal )
	{
		m_jointIndices[ 0 ] = indices.r;
		m_jointIndices[ 1 ] = indices.g;
		m_jointIndices[ 2 ] = indices.b;
		m_jointIndices[ 3 ] = indices.a;

		m_jointWeights[ 0 ] = weights.x;
		m_jointWeights[ 1 ] = weights.y;
		m_jointWeights[ 2 ] = weights.z;
	}

	SkinnedVertex( SkinnedVertex const& copyFrom )
		: m_position( copyFrom.m_position )
		, m_color( copyFrom.m_color )
		, m_uvTexCoords( copyFrom.m_uvTexCoords )
		, m_tangent( copyFrom.m_tangent )
		, m_bitangent( copyFrom.m_bitangent )
		, m_normal( copyFrom.m_normal )
	{
		m_jointIndices[ 0 ] = copyFrom.m_jointIndices[ 0 ];
		m_jointIndices[ 1 ] = copyFrom.m_jointIndices[ 1 ];
		m_jointIndices[ 2 ] = copyFrom.m_jointIndices[ 2 ];
		m_jointIndices[ 3 ] = copyFrom.m_jointIndices[ 3 ];

		m_jointWeights[ 0 ] = copyFrom.m_jointWeights[ 0 ];
		m_jointWeights[ 1 ] = copyFrom.m_jointWeights[ 1 ];
		m_jointWeights[ 2 ] = copyFrom.m_jointWeights[ 2 ];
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
		bool indicesMatch = ( m_jointIndices[ 0 ] == compare.m_jointIndices[ 0 ] ) && ( m_jointIndices[ 1 ] == compare.m_jointIndices[ 1 ] ) &&
							( m_jointIndices[ 2 ] == compare.m_jointIndices[ 2 ] ) && ( m_jointIndices[ 3 ] == compare.m_jointIndices[ 3 ] );
		bool weightsMatch = ( m_jointWeights[ 0 ] == compare.m_jointWeights[ 0 ] ) && ( m_jointWeights[ 1 ] == compare.m_jointWeights[ 1 ] ) &&
							( m_jointWeights[ 2 ] == compare.m_jointWeights[ 2 ] );

		return( positionsMatch && colorsMatch && uvsMatch && tangentsMatch && bitangentsMatch && normalsMatch && indicesMatch && weightsMatch );
	}

	bool ComparePosAndWeight( SkinnedVertex const& compare ) const
	{
		bool positionsMatch = ( m_position == compare.m_position );
		bool indicesMatch = ( m_jointIndices[ 0 ] == compare.m_jointIndices[ 0 ] ) && ( m_jointIndices[ 1 ] == compare.m_jointIndices[ 1 ] ) &&
			( m_jointIndices[ 2 ] == compare.m_jointIndices[ 2 ] ) && ( m_jointIndices[ 3 ] == compare.m_jointIndices[ 3 ] );
		bool weightsMatch = ( m_jointWeights[ 0 ] == compare.m_jointWeights[ 0 ] ) && ( m_jointWeights[ 1 ] == compare.m_jointWeights[ 1 ] ) &&
			( m_jointWeights[ 2 ] == compare.m_jointWeights[ 2 ] );

		return( positionsMatch && indicesMatch && weightsMatch );
	}
};