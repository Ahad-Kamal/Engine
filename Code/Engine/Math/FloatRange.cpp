#include "Engine/Math/FloatRange.hpp"


//-----------------------------------------------------------------------------------------------
FloatRange::FloatRange( FloatRange const& copyFrom )
{
	m_min = copyFrom.m_min;
	m_max = copyFrom.m_max;
}

//-----------------------------------------------------------------------------------------------
FloatRange::FloatRange( float min, float max )
{
	m_min = min;
	m_max = max;
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::IsOnRange( float num ) const
{
	if( num >= m_min && num <= m_max )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::IsOverlappingWith( FloatRange const& rangeToCompare ) const
{
	if( rangeToCompare.m_min > m_min && rangeToCompare.m_min < m_max )
	{
		return true;
	}
	
	if( rangeToCompare.m_max > m_min && rangeToCompare.m_max < m_max )
	{
		return true;
	}
	
	return false;
}

//-----------------------------------------------------------------------------------------------
float FloatRange::GetDifference()
{
	return m_max - m_min;
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::operator==( FloatRange const& compare ) const
{
	if( m_min == compare.m_min && m_max == compare.m_max )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool FloatRange::operator!=( FloatRange const& compare ) const
{
	if( m_min != compare.m_min || m_max != compare.m_max )
	{
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
void FloatRange::operator=( FloatRange const& copyFrom )
{
	m_min = copyFrom.m_min;
	m_max = copyFrom.m_max;
}