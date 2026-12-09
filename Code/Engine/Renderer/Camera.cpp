#include "Engine/Renderer/Camera.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "../Core/Engine.hpp"


//-----------------------------------------------------------------------------------------------
Camera::Camera()
{
	m_orthoBottomLeft = Vec2( 0.f, 0.f );
	m_orthoTopRight = Vec2( 0.f, 0.f );
	m_orthoNear = 0.f;
	m_orthoFar = 0.f;
}

//-----------------------------------------------------------------------------------------------
Camera::~Camera()
{

}

//-----------------------------------------------------------------------------------------------
void Camera::SetOrthoView( Vec2 const& bottomLeft, Vec2 const& topRight, float zNear /*= 0.0f*/, float zFar /*= 1.0f */ )
{
	m_orthoBottomLeft = bottomLeft;
	m_orthoTopRight = topRight;
	m_orthoNear = zNear;
	m_orthoFar = zFar;

	m_mode = eMode_Orthographic;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPerspectiveView( float aspect, float fov, float zNear, float zFar )
{
	m_perspectiveAspect = aspect;
	m_perspectiveFOV = fov;
	m_perspectiveNear = zNear;
	m_perspectiveFar = zFar;

	m_mode = eMode_Perspective;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPositionAndOrientation( const Vec3& position, const EulerAngles& orientation )
{
	m_position = position;
	m_orientation = orientation;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetPosition( const Vec3& position )
{
	m_position = position;
}

//-----------------------------------------------------------------------------------------------
Vec3 Camera::GetPosition() const
{
	return m_position;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetOrientation( const EulerAngles& orientation )
{
	m_orientation = orientation;
}

//-----------------------------------------------------------------------------------------------
EulerAngles Camera::GetOrientation() const
{
	return m_orientation;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetCameraToWorldTransform() const
{
	Mat44 matrix;

	matrix.AppendTranslation3D( m_position );
	matrix.Append( m_orientation.GetAsMatrix_IFwd_JLeft_KUp() );

	return matrix;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetWorldToCameraTransform() const
{
	Mat44 matrix;

	matrix.AppendTranslation3D( m_position );
	matrix.Append( m_orientation.GetAsMatrix_IFwd_JLeft_KUp() );

	Mat44 inverseMatrix = matrix.GetOrthonormalInverse();

	return inverseMatrix;
}

//-----------------------------------------------------------------------------------------------
void Camera::SetCameraToRenderTransform( const Mat44& matrix )
{
	m_cameraToRenderTransform = matrix;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetCameraToRenderTransform() const
{
	return m_cameraToRenderTransform;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetRenderToClipTransform() const
{
	return GetProjectionMatrix();
}

//-----------------------------------------------------------------------------------------------
Vec2 Camera::GetOrthoBottomLeft() const
{
	return m_orthoBottomLeft;
}

//-----------------------------------------------------------------------------------------------
Vec2 Camera::GetOrthoTopRight() const
{
	return m_orthoTopRight;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetOrthoNear() const
{
	return m_orthoNear;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetOrthoFar() const
{
	return m_orthoFar;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetPerspectiveAspect() const
{
	return m_perspectiveAspect;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetPerspectiveFOV() const
{
	return m_perspectiveFOV;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetPerspectiveNear() const
{
	return m_perspectiveNear;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetPerspectiveFar() const
{
	return m_perspectiveFar;
}

//-----------------------------------------------------------------------------------------------
Vec2 Camera::GetCenter() const
{
	float centerX = ( m_orthoTopRight.x - m_orthoBottomLeft.x ) * 0.5f + m_orthoBottomLeft.x;
	float centerY = ( m_orthoTopRight.y - m_orthoBottomLeft.y ) * 0.5f + m_orthoBottomLeft.y;

	return Vec2( centerX, centerY );
}

//-----------------------------------------------------------------------------------------------
float Camera::GetWidth() const
{
	return m_orthoTopRight.x - m_orthoBottomLeft.x;
}

//-----------------------------------------------------------------------------------------------
float Camera::GetHeight() const
{
	return m_orthoTopRight.y - m_orthoBottomLeft.y;
}

//-----------------------------------------------------------------------------------------------
Vec2 Camera::GetOrthoTopLeftInViewportSpace( float screenSizeX, float screenSizeY )
{
	float xPos = RangeMap( m_orthoBottomLeft.x, 0.f, screenSizeX, 0.f, (float)g_engine->m_window->GetClientDimensions().x );
	float yPos = RangeMap( m_orthoTopRight.y, 0.f, screenSizeY, (float)g_engine->m_window->GetClientDimensions().y, 0.f );

	return Vec2( xPos, yPos );
}

//-----------------------------------------------------------------------------------------------
Vec2 Camera::GetTopLeftInViewportSpace( AABB2 const& cameraBounds, float screenSizeX, float screenSizeY )
{
	float xPos = RangeMap( cameraBounds.m_mins.x, 0.f, screenSizeX, 0.f, (float)g_engine->m_window->GetClientDimensions().x );
	float yPos = RangeMap( cameraBounds.m_maxs.y, 0.f, screenSizeY, (float)g_engine->m_window->GetClientDimensions().y, 0.f );

	return Vec2( xPos, yPos );
}

//-----------------------------------------------------------------------------------------------
float Camera::GetViewportWidthFromOrtho( float screenSizeY )
{
	return RangeMap( GetWidth(), 0.f, screenSizeY, 0.f, (float)g_engine->m_window->GetClientDimensions().x );
}

//-----------------------------------------------------------------------------------------------
float Camera::GetViewportWidth( AABB2 const& cameraBounds, float screenSizeX )
{
	return RangeMap( cameraBounds.m_maxs.x - cameraBounds.m_mins.x, 0.f, screenSizeX, 0.f, (float)g_engine->m_window->GetClientDimensions().x );
}

//-----------------------------------------------------------------------------------------------
float Camera::GetViewportHeightFromOrtho( float screenSizeY )
{
	return RangeMap( GetHeight(), 0.f, screenSizeY, 0.f, (float)g_engine->m_window->GetClientDimensions().y );
}

//-----------------------------------------------------------------------------------------------
float Camera::GetViewportHeight( AABB2 const& cameraBounds, float screenSizeY )
{
	return RangeMap( cameraBounds.m_maxs.y - cameraBounds.m_mins.y, 0.f, screenSizeY, 0.f, (float)g_engine->m_window->GetClientDimensions().y );
}

//-----------------------------------------------------------------------------------------------
AABB2 Camera::GetOrthographicBounds() const
{
	return AABB2( m_orthoBottomLeft, m_orthoTopRight );
}

//-----------------------------------------------------------------------------------------------
void Camera::Translate2D( Vec2 const& translation )
{
	m_orthoBottomLeft += translation;
	m_orthoTopRight += translation;
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetOrthoMatrix() const
{
	return Mat44::MakeOrthoProjection( m_orthoBottomLeft.x, m_orthoTopRight.x, m_orthoBottomLeft.y, m_orthoTopRight.y, m_orthoNear, m_orthoFar );
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetPerspectiveMatrix() const
{
	return Mat44::MakePerspectiveProjection( m_perspectiveFOV, m_perspectiveAspect, m_perspectiveNear, m_perspectiveFar );
}

//-----------------------------------------------------------------------------------------------
Mat44 Camera::GetProjectionMatrix() const
{
	if( m_mode == eMode_Perspective )
	{
		return GetPerspectiveMatrix();
	}
	else
	{
		return GetOrthoMatrix();
	}

}