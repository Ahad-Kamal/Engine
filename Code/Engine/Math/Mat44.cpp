#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"

//-----------------------------------------------------------------------------------------------
Mat44::Mat44()
{
	for( int matrixIndex = 0; matrixIndex < 16; matrixIndex++ )
	{
		if( matrixIndex == Ix || matrixIndex == Jy || matrixIndex == Kz || matrixIndex == Tw )
		{
			m_values[ matrixIndex ] = 1.f;
		}
		else
		{
			m_values[ matrixIndex ] = 0.f;
		}
	}
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44( Vec2 const& iBasis2D, Vec2 const& jBasis2D, Vec2 const& translation2D )
{
	m_values[ Ix ] = iBasis2D.x;
	m_values[ Iy ] = iBasis2D.y;
	m_values[ Iz ] = 0.f;
	m_values[ Iw ] = 0.f;

	m_values[ Jx ] = jBasis2D.x;
	m_values[ Jy ] = jBasis2D.y;
	m_values[ Jz ] = 0.f;
	m_values[ Jw ] = 0.f;

	m_values[ Kx ] = 0.f;
	m_values[ Ky ] = 0.f;
	m_values[ Kz ] = 1.f;
	m_values[ Kw ] = 0.f;

	m_values[ Tx ] = translation2D.x;
	m_values[ Ty ] = translation2D.y;
	m_values[ Tz ] = 0.f;
	m_values[ Tw ] = 1.f;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44( Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D, Vec3 const& translation3D )
{
	m_values[ Ix ] = iBasis3D.x;
	m_values[ Iy ] = iBasis3D.y;
	m_values[ Iz ] = iBasis3D.z;
	m_values[ Iw ] = 0.f;

	m_values[ Jx ] = jBasis3D.x;
	m_values[ Jy ] = jBasis3D.y;
	m_values[ Jz ] = jBasis3D.z;
	m_values[ Jw ] = 0.f;

	m_values[ Kx ] = kBasis3D.x;
	m_values[ Ky ] = kBasis3D.y;
	m_values[ Kz ] = kBasis3D.z;
	m_values[ Kw ] = 0.f;

	m_values[ Tx ] = translation3D.x;
	m_values[ Ty ] = translation3D.y;
	m_values[ Tz ] = translation3D.z;
	m_values[ Tw ] = 1.f;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44( Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D )
{
	m_values[ Ix ] = iBasis4D.x;
	m_values[ Iy ] = iBasis4D.y;
	m_values[ Iz ] = iBasis4D.z;
	m_values[ Iw ] = iBasis4D.w;

	m_values[ Jx ] = jBasis4D.x;
	m_values[ Jy ] = jBasis4D.y;
	m_values[ Jz ] = jBasis4D.z;
	m_values[ Jw ] = jBasis4D.w;

	m_values[ Kx ] = kBasis4D.x;
	m_values[ Ky ] = kBasis4D.y;
	m_values[ Kz ] = kBasis4D.z;
	m_values[ Kw ] = kBasis4D.w;

	m_values[ Tx ] = translation4D.x;
	m_values[ Ty ] = translation4D.y;
	m_values[ Tz ] = translation4D.z;
	m_values[ Tw ] = translation4D.w;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44( float const* sixteenValuesBasisMajor )
{
	for( int matrixIndex = 0; matrixIndex < 16; matrixIndex++ )
	{
		m_values[ matrixIndex ] = sixteenValuesBasisMajor[ matrixIndex ];
	}
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeTranslation2D( Vec2 const& translationXY )
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeTranslation3D( Vec3 const& translationXYZ )
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeUniformScale2D( float uniformScaleXY )
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeUniformScale3D( float uniformScaleXYZ )
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeNonUniformScale2D( Vec2 const& nonUniformScaleXY )
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeNonUniformScale3D( Vec3 const& nonUniformScaleXYZ )
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeZRotationDegrees( float rotationDegreesAboutZ )
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeYRotationDegrees( float rotationDegreesAboutY )
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeXRotationDegrees( float rotationDegreesAboutX )
{
	return Mat44();
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::TransformVectorQuantity2D( Vec2 const& vectorQuantityXY ) const
{
	return Vec2();
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::TransformVectorQuantity3D( Vec3 const& vectorQuantityXYZ ) const
{
	return Vec3();
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::TransformPosition2D( Vec2 const& posiitonXY ) const
{
	return Vec2();
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::TransformPosition3D( Vec3 const& posiiton3D ) const
{
	return Vec3();
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::TransformHomogeneous3D( Vec4 const& homogenousPoint3D ) const
{
	return Vec4();
}

//-----------------------------------------------------------------------------------------------
float* Mat44::GetAsFloatArray()
{
	return m_values;
}

//-----------------------------------------------------------------------------------------------
float* const Mat44::GetAsFloatArray() const
{
	float temp = 0;
	float* tempPtr = &temp;
	return tempPtr;
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::GetIBasis2D() const
{
	return Vec2();
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::GetJBasis2D() const
{
	return Vec2();
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::GetTranslation2D() const
{
	return Vec2();
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetIBasis3D() const
{
	return Vec3();
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetJBasis3D() const
{
	return Vec3();
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetKBasis3D() const
{
	return Vec3();
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetTranslation3D() const
{
	return Vec3();
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetIBasis4D() const
{
	return Vec4();
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetJBasis4D() const
{
	return Vec4();
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetKBasis4D() const
{
	return Vec4();
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetTranslation4D() const
{
	return Vec4();
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetTranslation2D( Vec2 const& translationXY )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::SetTranslation3D( Vec3 const& translationXYZ )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJ2D( Vec2 const& iBasis2D, Vec2 const& jBasis2D )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJT2D( Vec2 const& iBasis2D, Vec2 const& jBasis2D, Vec2 const& translationXY )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJK3D( Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJKT3D( Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D, Vec3 const& translationXYZ )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJKT4D( Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::Append( Mat44 const& appendThis )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendZRotation( float degreesRotationAboutZ )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendYRotation( float degreesRotationAboutY )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendXRotation( float degreesRotationAboutX )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendTranslation2D( Vec2 const& translationXY )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendTranslation3D( Vec3 const& translationXYZ )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleUniform2D( float uniformScaleXY )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleUniform3D( float uniformScaleXYZ )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleNonUniform2D( Vec2 const& nonUniformScaleXY )
{

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleNonUniform3D( Vec3 const& nonUniformScaleXYZ )
{

}