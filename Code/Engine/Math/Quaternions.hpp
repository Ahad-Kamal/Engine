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

	Vec3 GetForwardDir_IFwd_JLeft_KUp() const; // NEEDS IMPLEMENTING
	void GetAsVectors_IFwd_JLeft_KUp( Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis ) const; // NEEDS IMPLEMENTING
	Mat44 GetAsMatrix_IFwd_JLeft_KUp() const; // NEEDS IMPLEMENTING
	EulerAngles GetAsEulerAngle_IFwd_JLeft_KUp() const; // NEEDS IMPLEMENTING

	Quaternion const operator+( Quaternion const& quaternionToAdd );  // NEEDS IMPLEMENTING
	Quaternion const operator-( Quaternion const& quaternionToAdd );  // NEEDS IMPLEMENTING
	void operator+=( Quaternion const& quaternionToSubtract ); // NEEDS IMPLEMENTING
	void operator-=( Quaternion const& quaternionToSubtract ); // NEEDS IMPLEMENTING

	friend Quaternion const Interpolate( Quaternion const& from, Quaternion const& to, float lerpFraction ); // NEEDS IMPLEMENTING

public:
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;
	float w = 0.f;
};