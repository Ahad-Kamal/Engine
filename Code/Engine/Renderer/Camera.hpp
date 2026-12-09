#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/AABB2.hpp"


//-----------------------------------------------------------------------------------------------
class Camera
{
public:
	enum Mode
	{
		eMode_Orthographic,
		eMode_Perspective,
		eMode_Count
	};

	Camera();
	~Camera();

	void SetOrthoView( Vec2 const& bottomLeft, Vec2 const& topRight, float zNear = 0.0f, float zFar = 1.0f );
	void SetPerspectiveView( float aspect, float fov, float zNear, float zFar );

	void SetPositionAndOrientation( const Vec3& position, const EulerAngles& orientation );
	void SetPosition( const Vec3& position );
	Vec3 GetPosition() const;
	void SetOrientation( const EulerAngles& orientation );
	EulerAngles GetOrientation() const;

	Mat44 GetCameraToWorldTransform() const;
	Mat44 GetWorldToCameraTransform() const;

	void SetCameraToRenderTransform( const Mat44& matrix );
	Mat44 GetCameraToRenderTransform() const;

	Mat44 GetRenderToClipTransform() const;

	Vec2 GetOrthoBottomLeft() const;
	Vec2 GetOrthoTopRight() const;
	float GetOrthoNear() const;
	float GetOrthoFar() const;

	float GetPerspectiveAspect() const;
	float GetPerspectiveFOV() const;
	float GetPerspectiveNear() const;
	float GetPerspectiveFar() const;

	Vec2 GetCenter() const;
	float GetWidth() const;
	float GetHeight() const;

	Vec2 GetOrthoTopLeftInViewportSpace( float screenSizeX, float screenSizeY );
	static Vec2 GetTopLeftInViewportSpace( AABB2 const& cameraBounds, float screenSizeX, float screenSizeY );
	float GetViewportWidthFromOrtho( float screenSizeY );
	static float GetViewportWidth( AABB2 const& cameraBounds, float screenSizeX );
	float GetViewportHeightFromOrtho( float screenSizeY );
	static float GetViewportHeight( AABB2 const& cameraBounds, float screenSizeY );
	AABB2 GetOrthographicBounds() const;

	void Translate2D( Vec2 const& translation );

	Mat44 GetOrthoMatrix() const;
	Mat44 GetPerspectiveMatrix() const;
	Mat44 GetProjectionMatrix() const;

protected:
	Mode m_mode = eMode_Orthographic;

	Vec3 m_position;
	EulerAngles m_orientation;

	Vec2 m_orthoBottomLeft;
	Vec2 m_orthoTopRight;
	float m_orthoNear;
	float m_orthoFar;

	float m_perspectiveAspect;
	float m_perspectiveFOV;
	float m_perspectiveNear;
	float m_perspectiveFar;

	Mat44 m_cameraToRenderTransform;
};