#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/MathUtils.hpp"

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
	Vec2 iBasis = Vec2( 1.f, 0.f );
	Vec2 jBasis = Vec2( 0.f, 1.f );

	return Mat44( iBasis, jBasis, translationXY );
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeTranslation3D( Vec3 const& translationXYZ )
{
	Vec3 iBasis = Vec3( 1.f, 0.f, 0.f );
	Vec3 jBasis = Vec3( 0.f, 1.f, 0.f );
	Vec3 kBasis = Vec3( 0.f, 0.f, 1.f );

	return Mat44( iBasis, jBasis, kBasis, translationXYZ );
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeUniformScale2D( float uniformScaleXY )
{
	Vec2 iBasis = Vec2( uniformScaleXY, 0.f );
	Vec2 jBasis = Vec2( 0.f, uniformScaleXY );

	return Mat44( iBasis, jBasis, Vec2() );
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeUniformScale3D( float uniformScaleXYZ )
{
	Vec3 iBasis = Vec3( uniformScaleXYZ, 0.f, 0.f );
	Vec3 jBasis = Vec3( 0.f, uniformScaleXYZ, 0.f );
	Vec3 kBasis = Vec3( 0.f, 0.f, uniformScaleXYZ );

	return Mat44( iBasis, jBasis, kBasis, Vec3() );
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeNonUniformScale2D( Vec2 const& nonUniformScaleXY )
{
	Vec2 iBasis = Vec2( nonUniformScaleXY.x, 0.f );
	Vec2 jBasis = Vec2( 0.f, nonUniformScaleXY.y );

	return Mat44( iBasis, jBasis, Vec2() );
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeNonUniformScale3D( Vec3 const& nonUniformScaleXYZ )
{
	Vec3 iBasis = Vec3( nonUniformScaleXYZ.x, 0.f, 0.f );
	Vec3 jBasis = Vec3( 0.f, nonUniformScaleXYZ.y, 0.f );
	Vec3 kBasis = Vec3( 0.f, 0.f, nonUniformScaleXYZ.z );

	return Mat44( iBasis, jBasis, kBasis, Vec3() );
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeZRotationDegrees( float rotationDegreesAboutZ )
{
	Vec3 iBasis = Vec3( CosDegrees( rotationDegreesAboutZ ), SinDegrees( rotationDegreesAboutZ ), 0.f );
	Vec3 jBasis = Vec3( -SinDegrees( rotationDegreesAboutZ) , CosDegrees( rotationDegreesAboutZ ) , 0.f );
	Vec3 kBasis = Vec3( 0.f, 0.f, 1.f );

	return Mat44( iBasis, jBasis, kBasis, Vec3() );
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeYRotationDegrees( float rotationDegreesAboutY )
{
	Vec3 iBasis = Vec3( CosDegrees( rotationDegreesAboutY ), 0.f, -SinDegrees( rotationDegreesAboutY ) );
	Vec3 jBasis = Vec3( 0.f, 1.f, 0.f );
	Vec3 kBasis = Vec3( SinDegrees( rotationDegreesAboutY ), 0.f, CosDegrees( rotationDegreesAboutY ) );

	return Mat44( iBasis, jBasis, kBasis, Vec3() );
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeXRotationDegrees( float rotationDegreesAboutX )
{
	Vec3 iBasis = Vec3( 1.f, 0.f, 0.f );
	Vec3 jBasis = Vec3( 0.f, CosDegrees( rotationDegreesAboutX ), SinDegrees( rotationDegreesAboutX ) );
	Vec3 kBasis = Vec3( 0.f, -SinDegrees( rotationDegreesAboutX ), CosDegrees( rotationDegreesAboutX ) );

	return Mat44( iBasis, jBasis, kBasis, Vec3() );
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
float const* Mat44::GetAsFloatArray() const
{
	return m_values;
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::GetIBasis2D() const
{
	return Vec2( m_values[ Ix ], m_values[ Iy ] );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::GetJBasis2D() const
{
	return Vec2( m_values[ Jx ], m_values[ Jy ] );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::GetTranslation2D() const
{
	return Vec2( m_values[ Tx ], m_values[ Ty ] );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetIBasis3D() const
{
	return Vec3( m_values[ Ix ], m_values[ Iy ], m_values[ Iz ] );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetJBasis3D() const
{
	return Vec3( m_values[ Jx ], m_values[ Jy ], m_values[ Jz ] );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetKBasis3D() const
{
	return Vec3( m_values[ Kx ], m_values[ Ky ], m_values[ Kz ] );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetTranslation3D() const
{
	return Vec3( m_values[ Tx ], m_values[ Ty ], m_values[ Tz ] );
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetIBasis4D() const
{
	return Vec4( m_values[ Ix ], m_values[ Iy ], m_values[ Iz ], m_values[ Iw ] );
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetJBasis4D() const
{
	return Vec4( m_values[ Jx ], m_values[ Jy ], m_values[ Jz ], m_values[ Jw ] );
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetKBasis4D() const
{
	return Vec4( m_values[ Kx ], m_values[ Ky ], m_values[ Kz ], m_values[ Kw ] );
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetTranslation4D() const
{
	return Vec4( m_values[ Tx ], m_values[ Ty ], m_values[ Tz ], m_values[ Tw ] );
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetTranslation2D( Vec2 const& translationXY )
{
	m_values[ Tx ] = translationXY.x;
	m_values[ Ty ] = translationXY.y;
	m_values[ Tz ] = 0.f;
	m_values[ Tw ] = 1.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetTranslation3D( Vec3 const& translationXYZ )
{
	m_values[ Tx ] = translationXYZ.x;
	m_values[ Ty ] = translationXYZ.y;
	m_values[ Tz ] = translationXYZ.z;
	m_values[ Tw ] = 1.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJ2D( Vec2 const& iBasis2D, Vec2 const& jBasis2D )
{
	m_values[ Ix ] = iBasis2D.x;
	m_values[ Iy ] = iBasis2D.y;
	m_values[ Iz ] = 0.f;
	m_values[ Iw ] = 0.f;

	m_values[ Jx ] = jBasis2D.x;
	m_values[ Jy ] = jBasis2D.y;
	m_values[ Jz ] = 0.f;
	m_values[ Jw ] = 0.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJT2D( Vec2 const& iBasis2D, Vec2 const& jBasis2D, Vec2 const& translationXY )
{
	m_values[ Ix ] = iBasis2D.x;
	m_values[ Iy ] = iBasis2D.y;
	m_values[ Iz ] = 0.f;
	m_values[ Iw ] = 0.f;

	m_values[ Jx ] = jBasis2D.x;
	m_values[ Jy ] = jBasis2D.y;
	m_values[ Jz ] = 0.f;
	m_values[ Jw ] = 0.f;

	m_values[ Tx ] = translationXY.x;
	m_values[ Ty ] = translationXY.y;
	m_values[ Tz ] = 0.f;
	m_values[ Tw ] = 1.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJK3D( Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D )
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
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJKT3D( Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D, Vec3 const& translationXYZ )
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

	m_values[ Tx ] = translationXYZ.x;
	m_values[ Ty ] = translationXYZ.y;
	m_values[ Tz ] = translationXYZ.z;
	m_values[ Tw ] = 1.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJKT4D( Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D )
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
void Mat44::Append( Mat44 const& appendThis )
{
	float const* appendValues = appendThis.GetAsFloatArray();
	Mat44 temp = Mat44( m_values );

	m_values[ Ix ] = ( temp.m_values[ Ix ] * appendValues[ Ix ] ) + ( temp.m_values[ Jx ] * appendValues[ Iy ] ) + ( temp.m_values[ Kx ] * appendValues[ Iz ] ) + ( temp.m_values[ Tx ] * appendValues[ Iw ] );
	m_values[ Iy ] = ( temp.m_values[ Iy ] * appendValues[ Ix ] ) + ( temp.m_values[ Jy ] * appendValues[ Iy ] ) + ( temp.m_values[ Ky ] * appendValues[ Iz ] ) + ( temp.m_values[ Ty ] * appendValues[ Iw ] );
	m_values[ Iz ] = ( temp.m_values[ Iz ] * appendValues[ Ix ] ) + ( temp.m_values[ Jz ] * appendValues[ Iy ] ) + ( temp.m_values[ Kz ] * appendValues[ Iz ] ) + ( temp.m_values[ Tz ] * appendValues[ Iw ] );
	m_values[ Iw ] = ( temp.m_values[ Iw ] * appendValues[ Ix ] ) + ( temp.m_values[ Jw ] * appendValues[ Iy ] ) + ( temp.m_values[ Kw ] * appendValues[ Iz ] ) + ( temp.m_values[ Tw ] * appendValues[ Iw ] );

	m_values[ Jx ] = ( temp.m_values[ Ix ] * appendValues[ Jx ] ) + ( temp.m_values[ Jx ] * appendValues[ Jy ] ) + ( temp.m_values[ Kx ] * appendValues[ Jz ] ) + ( temp.m_values[ Tx ] * appendValues[ Jw ] );
	m_values[ Jy ] = ( temp.m_values[ Iy ] * appendValues[ Jx ] ) + ( temp.m_values[ Jy ] * appendValues[ Jy ] ) + ( temp.m_values[ Ky ] * appendValues[ Jz ] ) + ( temp.m_values[ Ty ] * appendValues[ Jw ] );
	m_values[ Jz ] = ( temp.m_values[ Iz ] * appendValues[ Jx ] ) + ( temp.m_values[ Jz ] * appendValues[ Jy ] ) + ( temp.m_values[ Kz ] * appendValues[ Jz ] ) + ( temp.m_values[ Tz ] * appendValues[ Jw ] );
	m_values[ Jw ] = ( temp.m_values[ Iw ] * appendValues[ Jx ] ) + ( temp.m_values[ Jw ] * appendValues[ Jy ] ) + ( temp.m_values[ Kw ] * appendValues[ Jz ] ) + ( temp.m_values[ Tw ] * appendValues[ Jw ] );

	m_values[ Kx ] = ( temp.m_values[ Ix ] * appendValues[ Kx ] ) + ( temp.m_values[ Jx ] * appendValues[ Ky ] ) + ( temp.m_values[ Kx ] * appendValues[ Kz ] ) + ( temp.m_values[ Tx ] * appendValues[ Kw ] );
	m_values[ Ky ] = ( temp.m_values[ Iy ] * appendValues[ Kx ] ) + ( temp.m_values[ Jy ] * appendValues[ Ky ] ) + ( temp.m_values[ Ky ] * appendValues[ Kz ] ) + ( temp.m_values[ Ty ] * appendValues[ Kw ] );
	m_values[ Kz ] = ( temp.m_values[ Iz ] * appendValues[ Kx ] ) + ( temp.m_values[ Jz ] * appendValues[ Ky ] ) + ( temp.m_values[ Kz ] * appendValues[ Kz ] ) + ( temp.m_values[ Tz ] * appendValues[ Kw ] );
	m_values[ Kw ] = ( temp.m_values[ Iw ] * appendValues[ Kx ] ) + ( temp.m_values[ Jw ] * appendValues[ Ky ] ) + ( temp.m_values[ Kw ] * appendValues[ Kz ] ) + ( temp.m_values[ Tw ] * appendValues[ Kw ] );

	m_values[ Tx ] = ( temp.m_values[ Ix ] * appendValues[ Tx ] ) + ( temp.m_values[ Jx ] * appendValues[ Ty ] ) + ( temp.m_values[ Kx ] * appendValues[ Tz ] ) + ( temp.m_values[ Tx ] * appendValues[ Tw ] );
	m_values[ Ty ] = ( temp.m_values[ Iy ] * appendValues[ Tx ] ) + ( temp.m_values[ Jy ] * appendValues[ Ty ] ) + ( temp.m_values[ Ky ] * appendValues[ Tz ] ) + ( temp.m_values[ Ty ] * appendValues[ Tw ] );
	m_values[ Tz ] = ( temp.m_values[ Iz ] * appendValues[ Tx ] ) + ( temp.m_values[ Jz ] * appendValues[ Ty ] ) + ( temp.m_values[ Kz ] * appendValues[ Tz ] ) + ( temp.m_values[ Tz ] * appendValues[ Tw ] );
	m_values[ Tw ] = ( temp.m_values[ Iw ] * appendValues[ Tx ] ) + ( temp.m_values[ Jw ] * appendValues[ Ty ] ) + ( temp.m_values[ Kw ] * appendValues[ Tz ] ) + ( temp.m_values[ Tw ] * appendValues[ Tw ] );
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
	Mat44 temp = Mat44( m_values );

	m_values[ Tx ] = ( temp.m_values[ Ix ] * translationXY.x ) + ( temp.m_values[ Jx ] * translationXY.y ) + temp.m_values[ Tx ];
	m_values[ Ty ] = ( temp.m_values[ Iy ] * translationXY.x ) + ( temp.m_values[ Jy ] * translationXY.y ) + temp.m_values[ Ty ];
	m_values[ Tz ] = ( temp.m_values[ Iz ] * translationXY.x ) + ( temp.m_values[ Jz ] * translationXY.y ) + temp.m_values[ Tz ];
	m_values[ Tw ] = ( temp.m_values[ Iw ] * translationXY.x ) + ( temp.m_values[ Jw ] * translationXY.y ) + temp.m_values[ Tw ];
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