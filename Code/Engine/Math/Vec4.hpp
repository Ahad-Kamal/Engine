#pragma once
#include "Engine/Core/Rgba8.hpp"


//-----------------------------------------------------------------------------------------------
struct Vec4
{
public:
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;
	float w = 0.f;

public:
	~Vec4() {}
	Vec4() {}
	Vec4( Vec4 const& copyFrom );
	explicit Vec4( float initialX, float initialY, float initialZ, float initialW );
	explicit Vec4( Rgba8 color );

	Vec4 ConvertFromColor();

	bool		operator==( Vec4 const& compare ) const;
	Vec4 const	operator+( Vec4 const& vecToAdd ) const;
	Vec4 const	operator-( Vec4 const& vecToSubtract ) const;
	Vec4 const	operator*( float uniformScale ) const;
	Vec4 const	operator*( Vec4 const& vecToMultiply ) const;

	void		operator+=( Vec4 const& vecToAdd );
	void		operator-=( Vec4 const& vecToSubtract );
	void		operator*=( const float uniformScale );
	void		operator*=( Vec4 const& vecToMultiply );
	void		operator=( Vec4 const& copyFrom );
};