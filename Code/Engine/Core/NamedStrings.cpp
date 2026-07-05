#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/IntVec3.hpp"


//-----------------------------------------------------------------------------------------------
void NamedStrings::PopulateFromXmlElementAttributes( XmlElement const& element )
{
	const XmlAttribute* currentAttribute = element.FirstAttribute();
	while( currentAttribute )
	{
		m_keyValuePairs.emplace( currentAttribute->Name(), currentAttribute->Value() );
		currentAttribute = currentAttribute->Next();
	}
}

//-----------------------------------------------------------------------------------------------
void NamedStrings::SetValue( std::string const& keyName, std::string const& newValue )
{
	if( m_keyValuePairs.count( keyName ) != 0 )
	{
		m_keyValuePairs[ keyName ] = newValue;
	}
	else
	{
		m_keyValuePairs.emplace( keyName, newValue );
	}
}

//-----------------------------------------------------------------------------------------------
std::string NamedStrings::GetValue( std::string const& keyName, std::string const& defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}
	
	return m_keyValuePairs.at( keyName );
}

//-----------------------------------------------------------------------------------------------
bool NamedStrings::GetValue( std::string const& keyName, bool defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}

	std::string boolValue = m_keyValuePairs.at( keyName );
	
	if( boolValue == "true" || boolValue == "True" || boolValue == "t" || boolValue == "T" || boolValue == "1" )
	{
		return true;
	}
	if( boolValue == "false" || boolValue == "False" || boolValue == "f" || boolValue == "F" || boolValue == "0" )
	{
		return false;
	}

	return defaultValue;

}

//-----------------------------------------------------------------------------------------------
int NamedStrings::GetValue( std::string const& keyName, int defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}

	return stoi( m_keyValuePairs.at( keyName ) );
}

//-----------------------------------------------------------------------------------------------
float NamedStrings::GetValue( std::string const& keyName, float defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}

	return stof( m_keyValuePairs.at( keyName ) );
}

//-----------------------------------------------------------------------------------------------
std::string NamedStrings::GetValue( std::string const& keyName, char const* defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}

	return m_keyValuePairs.at( keyName );
}

//-----------------------------------------------------------------------------------------------
Rgba8 NamedStrings::GetValue( std::string const& keyName, Rgba8 const& defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}

	return Rgba8::MakeFromText( m_keyValuePairs.at( keyName ).c_str() );
}

//-----------------------------------------------------------------------------------------------
Vec2 NamedStrings::GetValue( std::string const& keyName, Vec2 const& defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}

	return Vec2::MakeFromText( m_keyValuePairs.at( keyName ).c_str() );
}

//-----------------------------------------------------------------------------------------------
IntVec2 NamedStrings::GetValue( std::string const& keyName, IntVec2 const& defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}

	return IntVec2::MakeFromText( m_keyValuePairs.at( keyName ).c_str() );
}

//-----------------------------------------------------------------------------------------------
Vec3 NamedStrings::GetValue( std::string const& keyName, Vec3 const& defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}

	return Vec3::MakeFromText( m_keyValuePairs.at( keyName ).c_str() );
}

IntVec3 NamedStrings::GetValue( std::string const& keyName, IntVec3 const& defaultValue ) const
{
	if( m_keyValuePairs.count( keyName ) == 0 )
	{
		return defaultValue;
	}

	return IntVec3::MakeFromText( m_keyValuePairs.at( keyName ).c_str() );
}

//-----------------------------------------------------------------------------------------------
int NamedStrings::GetNumPairs() const
{
	return static_cast<int>( m_keyValuePairs.size() );
}

//-----------------------------------------------------------------------------------------------
StringMap NamedStrings::GetPairs() const
{
	return m_keyValuePairs;
}

