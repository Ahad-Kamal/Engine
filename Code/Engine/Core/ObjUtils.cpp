#include "Engine/Core/ObjUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <fstream>
#include <string>


//-----------------------------------------------------------------------------------------------
void LoadObjFromFile( VertexList& verts, IndexList& indexes, std::string objFilePath )
{
	std::ifstream objFile(objFilePath);
	if( !objFile.is_open() )
	{
		ERROR_AND_DIE( "Error: obj file not found" );
	}

	std::string line;
	Strings lines;

	while( getline( objFile, line ) )
	{
		lines.push_back( line );

		Strings lineValues = SplitStringOnDelimiter( line, ' ' );

		if( lineValues[ 0 ] == "v" )
		{
			float x = stof( lineValues[ 1 ] );
		}
	}

	objFile.close();
}