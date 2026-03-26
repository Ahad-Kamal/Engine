#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/IntVec3.hpp"


//-----------------------------------------------------------------------------------------------
int ParseXmlAttribute( XmlElement const& element, char const* attributeName, int defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	return attribute->IntValue();
}

//-----------------------------------------------------------------------------------------------
char ParseXmlAttribute( XmlElement const& element, char const* attributeName, char defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	char const* value = attribute->Value();
	if( !value )
	{
		return defaultValue;
	}

	return value[ 0 ];
}

//-----------------------------------------------------------------------------------------------
bool ParseXmlAttribute( XmlElement const& element, char const* attributeName, bool defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	return attribute->BoolValue();
}

//-----------------------------------------------------------------------------------------------
float ParseXmlAttribute( XmlElement const& element, char const* attributeName, float defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	return attribute->FloatValue();
}

//-----------------------------------------------------------------------------------------------
Rgba8 ParseXmlAttribute( XmlElement const& element, char const* attributeName, Rgba8 const& defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	char const* value = attribute->Value();
	if( !value )
	{
		return defaultValue;
	}

	Rgba8 color = Rgba8::MakeFromText( value );
	return color;
}

//-----------------------------------------------------------------------------------------------
Vec2 ParseXmlAttribute( XmlElement const& element, char const* attributeName, Vec2 const& defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	char const* value = attribute->Value();
	if( !value )
	{
		return defaultValue;
	}

	Vec2 vec = Vec2::MakeFromText( value );
	return vec;
}

//-----------------------------------------------------------------------------------------------
IntVec2 ParseXmlAttribute( XmlElement const& element, char const* attributeName, IntVec2 const& defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	char const* value = attribute->Value();
	if( !value )
	{
		return defaultValue;
	}

	IntVec2 intVec = IntVec2::MakeFromText( value );
	return intVec;
}

//-----------------------------------------------------------------------------------------------
Vec3 ParseXmlAttribute( XmlElement const& element, char const* attributeName, Vec3 const& defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	char const* value = attribute->Value();
	if( !value )
	{
		return defaultValue;
	}

	Vec3 vec = Vec3::MakeFromText( value );
	return vec;
}

//-----------------------------------------------------------------------------------------------
IntVec3 ParseXmlAttribute( XmlElement const& element, char const* attributeName, IntVec3 const& defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	char const* value = attribute->Value();
	if( !value )
	{
		return defaultValue;
	}

	IntVec3 intVec = IntVec3::MakeFromText( value );
	return intVec;
}

//-----------------------------------------------------------------------------------------------
std::string ParseXmlAttribute( XmlElement const& element, char const* attributeName, std::string const& defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	char const* value = attribute->Value();
	if( !value )
	{
		return defaultValue;
	}

	return value;
}

//-----------------------------------------------------------------------------------------------
std::string ParseXmlAttribute( XmlElement const& element, char const* attributeName, char const* defaultValue )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValue;
	}

	char const* value = attribute->Value();
	if( !value )
	{
		return defaultValue;
	}

	return value;
}

//-----------------------------------------------------------------------------------------------
Strings ParseXmlAttribute( XmlElement const& element, char const* attributeName, Strings const& defaultValues, char delimiter /*= ',' */ )
{
	const XmlAttribute* attribute = element.FindAttribute( attributeName );

	if( !attribute )
	{
		return defaultValues;
	}

	char const* value = attribute->Value();
	if( !value )
	{
		return defaultValues;
	}

	std::vector<std::string> splitText = SplitStringOnDelimiter( value, delimiter );
	return splitText;
}