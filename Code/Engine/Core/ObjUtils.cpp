#include "Engine/Core/ObjUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/Vertex.hpp"
#include <fstream>
#include <string>


//-----------------------------------------------------------------------------------------------
void LoadObjFromFile( VertexList& verts, [[maybe_unused]] IndexList& indices, std::string objFilePath )
{
	// Read in file
	std::ifstream objFile(objFilePath);
	if( !objFile.is_open() )
	{
		ERROR_AND_DIE( "Error: obj file not found" );
	}

	std::string line;
	Strings lines;

	std::vector<Vec3> vertexPositions;
	std::vector<Vec2> vertexUVs;
	std::vector<Vec3> vertexNormals;

	while( getline( objFile, line ) )
	{
		lines.push_back( line );

		Strings lineValues = SplitStringOnDelimiter( line, ' ' );

		// Read In Position
		if( lineValues[ 0 ] == "v" )
		{
			float x = stof( lineValues[ 1 ] );
			float y = stof( lineValues[ 2 ] );
			float z = stof( lineValues[ 3 ] );
			Vec3 pos = Vec3( x, y, z );
			vertexPositions.push_back( pos );
		}
		// Read In UV
		else if( lineValues[ 0 ] == "vt" )
		{
			float u = stof( lineValues[ 1 ] );
			float v = stof( lineValues[ 2 ] );
			Vec2 uv = Vec2( u, v );
			vertexUVs.push_back( uv );
		}
		// Read In Normal
		else if( lineValues[ 0 ] == "vn" )
		{
			float x = stof( lineValues[ 1 ] );
			float y = stof( lineValues[ 2 ] );
			float z = stof( lineValues[ 3 ] );
			Vec3 normal = Vec3( x, y, z );
			vertexNormals.push_back( normal );
		}
		// Read in Face
		else if( lineValues[ 0 ] == "f" )
		{
			for( unsigned int vertexIndex = 1; vertexIndex < lineValues.size(); vertexIndex++ )
			{
				Strings vertexComponents = SplitStringOnDelimiter( lineValues[ vertexIndex ], '/' );
				Vec3 position;
				Vec2 uv;
				Vec3 normal;

				if( vertexComponents.size() >= 1 )
				{
					position = vertexPositions[ stoi( vertexComponents[ 0 ] ) - 1 ];
				}
				if( vertexComponents.size() >= 2 )
				{
					uv = vertexUVs[ stoi( vertexComponents[ 1 ] ) - 1 ];
				}
				if( vertexComponents.size() >= 3 )
				{
					normal = vertexNormals[ stoi( vertexComponents[ 2 ] ) - 1 ];
				}

				int lastIndex = static_cast<int>( verts.size() );
				Vertex vertex = Vertex( position, Rgba8(), uv );
				vertex.m_normal = normal;
				verts.push_back( vertex );
				indices.push_back( lastIndex );
			}
		}
	}

	objFile.close();
}

//-----------------------------------------------------------------------------------------------
void LoadObjFromFile( VertexList& verts, std::string objFilePath )
{
	// Read in file
	std::ifstream objFile( objFilePath );
	if( !objFile.is_open() )
	{
		ERROR_AND_DIE( "Error: obj file not found" );
	}

	std::string line;
	Strings lines;

	std::vector<Vec3> vertexPositions;
	std::vector<Vec2> vertexUVs;
	std::vector<Vec3> vertexNormals;

	while( getline( objFile, line ) )
	{
		lines.push_back( line );

		Strings lineValues = SplitStringOnDelimiter( line, ' ' );

		// Read In Position
		if( lineValues[ 0 ] == "v" )
		{
			float x = stof( lineValues[ 1 ] );
			float y = stof( lineValues[ 2 ] );
			float z = stof( lineValues[ 3 ] );
			Vec3 pos = Vec3( x, y, z );
			vertexPositions.push_back( pos );
		}
		// Read In UV
		else if( lineValues[ 0 ] == "vt" )
		{
			float u = stof( lineValues[ 1 ] );
			float v = stof( lineValues[ 2 ] );
			Vec2 uv = Vec2( u, v );
			vertexUVs.push_back( uv );
		}
		// Read In Normal
		else if( lineValues[ 0 ] == "vn" )
		{
			float x = stof( lineValues[ 1 ] );
			float y = stof( lineValues[ 2 ] );
			float z = stof( lineValues[ 3 ] );
			Vec3 normal = Vec3( x, y, z );
			vertexNormals.push_back( normal );
		}
		// Read in Face
		else if( lineValues[ 0 ] == "f" )
		{
			for( unsigned int vertexIndex = 1; vertexIndex < lineValues.size(); vertexIndex++ )
			{
				Strings vertexComponents = SplitStringOnDelimiter( lineValues[ vertexIndex ], '/' );
				Vec3 position;
				Vec2 uv;
				Vec3 normal;

				if( vertexComponents.size() >= 1 )
				{
					position = vertexPositions[ stoi( vertexComponents[ 0 ] ) - 1 ];
				}
				if( vertexComponents.size() >= 2 )
				{
					uv = vertexUVs[ stoi( vertexComponents[ 1 ] ) - 1 ];
				}
				if( vertexComponents.size() >= 3 )
				{
					normal = vertexNormals[ stoi( vertexComponents[ 2 ] ) - 1 ];
				}

				Vertex vertex = Vertex( position, Rgba8(), uv );
				vertex.m_normal = normal;
				verts.push_back( vertex );
			}
		}
	}

	objFile.close();
}
