#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <cstdio>


//-----------------------------------------------------------------------------------------------
int FileReadToBuffer( std::vector<uint8_t>& outBuffer, const std::string& filename )
{
	FILE* filePointer;
	errno_t err = fopen_s( &filePointer, filename.c_str(), "rb" );
	if( err )
	{
		ERROR_RECOVERABLE( filename + " could not be opened" );
		return 0;
	}

	std::fseek( filePointer, 0, SEEK_END );
	const size_t filesize = std::ftell( filePointer );
	std::fseek( filePointer, 0, SEEK_SET );

	outBuffer.resize( filesize );
	const size_t numRead = std::fread( outBuffer.data(), 1, filesize, filePointer);

	if( numRead == 0 )
	{
		ERROR_RECOVERABLE( filename + " could not be read" );
	}

	std::fclose( filePointer );

	return static_cast<int>( numRead );
}

//-----------------------------------------------------------------------------------------------
int FileReadToString( std::string& outString, const std::string& filename )
{
	std::vector<uint8_t> buffer;
	const int numRead = FileReadToBuffer( buffer, filename );
	buffer.push_back( '\0' );
	outString = std::string( buffer.begin(), buffer.end() );

	return numRead;
}

//-----------------------------------------------------------------------------------------------
int FileWriteFromBuffer( std::vector<uint8_t>& inBuffer, const std::string& filename )
{

}

//-----------------------------------------------------------------------------------------------
bool FileExists( const std::string& filename )
{
	struct stat buffer;
	return stat( filename.c_str(), & buffer) == 0;
}