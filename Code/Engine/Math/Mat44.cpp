#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Quaternions.hpp"
#include <math.h>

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
Mat44 const Mat44::MakeOrthoProjection( float left, float right, float bottom, float top, float zNear, float zFar )
{
	Mat44 orthoProj;

	float scaleX = 2.f / ( right - left );
	float translationX = ( left + right ) / ( left - right );

	float scaleY = 2.f / ( top - bottom );
	float translationY = ( bottom + top ) / ( bottom - top );

	float scaleZ =  1.f / ( zFar - zNear );
	float translationZ = zNear / ( zNear - zFar );

	orthoProj.m_values[ Ix ] = scaleX;
	orthoProj.m_values[ Jy ] = scaleY;
	orthoProj.m_values[ Kz ] = scaleZ;

	orthoProj.m_values[ Tx ] = translationX;
	orthoProj.m_values[ Ty ] = translationY;
	orthoProj.m_values[ Tz ] = translationZ;

	return orthoProj;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakePerspectiveProjection( float forYDegrees, float aspect, float zNear, float zFar )
{
	Mat44 perspectiveProj;

	float c = CosDegrees( forYDegrees * 0.5f );
	float s = SinDegrees( forYDegrees * 0.5f );
	float scaleY = c / s;
	float scaleX = scaleY / aspect;
	
	float scaleZ = zFar / ( zFar - zNear );
	float translationZ = ( zNear * zFar ) / ( zNear - zFar );

	perspectiveProj.m_values[ Ix ] = scaleX;
	perspectiveProj.m_values[ Jy ] = scaleY;
	perspectiveProj.m_values[ Kz ] = scaleZ;

	perspectiveProj.m_values[ Kw ] = 1.0f;
	perspectiveProj.m_values[ Tz ] = translationZ;
	perspectiveProj.m_values[ Tw ] = 0.0f;

	return perspectiveProj;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeLookAtTransform( Vec3 const& position, Vec3 const& target )
{
	Vec3 iBasis = ( target - position ).GetNormalized();
	Vec3 jBasis;
	Vec3 kBasis;
	Vec3 worldUp = Vec3( 0.f, 0.f, 1.f );

	if( fabs( DotProduct3D( iBasis, worldUp ) ) < 0.99999f )
	{
		jBasis = CrossProduct3D( worldUp, iBasis ).GetNormalized();
		kBasis = CrossProduct3D( iBasis, jBasis );
	}
	else
	{
		Vec3 worldLeft = Vec3( 0.f, 1.f, 0.f );
		kBasis = CrossProduct3D( iBasis, worldLeft ).GetNormalized();
		jBasis = CrossProduct3D( kBasis, iBasis );
	}

	Mat44 transform = Mat44( iBasis, jBasis, kBasis, Vec3() );

	return transform;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeFromEuler( EulerAngles const& angle )
{
	float Cy = CosDegrees( angle.m_yawDegrees );
	float Sy = SinDegrees( angle.m_yawDegrees );

	float Cp = CosDegrees( angle.m_pitchDegrees );
	float Sp = SinDegrees( angle.m_pitchDegrees );

	float Cr = CosDegrees( angle.m_rollDegrees );
	float Sr = SinDegrees( angle.m_rollDegrees );

	float Ix = Cy * Cp;
	float Iy = Sy * Cp;
	float Iz = -Sp;
	Vec3 IFwd = Vec3( Ix, Iy, Iz );

	float Jx = ( Cy * Sp * Sr ) - ( Sy * Cr );
	float Jy = ( Sy * Sp * Sr ) + ( Cy * Cr );
	float Jz = Cp * Sr;
	Vec3 JLeft = Vec3( Jx, Jy, Jz );

	float Kx = ( Cy * Sp * Cr ) + ( Sy * Sr );
	float Ky = ( Sy * Sp * Cr ) - ( Cy * Sr );
	float Kz = Cp * Cr;
	Vec3 Kup = Vec3( Kx, Ky, Kz );

	return Mat44( IFwd, JLeft, Kup, Vec3() );
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeFromEuler( float yawDegrees, float pitchDegrees, float rollDegrees )
{
	float Cy = CosDegrees( yawDegrees );
	float Sy = SinDegrees( yawDegrees );

	float Cp = CosDegrees( pitchDegrees );
	float Sp = SinDegrees( pitchDegrees );

	float Cr = CosDegrees( rollDegrees );
	float Sr = SinDegrees( rollDegrees );

	float Ix = Cy * Cp;
	float Iy = Sy * Cp;
	float Iz = -Sp;
	Vec3 IFwd = Vec3( Ix, Iy, Iz );

	float Jx = ( Cy * Sp * Sr ) - ( Sy * Cr );
	float Jy = ( Sy * Sp * Sr ) + ( Cy * Cr );
	float Jz = Cp * Sr;
	Vec3 JLeft = Vec3( Jx, Jy, Jz );

	float Kx = ( Cy * Sp * Cr ) + ( Sy * Sr );
	float Ky = ( Sy * Sp * Cr ) - ( Cy * Sr );
	float Kz = Cp * Cr;
	Vec3 Kup = Vec3( Kx, Ky, Kz );

	return Mat44( IFwd, JLeft, Kup, Vec3() );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::TransformVectorQuantity2D( Vec2 const& vectorQuantityXY ) const
{
	float x = ( m_values[ Ix ] * vectorQuantityXY.x ) + ( m_values[ Jx ] * vectorQuantityXY.y );
	float y = ( m_values[ Iy ] * vectorQuantityXY.x ) + ( m_values[ Jy ] * vectorQuantityXY.y );

	return Vec2( x, y );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::TransformVectorQuantity3D( Vec3 const& vectorQuantityXYZ ) const
{
	float x = ( m_values[ Ix ] * vectorQuantityXYZ.x ) + ( m_values[ Jx ] * vectorQuantityXYZ.y ) + ( m_values[ Kx ] * vectorQuantityXYZ.z );
	float y = ( m_values[ Iy ] * vectorQuantityXYZ.x ) + ( m_values[ Jy ] * vectorQuantityXYZ.y ) + ( m_values[ Ky ] * vectorQuantityXYZ.z );
	float z = ( m_values[ Iz ] * vectorQuantityXYZ.x ) + ( m_values[ Jz ] * vectorQuantityXYZ.y ) + ( m_values[ Kz ] * vectorQuantityXYZ.z );

	return Vec3( x, y, z );
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::TransformPosition2D( Vec2 const& positionXY ) const
{
	float x = ( m_values[ Ix ] * positionXY.x ) + ( m_values[ Jx ] * positionXY.y ) + m_values[ Tx ];
	float y = ( m_values[ Iy ] * positionXY.x ) + ( m_values[ Jy ] * positionXY.y ) + m_values[ Ty ];

	return Vec2( x, y );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::TransformPosition3D( Vec3 const& postiton3D ) const
{
	float x = ( m_values[ Ix ] * postiton3D.x ) + ( m_values[ Jx ] * postiton3D.y ) + ( m_values[ Kx ] * postiton3D.z ) + m_values[ Tx ];
	float y = ( m_values[ Iy ] * postiton3D.x ) + ( m_values[ Jy ] * postiton3D.y ) + ( m_values[ Ky ] * postiton3D.z ) + m_values[ Ty ];
	float z = ( m_values[ Iz ] * postiton3D.x ) + ( m_values[ Jz ] * postiton3D.y ) + ( m_values[ Kz ] * postiton3D.z ) + m_values[ Tz ];

	return Vec3( x, y, z );
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::TransformHomogeneous3D( Vec3 const& homogenousPoint3D ) const
{
	float x = ( m_values[ Ix ] * homogenousPoint3D.x ) + ( m_values[ Jx ] * homogenousPoint3D.y ) + ( m_values[ Kx ] * homogenousPoint3D.z ) + ( m_values[ Tx ] * 1.f );
	float y = ( m_values[ Iy ] * homogenousPoint3D.x ) + ( m_values[ Jy ] * homogenousPoint3D.y ) + ( m_values[ Ky ] * homogenousPoint3D.z ) + ( m_values[ Ty ] * 1.f );
	float z = ( m_values[ Iz ] * homogenousPoint3D.x ) + ( m_values[ Jz ] * homogenousPoint3D.y ) + ( m_values[ Kz ] * homogenousPoint3D.z ) + ( m_values[ Tz ] * 1.f );
	float w = ( m_values[ Iw ] * homogenousPoint3D.x ) + ( m_values[ Jw ] * homogenousPoint3D.y ) + ( m_values[ Kw ] * homogenousPoint3D.z ) + ( m_values[ Tw ] * 1.f );

	return Vec4( x, y, z, w );
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::TransformHomogeneous3D( Vec4 const& homogenousPoint3D ) const
{
	float x = ( m_values[ Ix ] * homogenousPoint3D.x ) + ( m_values[ Jx ] * homogenousPoint3D.y ) + ( m_values[ Kx ] * homogenousPoint3D.z ) + ( m_values[ Tx ] * homogenousPoint3D.w );
	float y = ( m_values[ Iy ] * homogenousPoint3D.x ) + ( m_values[ Jy ] * homogenousPoint3D.y ) + ( m_values[ Ky ] * homogenousPoint3D.z ) + ( m_values[ Ty ] * homogenousPoint3D.w );
	float z = ( m_values[ Iz ] * homogenousPoint3D.x ) + ( m_values[ Jz ] * homogenousPoint3D.y ) + ( m_values[ Kz ] * homogenousPoint3D.z ) + ( m_values[ Tz ] * homogenousPoint3D.w );
	float w = ( m_values[ Iw ] * homogenousPoint3D.x ) + ( m_values[ Jw ] * homogenousPoint3D.y ) + ( m_values[ Kw ] * homogenousPoint3D.z ) + ( m_values[ Tw ] * homogenousPoint3D.w );

	return Vec4( x, y, z, w );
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
void const Mat44::GetAsFloatArray( float* floatArray )
{
	for( int i = 0; i < 16; i++ )
	{
		floatArray[ i ] = m_values[ i ];
	}
}

//-----------------------------------------------------------------------------------------------
void const Mat44::GetIJKVectors( Vec3& out_iBasis, Vec3& out_jBasis, Vec3& out_kBasis )
{
	out_iBasis = GetIBasis3D();
	out_jBasis = GetJBasis3D();
	out_kBasis = GetKBasis3D();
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
EulerAngles const Mat44::GetEulerAngles() const
{
	float yaw = Atan2Degrees( m_values[ Iy ], m_values[ Ix ] );
	float pitch = Atan2Degrees( -m_values[ Iz ], sqrtf( m_values[ Ix ] * m_values[ Ix ] + m_values[ Iy ] * m_values[ Iy ] ) );
	float roll = Atan2Degrees( m_values[ Jz ], m_values[ Kz ] );

	return EulerAngles( yaw, pitch, roll );
}

//-----------------------------------------------------------------------------------------------
Quaternion const Mat44::GetQuaternion() const
{
	float trace = m_values[ Ix ] + m_values[ Jy ] + m_values[ Kz ];
	float x, y, z, w;

	if( trace > 0.f ) // Calculate w first
	{
		w = sqrtf( trace + 1.f ) * 0.5f;
		x = ( m_values[ Jz ] - m_values[ Ky ] ) / ( 4.f * w );
		y = ( m_values[ Kx ] - m_values[ Iz ] ) / ( 4.f * w );
		z = ( m_values[ Iy ] - m_values[ Jx ] ) / ( 4.f * w );
	}
	else if( m_values[ Ix ] > m_values[ Jy ] && m_values[ Ix ] > m_values[ Kz ] ) // Calculate x first
	{
		x = sqrtf( m_values[ Ix ] - m_values[ Jy ] - m_values[ Kz ] + 1.f ) * 0.5f;
		y = ( m_values[ Iy ] + m_values[ Jx ] ) / ( 4.f * x );
		z = ( m_values[ Kx ] + m_values[ Iz ] )	/ ( 4.f * x );
		w = ( m_values[ Jz ] - m_values[ Ky ] )	/ ( 4.f * x );
	}
	else if( m_values[ Jy ] > m_values[ Kz ] ) // Calculate y first
	{
		y = sqrtf( -m_values[ Ix ] + m_values[ Jy ] - m_values[ Kz ] + 1.f ) * 0.5f;
		x = ( m_values[ Iy ] + m_values[ Jx ] ) / ( 4.f * y );
		z = ( m_values[ Jz ] + m_values[ Ky ] )	/ ( 4.f * y );
		w = ( m_values[ Kx ] - m_values[ Iz ] )	/ ( 4.f * y );
	}
	else // Calculate z first
	{
		z = sqrtf( -m_values[ Ix ] - m_values[ Jy ] + m_values[ Kz ] + 1.f ) * 0.5f;
		x = ( m_values[ Kx ] + m_values[ Iz ] ) / ( 4.f * z );
		y = ( m_values[ Jz ] + m_values[ Ky ] ) / ( 4.f * z );
		w = ( m_values[ Iy ] - m_values[ Jx ] ) / ( 4.f * z );
	}

	return Quaternion( x, y, z, w );
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetScale() const 
{
	Vec3 iBasis = GetIBasis3D();
	Vec3 jBasis = GetJBasis3D();
	Vec3 kBasis = GetKBasis3D();

	float xScale = iBasis.GetLength();
	float yScale = jBasis.GetLength();
	float zScale = kBasis.GetLength();

	return Vec3( xScale, yScale, zScale );
}

//-----------------------------------------------------------------------------------------------
float const Mat44::GetUniformScale() const // assumes the matrix is of uniform scale
{
	Vec3 iBasis = GetIBasis3D();
	float scale = iBasis.GetLength();

	return scale;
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
Mat44 const Mat44::GetInverse() const
{
	Mat44 inverse;
	Mat44 output;
	
	inverse.m_values[ Ix ] = m_values[ Jy ] * m_values[ Kz ] * m_values[ Tw ] -
							m_values[ Jy ] * m_values[ Kw ] * m_values[ Tz ] -
							m_values[ Ky ] * m_values[ Jz ] * m_values[ Tw ] +
							m_values[ Ky ] * m_values[ Jw ] * m_values[ Tz ] +
							m_values[ Ty ] * m_values[ Jz ] * m_values[ Kw ] -
							m_values[ Ty ] * m_values[ Jw ] * m_values[ Kz ];

	inverse.m_values[ Jx ] = -m_values[ Jx ] * m_values[ Kz ] * m_values[ Tw ] +
							m_values[ Jx ] * m_values[ Kw ] * m_values[ Tz ] +
							m_values[ Kx ] * m_values[ Jz ] * m_values[ Tw ] -
							m_values[ Kx ] * m_values[ Jw ] * m_values[ Tz ] -
							m_values[ Tx ] * m_values[ Jz ] * m_values[ Kw ] +
							m_values[ Tx ] * m_values[ Jw ] * m_values[ Kz ];

	inverse.m_values[ Kx ] = m_values[ Jx ] * m_values[ Ky ] * m_values[ Tw ] -
							m_values[ Jx ] * m_values[ Kw ] * m_values[ Ty ] -
							m_values[ Kx ] * m_values[ Jy ] * m_values[ Tw ] +
							m_values[ Kx ] * m_values[ Jw ] * m_values[ Ty ] +
							m_values[ Tx ] * m_values[ Jy ] * m_values[ Kw ] -
							m_values[ Tx ] * m_values[ Jw ] * m_values[ Ky ];

	inverse.m_values[ Tx ] = -m_values[ Jx ] * m_values[ Ky ] * m_values[ Tz ] +
							m_values[ Jx ] * m_values[ Kz ] * m_values[ Ty ] +
							m_values[ Kx ] * m_values[ Jy ] * m_values[ Tz ] -
							m_values[ Kx ] * m_values[ Jz ] * m_values[ Ty ] -
							m_values[ Tx ] * m_values[ Jy ] * m_values[ Kz ] +
							m_values[ Tx ] * m_values[ Jz ] * m_values[ Ky ];

	inverse.m_values[ Iy ] = -m_values[ Iy ] * m_values[ Kz ] * m_values[ Tw ] +
							m_values[ Iy ] * m_values[ Kw ] * m_values[ Tz ] +
							m_values[ Ky ] * m_values[ Iz ] * m_values[ Tw ] -
							m_values[ Ky ] * m_values[ Iw ] * m_values[ Tz ] -
							m_values[ Ty ] * m_values[ Iz ] * m_values[ Kw ] +
							m_values[ Ty ] * m_values[ Iw ] * m_values[ Kz ];

	inverse.m_values[ Jy ] = m_values[ Ix ] * m_values[ Kz ] * m_values[ Tw ] -
							m_values[ Ix ] * m_values[ Kw ] * m_values[ Tz ] -
							m_values[ Kx ] * m_values[ Iz ] * m_values[ Tw ] +
							m_values[ Kx ] * m_values[ Iw ] * m_values[ Tz ] +
							m_values[ Tx ] * m_values[ Iz ] * m_values[ Kw ] -
							m_values[ Tx ] * m_values[ Iw ] * m_values[ Kz ];

	inverse.m_values[ Ky ] = -m_values[ Ix ] * m_values[ Ky ] * m_values[ Tw ] +
							m_values[ Ix ] * m_values[ Kw ] * m_values[ Ty ] +
							m_values[ Kx ] * m_values[ Iy ] * m_values[ Tw ] -
							m_values[ Kx ] * m_values[ Iw ] * m_values[ Ty ] -
							m_values[ Tx ] * m_values[ Iy ] * m_values[ Kw ] +
							m_values[ Tx ] * m_values[ Iw ] * m_values[ Ky ];

	inverse.m_values[ Ty ] = m_values[ Ix ] * m_values[ Ky ] * m_values[ Tz ] -
							m_values[ Ix ] * m_values[ Kz ] * m_values[ Ty ] -
							m_values[ Kx ] * m_values[ Iy ] * m_values[ Tz ] +
							m_values[ Kx ] * m_values[ Iz ] * m_values[ Ty ] +
							m_values[ Tx ] * m_values[ Iy ] * m_values[ Kz ] -
							m_values[ Tx ] * m_values[ Iz ] * m_values[ Ky ];

	inverse.m_values[ Iz ] = m_values[ Iy ] * m_values[ Jz ] * m_values[ Tw ] -
							m_values[ Iy ] * m_values[ Jw ] * m_values[ Tz ] -
							m_values[ Jy ] * m_values[ Iz ] * m_values[ Tw ] +
							m_values[ Jy ] * m_values[ Iw ] * m_values[ Tz ] +
							m_values[ Ty ] * m_values[ Iz ] * m_values[ Jw ] -
							m_values[ Ty ] * m_values[ Iw ] * m_values[ Jz ];

	inverse.m_values[ Jz ] = -m_values[ Ix ] * m_values[ Jz ] * m_values[ Tw ] +
							m_values[ Ix ] * m_values[ Jw ] * m_values[ Tz ] +
							m_values[ Jx ] * m_values[ Iz ] * m_values[ Tw ] -
							m_values[ Jx ] * m_values[ Iw ] * m_values[ Tz ] -
							m_values[ Tx ] * m_values[ Iz ] * m_values[ Jw ] +
							m_values[ Tx ] * m_values[ Iw ] * m_values[ Jz ];

	inverse.m_values[ Kz ] = m_values[ Ix ] * m_values[ Jy ] * m_values[ Tw ] -
							m_values[ Ix ] * m_values[ Jw ] * m_values[ Ty ] -
							m_values[ Jx ] * m_values[ Iy ] * m_values[ Tw ] +
							m_values[ Jx ] * m_values[ Iw ] * m_values[ Ty ] +
							m_values[ Tx ] * m_values[ Iy ] * m_values[ Jw ] -
							m_values[ Tx ] * m_values[ Iw ] * m_values[ Jy ];

	inverse.m_values[ Tz ] = -m_values[ Ix ] * m_values[ Jy ] * m_values[ Tz ] +
							m_values[ Ix ] * m_values[ Jz ] * m_values[ Ty ] +
							m_values[ Jx ] * m_values[ Iy ] * m_values[ Tz ] -
							m_values[ Jx ] * m_values[ Iz ] * m_values[ Ty ] -
							m_values[ Tx ] * m_values[ Iy ] * m_values[ Jz ] +
							m_values[ Tx ] * m_values[ Iz ] * m_values[ Jy ];

	inverse.m_values[ Iw ] = -m_values[ Iy ] * m_values[ Jz ] * m_values[ Kw ] +
							m_values[ Iy ] * m_values[ Jw ] * m_values[ Kz ] +
							m_values[ Jy ] * m_values[ Iz ] * m_values[ Kw ] -
							m_values[ Jy ] * m_values[ Iw ] * m_values[ Kz ] -
							m_values[ Ky ] * m_values[ Iz ] * m_values[ Jw ] +
							m_values[ Ky ] * m_values[ Iw ] * m_values[ Jz ];

	inverse.m_values[ Jw ] = m_values[ Ix ] * m_values[ Jz ] * m_values[ Kw ] -
							m_values[ Ix ] * m_values[ Jw ] * m_values[ Kz ] -
							m_values[ Jx ] * m_values[ Iz ] * m_values[ Kw ] +
							m_values[ Jx ] * m_values[ Iw ] * m_values[ Kz ] +
							m_values[ Kx ] * m_values[ Iz ] * m_values[ Jw ] -
							m_values[ Kx ] * m_values[ Iw ] * m_values[ Jz ];

	inverse.m_values[ Kw ] = -m_values[ Ix ] * m_values[ Jy ] * m_values[ Kw ] +
							m_values[ Ix ] * m_values[ Jw ] * m_values[ Ky ] +
							m_values[ Jx ] * m_values[ Iy ] * m_values[ Kw ] -
							m_values[ Jx ] * m_values[ Iw ] * m_values[ Ky ] -
							m_values[ Kx ] * m_values[ Iy ] * m_values[ Jw ] +
							m_values[ Kx ] * m_values[ Iw ] * m_values[ Jy ];

	inverse.m_values[ Tw ] = m_values[ Ix ] * m_values[ Jy ] * m_values[ Kz ] -
							m_values[ Ix ] * m_values[ Jz ] * m_values[ Ky ] -
							m_values[ Jx ] * m_values[ Iy ] * m_values[ Kz ] +
							m_values[ Jx ] * m_values[ Iz ] * m_values[ Ky ] +
							m_values[ Kx ] * m_values[ Iy ] * m_values[ Jz ] -
							m_values[ Kx ] * m_values[ Iz ] * m_values[ Jy ];

	float deter = ( m_values[ Ix ] * inverse.m_values[ Ix ] ) + ( m_values[ Iy ] * inverse.m_values[ Jx ] ) +
					( m_values[ Iz ] * inverse.m_values[ Kx ] ) + ( m_values[ Iw ] * inverse.m_values[ Tx ] );
	
	if( fabsf( deter ) < 0.000001f )
	{
		return Mat44();
	}

	deter = 1.f / deter;

	for( int i = 0; i < 16; i++ )
	{
		output.m_values[ i ] = inverse.m_values[ i ] * deter;
	}

	return output;

}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::GetOrthonormalInverse() const
{
	Mat44 inverse;

	inverse.m_values[ Ix ] = m_values[ Ix ];
	inverse.m_values[ Iy ] = m_values[ Jx ];
	inverse.m_values[ Iz ] = m_values[ Kx ];

	inverse.m_values[ Jx ] = m_values[ Iy ];
	inverse.m_values[ Jy ] = m_values[ Jy ];
	inverse.m_values[ Jz ] = m_values[ Ky ];

	inverse.m_values[ Kx ] = m_values[ Iz ];
	inverse.m_values[ Ky ] = m_values[ Jz ];
	inverse.m_values[ Kz ] = m_values[ Kz ];

	Vec3 translation = GetTranslation3D();

	inverse.m_values[ Tx ] = -DotProduct3D( Vec3( inverse.m_values[ Ix ], inverse.m_values[ Jx ], inverse.m_values[ Kx ] ), translation);
	inverse.m_values[ Ty ] = -DotProduct3D( Vec3( inverse.m_values[ Iy ], inverse.m_values[ Jy ], inverse.m_values[ Ky ] ), translation );
	inverse.m_values[ Tz ] = -DotProduct3D( Vec3( inverse.m_values[ Iz ], inverse.m_values[ Jz ], inverse.m_values[ Kz ] ), translation );

	inverse.m_values[ Iw ] = 0.f;
	inverse.m_values[ Jw ] = 0.f;
	inverse.m_values[ Kw ] = 0.f;
	inverse.m_values[ Tw ] = 1.f;

	return inverse;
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
void Mat44::Transpose()
{
	Mat44 matrixCopy = *this;

	m_values[ Iy ] = matrixCopy.m_values[ Jx ];
	m_values[ Iz ] = matrixCopy.m_values[ Kx ];
	m_values[ Iw ] = matrixCopy.m_values[ Tx ];

	m_values[ Jx ] = matrixCopy.m_values[ Iy ];
	m_values[ Jz ] = matrixCopy.m_values[ Ky ];
	m_values[ Jw ] = matrixCopy.m_values[ Ty ];

	m_values[ Kx ] = matrixCopy.m_values[ Iz ];
	m_values[ Ky ] = matrixCopy.m_values[ Jz ];
	m_values[ Kw ] = matrixCopy.m_values[ Tz ];

	m_values[ Tx ] = matrixCopy.m_values[ Iw ];
	m_values[ Ty ] = matrixCopy.m_values[ Jw ];
	m_values[ Tz ] = matrixCopy.m_values[ Kw ];
}

//-----------------------------------------------------------------------------------------------
void Mat44::Orthonormalize_XFwd_YLeft_ZUp()
{
	// Normalize I Basis
	Vec3 iBasisNormal = GetIBasis3D().GetNormalized();

	// Normalize K Basis
	Vec3 kBasis = GetKBasis3D();
	Vec3 Ki = iBasisNormal * DotProduct3D( kBasis, iBasisNormal );
	kBasis -= Ki;
	Vec3 kBasisNormal = kBasis.GetNormalized();

	// Normalize J Basis
	Vec3 jBasis = GetJBasis3D();
	Vec3 Ji = iBasisNormal * DotProduct3D( jBasis, iBasisNormal );
	jBasis -= Ji;
	Vec3 Jk = kBasisNormal * DotProduct3D( jBasis, kBasisNormal );
	jBasis -= Jk;
	Vec3 jBasisNormal = jBasis.GetNormalized();

	SetIJK3D( iBasisNormal, jBasisNormal, kBasisNormal );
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
	Mat44 temp = Mat44( m_values );

	m_values[ Ix ] = ( temp.m_values[ Ix ] * CosDegrees( degreesRotationAboutZ ) ) + ( temp.m_values[ Jx ] * SinDegrees( degreesRotationAboutZ ) );
	m_values[ Iz ] = ( temp.m_values[ Iz ] * CosDegrees( degreesRotationAboutZ ) ) + ( temp.m_values[ Jz ] * SinDegrees( degreesRotationAboutZ ) );
	m_values[ Iw ] = ( temp.m_values[ Iw ] * CosDegrees( degreesRotationAboutZ ) ) + ( temp.m_values[ Jw ] * SinDegrees( degreesRotationAboutZ ) );
	m_values[ Iy ] = ( temp.m_values[ Iy ] * CosDegrees( degreesRotationAboutZ ) ) + ( temp.m_values[ Jy ] * SinDegrees( degreesRotationAboutZ ) );

	m_values[ Jx ] = ( temp.m_values[ Ix ] * -SinDegrees( degreesRotationAboutZ ) ) + ( temp.m_values[ Jx ] * CosDegrees( degreesRotationAboutZ ) );
	m_values[ Jy ] = ( temp.m_values[ Iy ] * -SinDegrees( degreesRotationAboutZ ) ) + ( temp.m_values[ Jy ] * CosDegrees( degreesRotationAboutZ ) );
	m_values[ Jz ] = ( temp.m_values[ Iz ] * -SinDegrees( degreesRotationAboutZ ) ) + ( temp.m_values[ Jz ] * CosDegrees( degreesRotationAboutZ ) );
	m_values[ Jw ] = ( temp.m_values[ Iw ] * -SinDegrees( degreesRotationAboutZ ) ) + ( temp.m_values[ Jw ] * CosDegrees( degreesRotationAboutZ ) );
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendYRotation( float degreesRotationAboutY )
{
	Mat44 temp = Mat44( m_values );

	m_values[ Ix ] = ( temp.m_values[ Ix ] * CosDegrees( degreesRotationAboutY ) ) + ( temp.m_values[ Kx ] * -SinDegrees( degreesRotationAboutY ) );
	m_values[ Iy ] = ( temp.m_values[ Iy ] * CosDegrees( degreesRotationAboutY ) ) + ( temp.m_values[ Ky ] * -SinDegrees( degreesRotationAboutY ) );
	m_values[ Iz ] = ( temp.m_values[ Iz ] * CosDegrees( degreesRotationAboutY ) ) + ( temp.m_values[ Kz ] * -SinDegrees( degreesRotationAboutY ) );
	m_values[ Iw ] = ( temp.m_values[ Iw ] * CosDegrees( degreesRotationAboutY ) ) + ( temp.m_values[ Kw ] * -SinDegrees( degreesRotationAboutY ) );

	m_values[ Kx ] = ( temp.m_values[ Ix ] * SinDegrees( degreesRotationAboutY ) ) + ( temp.m_values[ Kx ] * CosDegrees( degreesRotationAboutY ) );
	m_values[ Ky ] = ( temp.m_values[ Iy ] * SinDegrees( degreesRotationAboutY ) ) + ( temp.m_values[ Ky ] * CosDegrees( degreesRotationAboutY ) );
	m_values[ Kz ] = ( temp.m_values[ Iz ] * SinDegrees( degreesRotationAboutY ) ) + ( temp.m_values[ Kz ] * CosDegrees( degreesRotationAboutY ) );
	m_values[ Kw ] = ( temp.m_values[ Iw ] * SinDegrees( degreesRotationAboutY ) ) + ( temp.m_values[ Kw ] * CosDegrees( degreesRotationAboutY ) );
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendXRotation( float degreesRotationAboutX )
{
	Mat44 temp = Mat44( m_values );

	m_values[ Jx ] = ( temp.m_values[ Jx ] * CosDegrees( degreesRotationAboutX ) ) + ( temp.m_values[ Kx ] * SinDegrees( degreesRotationAboutX ) );
	m_values[ Jy ] = ( temp.m_values[ Jy ] * CosDegrees( degreesRotationAboutX ) ) + ( temp.m_values[ Ky ] * SinDegrees( degreesRotationAboutX ) );
	m_values[ Jz ] = ( temp.m_values[ Jz ] * CosDegrees( degreesRotationAboutX ) ) + ( temp.m_values[ Kz ] * SinDegrees( degreesRotationAboutX ) );
	m_values[ Jw ] = ( temp.m_values[ Jw ] * CosDegrees( degreesRotationAboutX ) ) + ( temp.m_values[ Kw ] * SinDegrees( degreesRotationAboutX ) );

	m_values[ Kx ] = ( temp.m_values[ Jx ] * -SinDegrees( degreesRotationAboutX ) ) + ( temp.m_values[ Kx ] * CosDegrees( degreesRotationAboutX ) );
	m_values[ Ky ] = ( temp.m_values[ Jy ] * -SinDegrees( degreesRotationAboutX ) ) + ( temp.m_values[ Ky ] * CosDegrees( degreesRotationAboutX ) );
	m_values[ Kz ] = ( temp.m_values[ Jz ] * -SinDegrees( degreesRotationAboutX ) ) + ( temp.m_values[ Kz ] * CosDegrees( degreesRotationAboutX ) );
	m_values[ Kw ] = ( temp.m_values[ Jw ] * -SinDegrees( degreesRotationAboutX ) ) + ( temp.m_values[ Kw ] * CosDegrees( degreesRotationAboutX ) );
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendRotation( EulerAngles const& rotationDegrees )
{
	AppendXRotation( rotationDegrees.m_rollDegrees );
	AppendYRotation( rotationDegrees.m_pitchDegrees );
	AppendZRotation( rotationDegrees.m_yawDegrees );
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendRotation( Quaternion const& quaternion )
{
	Mat44 rotationMatrix = quaternion.GetAsMatrix_IFwd_JLeft_KUp();
	Append( rotationMatrix );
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
	Mat44 temp = Mat44( m_values );

	m_values[ Tx ] = ( temp.m_values[ Ix ] * translationXYZ.x ) + ( temp.m_values[ Jx ] * translationXYZ.y ) + ( temp.m_values[ Kx ] * translationXYZ.z ) + temp.m_values[ Tx ];
	m_values[ Ty ] = ( temp.m_values[ Iy ] * translationXYZ.x ) + ( temp.m_values[ Jy ] * translationXYZ.y ) + ( temp.m_values[ Ky ] * translationXYZ.z ) + temp.m_values[ Ty ];
	m_values[ Tz ] = ( temp.m_values[ Iz ] * translationXYZ.x ) + ( temp.m_values[ Jz ] * translationXYZ.y ) + ( temp.m_values[ Kz ] * translationXYZ.z ) + temp.m_values[ Tz ];
	m_values[ Tw ] = ( temp.m_values[ Iw ] * translationXYZ.x ) + ( temp.m_values[ Jw ] * translationXYZ.y ) + ( temp.m_values[ Kw ] * translationXYZ.z ) + temp.m_values[ Tw ];
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleUniform2D( float uniformScaleXY )
{
	Mat44 temp = Mat44( m_values );

	m_values[ Ix ] = temp.m_values[ Ix ] * uniformScaleXY;
	m_values[ Iy ] = temp.m_values[ Iy ] * uniformScaleXY;
	m_values[ Iz ] = temp.m_values[ Iz ] * uniformScaleXY;
	m_values[ Iw ] = temp.m_values[ Iw ] * uniformScaleXY;

	m_values[ Jx ] = temp.m_values[ Jx ] * uniformScaleXY;
	m_values[ Jy ] = temp.m_values[ Jy ] * uniformScaleXY;
	m_values[ Jz ] = temp.m_values[ Jz ] * uniformScaleXY;
	m_values[ Jw ] = temp.m_values[ Jw ] * uniformScaleXY;
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleUniform3D( float uniformScaleXYZ )
{
	Mat44 temp = Mat44( m_values );

	m_values[ Ix ] = temp.m_values[ Ix ] * uniformScaleXYZ;
	m_values[ Iy ] = temp.m_values[ Iy ] * uniformScaleXYZ;
	m_values[ Iz ] = temp.m_values[ Iz ] * uniformScaleXYZ;
	m_values[ Iw ] = temp.m_values[ Iw ] * uniformScaleXYZ;

	m_values[ Jx ] = temp.m_values[ Jx ] * uniformScaleXYZ;
	m_values[ Jy ] = temp.m_values[ Jy ] * uniformScaleXYZ;
	m_values[ Jz ] = temp.m_values[ Jz ] * uniformScaleXYZ;
	m_values[ Jw ] = temp.m_values[ Jw ] * uniformScaleXYZ;

	m_values[ Kx ] = temp.m_values[ Kx ] * uniformScaleXYZ;
	m_values[ Ky ] = temp.m_values[ Ky ] * uniformScaleXYZ;
	m_values[ Kz ] = temp.m_values[ Kz ] * uniformScaleXYZ;
	m_values[ Kw ] = temp.m_values[ Kw ] * uniformScaleXYZ;
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleNonUniform2D( Vec2 const& nonUniformScaleXY )
{
	Mat44 temp = Mat44( m_values );

	m_values[ Ix ] = temp.m_values[ Ix ] * nonUniformScaleXY.x;
	m_values[ Iy ] = temp.m_values[ Iy ] * nonUniformScaleXY.x;
	m_values[ Iz ] = temp.m_values[ Iz ] * nonUniformScaleXY.x;
	m_values[ Iw ] = temp.m_values[ Iw ] * nonUniformScaleXY.x;

	m_values[ Jx ] = temp.m_values[ Jx ] * nonUniformScaleXY.y;
	m_values[ Jy ] = temp.m_values[ Jy ] * nonUniformScaleXY.y;
	m_values[ Jz ] = temp.m_values[ Jz ] * nonUniformScaleXY.y;
	m_values[ Jw ] = temp.m_values[ Jw ] * nonUniformScaleXY.y;
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleNonUniform3D( Vec3 const& nonUniformScaleXYZ )
{
	Mat44 temp = Mat44( m_values );

	m_values[ Ix ] = temp.m_values[ Ix ] * nonUniformScaleXYZ.x;
	m_values[ Iy ] = temp.m_values[ Iy ] * nonUniformScaleXYZ.x;
	m_values[ Iz ] = temp.m_values[ Iz ] * nonUniformScaleXYZ.x;
	m_values[ Iw ] = temp.m_values[ Iw ] * nonUniformScaleXYZ.x;

	m_values[ Jx ] = temp.m_values[ Jx ] * nonUniformScaleXYZ.y;
	m_values[ Jy ] = temp.m_values[ Jy ] * nonUniformScaleXYZ.y;
	m_values[ Jz ] = temp.m_values[ Jz ] * nonUniformScaleXYZ.y;
	m_values[ Jw ] = temp.m_values[ Jw ] * nonUniformScaleXYZ.y;

	m_values[ Kx ] = temp.m_values[ Kx ] * nonUniformScaleXYZ.z;
	m_values[ Ky ] = temp.m_values[ Ky ] * nonUniformScaleXYZ.z;
	m_values[ Kz ] = temp.m_values[ Kz ] * nonUniformScaleXYZ.z;
	m_values[ Kw ] = temp.m_values[ Kw ] * nonUniformScaleXYZ.z;
}

Mat44 const Mat44::operator*( Mat44 const& matToMultiply ) const
{
	Mat44 result;

	// Column 0
	result.m_values[ Ix ] = m_values[ Ix ] * matToMultiply.m_values[ Ix ] + m_values[ Jx ] * matToMultiply.m_values[ Iy ] + m_values[ Kx ] * matToMultiply.m_values[ Iz ] + m_values[ Tx ] * matToMultiply.m_values[ Iw ];
	result.m_values[ Iy ] = m_values[ Iy ] * matToMultiply.m_values[ Ix ] + m_values[ Jy ] * matToMultiply.m_values[ Iy ] + m_values[ Ky ] * matToMultiply.m_values[ Iz ] + m_values[ Ty ] * matToMultiply.m_values[ Iw ];
	result.m_values[ Iz ] = m_values[ Iz ] * matToMultiply.m_values[ Ix ] + m_values[ Jz ] * matToMultiply.m_values[ Iy ] + m_values[ Kz ] * matToMultiply.m_values[ Iz ] + m_values[ Tz ] * matToMultiply.m_values[ Iw ];
	result.m_values[ Iw ] = m_values[ Iw ] * matToMultiply.m_values[ Ix ] + m_values[ Jw ] * matToMultiply.m_values[ Iy ] + m_values[ Kw ] * matToMultiply.m_values[ Iz ] + m_values[ Tw ] * matToMultiply.m_values[ Iw ];

	// Column 1
	result.m_values[ Jx ] = m_values[ Ix ] * matToMultiply.m_values[ Jx ] + m_values[ Jx ] * matToMultiply.m_values[ Jy ] + m_values[ Kx ] * matToMultiply.m_values[ Jz ] + m_values[ Tx ] * matToMultiply.m_values[ Jw ];
	result.m_values[ Jy ] = m_values[ Iy ] * matToMultiply.m_values[ Jx ] + m_values[ Jy ] * matToMultiply.m_values[ Jy ] + m_values[ Ky ] * matToMultiply.m_values[ Jz ] + m_values[ Ty ] * matToMultiply.m_values[ Jw ];
	result.m_values[ Jz ] = m_values[ Iz ] * matToMultiply.m_values[ Jx ] + m_values[ Jz ] * matToMultiply.m_values[ Jy ] + m_values[ Kz ] * matToMultiply.m_values[ Jz ] + m_values[ Tz ] * matToMultiply.m_values[ Jw ];
	result.m_values[ Jw ] = m_values[ Iw ] * matToMultiply.m_values[ Jx ] + m_values[ Jw ] * matToMultiply.m_values[ Jy ] + m_values[ Kw ] * matToMultiply.m_values[ Jz ] + m_values[ Tw ] * matToMultiply.m_values[ Jw ];

	// Column 2
	result.m_values[ Kx ] = m_values[ Ix ] * matToMultiply.m_values[ Kx ] + m_values[ Jx ] * matToMultiply.m_values[ Ky ] + m_values[ Kx ] * matToMultiply.m_values[ Kz ] + m_values[ Tx ] * matToMultiply.m_values[ Kw ];
	result.m_values[ Ky ] = m_values[ Iy ] * matToMultiply.m_values[ Kx ] + m_values[ Jy ] * matToMultiply.m_values[ Ky ] + m_values[ Ky ] * matToMultiply.m_values[ Kz ] + m_values[ Ty ] * matToMultiply.m_values[ Kw ];
	result.m_values[ Kz ] = m_values[ Iz ] * matToMultiply.m_values[ Kx ] + m_values[ Jz ] * matToMultiply.m_values[ Ky ] + m_values[ Kz ] * matToMultiply.m_values[ Kz ] + m_values[ Tz ] * matToMultiply.m_values[ Kw ];
	result.m_values[ Kw ] = m_values[ Iw ] * matToMultiply.m_values[ Kx ] + m_values[ Jw ] * matToMultiply.m_values[ Ky ] + m_values[ Kw ] * matToMultiply.m_values[ Kz ] + m_values[ Tw ] * matToMultiply.m_values[ Kw ];

	// Column 3 (translation column)
	result.m_values[ Tx ] = m_values[ Ix ] * matToMultiply.m_values[ Tx ] + m_values[ Jx ] * matToMultiply.m_values[ Ty ] + m_values[ Kx ] * matToMultiply.m_values[ Tz ] + m_values[ Tx ] * matToMultiply.m_values[ Tw ];
	result.m_values[ Ty ] = m_values[ Iy ] * matToMultiply.m_values[ Tx ] + m_values[ Jy ] * matToMultiply.m_values[ Ty ] + m_values[ Ky ] * matToMultiply.m_values[ Tz ] + m_values[ Ty ] * matToMultiply.m_values[ Tw ];
	result.m_values[ Tz ] = m_values[ Iz ] * matToMultiply.m_values[ Tx ] + m_values[ Jz ] * matToMultiply.m_values[ Ty ] + m_values[ Kz ] * matToMultiply.m_values[ Tz ] + m_values[ Tz ] * matToMultiply.m_values[ Tw ];
	result.m_values[ Tw ] = m_values[ Iw ] * matToMultiply.m_values[ Tx ] + m_values[ Jw ] * matToMultiply.m_values[ Ty ] + m_values[ Kw ] * matToMultiply.m_values[ Tz ] + m_values[ Tw ] * matToMultiply.m_values[ Tw ];

	return result;
}

//-----------------------------------------------------------------------------------------------
bool Mat44::operator==( Mat44 const& compare ) const
{
	return ( m_values[ 0 ] == compare.m_values[ 0 ] && m_values[ 1 ] == compare.m_values[ 1 ] && m_values[ 2 ] == compare.m_values[ 2 ] && m_values[ 3 ] == compare.m_values[ 3 ] &&
		m_values[ 4 ] == compare.m_values[ 4 ] && m_values[ 5 ] == compare.m_values[ 5 ] && m_values[ 6 ] == compare.m_values[ 6 ] && m_values[ 7 ] == compare.m_values[ 7 ] &&
		m_values[ 8 ] == compare.m_values[ 8 ] && m_values[ 9 ] == compare.m_values[ 9 ] && m_values[ 10 ] == compare.m_values[ 10 ] && m_values[ 11 ] == compare.m_values[ 11 ] &&
		m_values[ 12 ] == compare.m_values[ 12 ] && m_values[ 13 ] == compare.m_values[ 13 ] && m_values[ 14 ] == compare.m_values[ 14 ] && m_values[ 15 ] == compare.m_values[ 15 ] );
}

//-----------------------------------------------------------------------------------------------
const Mat44 Mat44::DirectXCameraToRenderMatrix = Mat44(
	Vec4( 0.f, 0.f, 1.f, 0.f ),
	Vec4( -1.f, 0.f, 0.f, 0.f ),
	Vec4( 0.f, 1.f, 0.f, 0.f ),
	Vec4( 0.f, 0.f, 0.f, 1.f ) );