#pragma once


//-----------------------------------------------------------------------------------------------
struct Vec3;
struct Mat44;
struct Quaternion;

//-----------------------------------------------------------------------------------------------
struct EulerAngles
{
public:
	EulerAngles() = default;
	EulerAngles( float yawDegrees, float pitchDegrees, float rollDegrees );
	explicit EulerAngles( Vec3 const& direction );
	explicit EulerAngles( Vec3 const& forward, Vec3 const& up );

	static EulerAngles const MakeEulerFromForward( Vec3 const& forward );
	static EulerAngles const MakeEulerFromForwardAndUp( Vec3 const& forward, Vec3 const& up );

	Vec3 GetForwardDir_IFwd_JLeft_KUp() const;
//	Vec3 GetForwardDir_IRight_JUp_KFwd() const;
	void GetAsVectors_IFwd_JLeft_KUp( Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis ) const;
//	Vec3 GetAsVectors_IRight_JUp_KFwd( Vec3& out_rightIBasis, Vec3& out_upJBasis, Vec3& out_forwardKBasis) const;
	Mat44 GetAsMatrix_IFwd_JLeft_KUp() const;
//	Mat44 GetAsMatrix_IRight_JUp_KFwd() const;
	Quaternion GetAsQuaternion_IFwd_JLeft_KUp() const;

	void GetAsFloats( float* floatArray ) const; // 0 = roll, 1 = pitch, 2 = yaw

	EulerAngles const operator+( EulerAngles const& anglesToAdd );
	void operator+=( EulerAngles const& anglesToAdd );
	EulerAngles const operator-( EulerAngles const& anglesToSubtract );
	void operator-=( EulerAngles const& anglesToSubtract );
	EulerAngles const operator*( float uniformScale ) const;

	friend EulerAngles const Interpolate( EulerAngles const& from, EulerAngles const& to, float lerpFraction );

public:
	float m_yawDegrees		= 0.f;
	float m_pitchDegrees	= 0.f;
	float m_rollDegrees		= 0.f;
};