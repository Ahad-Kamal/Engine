#include "Engine/Renderer/Camera.hpp"

Camera::Camera()
{
	m_orthoBottomLeft = Vec2( 0.f, 0.f );
	m_orthoTopRight = Vec2( 0.f, 0.f );
}

Camera::~Camera()
{

}

void Camera::Startup()
{

}

void Camera::Shutdown()
{

}

void Camera::BeginFrame()
{

}

void Camera::EndFrame()
{

}

void Camera::SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight)
{
	m_orthoBottomLeft = bottomLeft;
	m_orthoTopRight = topRight;
}

Vec2 Camera::GetOrthoBottomLeft() const
{
	return m_orthoBottomLeft;
}

Vec2 Camera::GetOrthoTopRight() const
{
	return m_orthoTopRight;
}
