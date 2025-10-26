#include "Engine/Math/IntRange.hpp"


//-----------------------------------------------------------------------------------------------
IntRange::IntRange( IntRange const& copyFrom )
{
	m_min = copyFrom.m_min;
	m_max = copyFrom.m_max;
}

//-----------------------------------------------------------------------------------------------
IntRange::IntRange( int min, int max )
{
	m_min = min;
	m_max = max;
}

//-----------------------------------------------------------------------------------------------
bool IntRange::IsOnRange( int num ) const
{
	if( num >= m_min && num <= m_max )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool IntRange::IsOverlappingWith( IntRange const& rangeToCompare ) const
{
	if( rangeToCompare.m_min >= m_min && rangeToCompare.m_min <= m_max )
	{
		return true;
	}

	if( rangeToCompare.m_max >= m_min && rangeToCompare.m_max <= m_max )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool IntRange::operator==( IntRange const& compare ) const
{
	if( m_min == compare.m_min && m_max == compare.m_max )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool IntRange::operator!=( IntRange const& compare ) const
{
	if( m_min != compare.m_min || m_max != compare.m_max )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
void IntRange::operator=( IntRange const& copyFrom )
{
	m_min = copyFrom.m_min;
	m_max = copyFrom.m_max;
}