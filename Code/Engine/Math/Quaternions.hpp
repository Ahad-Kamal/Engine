#pragma once


//-----------------------------------------------------------------------------------------------
struct Vec3;
struct Mat44;
struct EulerAngles;

//-----------------------------------------------------------------------------------------------
struct Quaternion
{
public:
	Quaternion() = default;
	Quaternion( float initialX, float initialY, float initialZ, float initialW );

	Vec3 GetForwardDir_IFwd_JLeft_KUp() const;
	void GetAsVectors_IFwd_JLeft_KUp( Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis ) const;
	Mat44 GetAsMatrix_IFwd_JLeft_KUp() const;
	EulerAngles GetAsEulerAngle_IFwd_JLeft_KUp() const;

public:
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;
	float w = 0.f;
};