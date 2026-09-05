#pragma once
#include <initializer_list>

namespace portia {
//>>>========================== |  MATH UTILITIES |
//=============================<<<<///

inline constexpr float PI = 3.1459456f;
inline constexpr float DegToRad = PI / 180;
inline constexpr float RadToDeg = 180 / PI;
inline constexpr float SQRT2 = 1.4142135f;
inline constexpr float EPSILON = 1e-6f;

constexpr float Radians(float deg) { return deg * DegToRad; }

constexpr float Degrees(float rad) { return rad * RadToDeg; }

template <typename T> constexpr T Clamp(T v, T min, T max) {
  return v < min ? min : (v > max ? max : v);
}

template <typename T> constexpr T Lerp(const T &a, const T &b, float t) {
  return a + (b - a) * t;
}

//====================== VECTOR 2 =======================//
struct pVector2 {
  float x, y;

  constexpr pVector2();
  constexpr explicit pVector2(float m);
  constexpr pVector2(float m_, float c_);
  constexpr pVector2(const pVector2 &otr) = default;

  constexpr pVector2 operator+(const pVector2 &otr) const;
  constexpr pVector2 operator-(const pVector2 &otr) const;
  constexpr pVector2 operator-() const;

  constexpr pVector2 &operator+=(const pVector2 &otr);
  constexpr pVector2 &operator-=(const pVector2 &otr);
  // component wise multi
  constexpr pVector2 &operator*=(const pVector2 &otr);

  constexpr pVector2 operator*(float scalar) const;
  constexpr pVector2 operator/(float scalar) const;
  constexpr pVector2 &operator*=(float scalar);
  constexpr pVector2 &operator/=(float scalar);

  float Length() const;
};
constexpr pVector2 operator*(float scalar, const pVector2 &vec);

constexpr float DotProduct(const pVector2 &b, const pVector2 &c);
constexpr float CrossProduct(const pVector2 &a, const pVector2 &b);
constexpr pVector2 Perpendicular(const pVector2 &v);

pVector2 Normalized(const pVector2 &a);

//====================== VECTOR 3 =======================//
struct pVector3 {
  float x, y, z;

  constexpr pVector3();
  constexpr explicit pVector3(float m);
  constexpr pVector3(float m_, float k_, float c_);
  constexpr pVector3(const pVector3 &otr) = default;

  constexpr pVector3 operator+(const pVector3 &otr) const;
  constexpr pVector3 operator-(const pVector3 &otr) const;
  constexpr pVector3 operator-() const;

  constexpr pVector3 &operator+=(const pVector3 &otr);
  constexpr pVector3 &operator-=(const pVector3 &otr);
  constexpr pVector3 &operator*=(const pVector3 &otr);

  constexpr pVector3 operator*(float scalar) const;
  constexpr pVector3 operator/(float scalar) const;
  constexpr pVector3 &operator*=(float scalar);
  constexpr pVector3 &operator/=(float scalar);

  float Length() const;
};
constexpr pVector3 operator*(float scalar, const pVector3 &vec);
constexpr float DotProduct(const pVector3 &b, const pVector3 &c);
constexpr pVector3 CrossProduct(const pVector3 &b, const pVector3 &c);
pVector3 Normalized(const pVector3 &a);
pVector3 Min(const pVector3& a, const pVector3& b);
pVector3 Max(const pVector3& a, const pVector3& b);

//======================VECTOR 4=======================//

struct pVector4 {
  float x, y, z, w;

  constexpr pVector4();
  constexpr explicit pVector4(float m);
  constexpr pVector4(float b_, float s_, float d_, float k_);
  constexpr pVector4(const pVector4 &otr) = default;

  constexpr pVector4 operator+(const pVector4 &otr) const;
  constexpr pVector4 operator-(const pVector4 &otr) const;

  constexpr pVector4 operator-() const;

  constexpr pVector4 &operator+=(const pVector4 &otr);
  constexpr pVector4 &operator-=(const pVector4 &otr);
  constexpr pVector4 &operator*=(const pVector4 &otr);

  constexpr pVector4 operator*(float scalar) const;
  constexpr pVector4 operator/(float scalar) const;
  constexpr pVector4 &operator*=(float scalar);
  constexpr pVector4 &operator/=(float scalar);

  float Length() const;
};
constexpr pVector4 operator*(float scalar, const pVector4 &vec);
constexpr float DotProduct(const pVector4 &b, const pVector4 &c);
constexpr pVector4 CrossProduct(const pVector4 &b, const pVector4 &c);
pVector4 Normalized(const pVector4 &a);

//++============================ MATRIX 4X4
//===================================++//
//
// Column Major: A[col * 4 + row]

struct pMatrix4 {
  float A[16];

  constexpr pMatrix4();
  constexpr explicit pMatrix4(float m);
  constexpr pMatrix4(std::initializer_list<float> values);
  constexpr pMatrix4(const pMatrix4 &otr) = default;

  pMatrix4 operator+(const pMatrix4 &otr) const;
  pMatrix4 operator-(const pMatrix4 &otr) const;
  pMatrix4 operator*(const pMatrix4 &otr) const;

  pVector4 operator*(const pVector4 &v) const;
};

constexpr pMatrix4 Identity();
float Determinant(const pMatrix4 &otr);

pMatrix4 RotateX(float rad);
pMatrix4 RotateY(float rad);
pMatrix4 RotateZ(float rad);
pMatrix4 Translate(const pVector3 &t);
pMatrix4 Scale(const pVector3 &s);

pMatrix4 Transpose(const pMatrix4 &otr);
pMatrix4 Inverse(const pMatrix4 &otr);

pMatrix4 Rotate(float rad, const pVector3 &axis);

pMatrix4 Look_At(const pVector3 &eye_, const pVector3 &center_,
                 const pVector3 &up_);
pMatrix4 Perspective(float FOV_, float aspect_, float nearDisZ_, float farZ_);
pMatrix4 Ortho(float Left_, float Right_, float Bottom_, float Top_,
               float nearZ_, float farZ_);

//++============================ QUATERNION
//===================================++//

struct pQuaternion {
  float w, x, y, z;

  // Ctors
  constexpr pQuaternion();
  constexpr explicit pQuaternion(float w_);
  constexpr pQuaternion(float w_, float x_, float y_, float z_);
  constexpr pQuaternion(const pQuaternion &otr) = default;

  constexpr pQuaternion operator+(const pQuaternion &otr) const;
  constexpr pQuaternion operator-(const pQuaternion &otr) const;
  constexpr pQuaternion operator*(const pQuaternion &otr) const;
  constexpr pQuaternion operator*(float scalar_) const;

  float Length() const;
};

pQuaternion operator*(float scalar_, const pQuaternion &Quat_);

pQuaternion QNormalize(const pQuaternion &Quat_);
pQuaternion Conjugate(const pQuaternion &Quat_);
pQuaternion QInverse(const pQuaternion &Quat_);

float QDotProduct(const pQuaternion &Quat1_, const pQuaternion &Quat2_);

pQuaternion from_AxisAngle(const pVector3 &Axis_, float AngleRad_);
pQuaternion from_AngularVelocity(const pVector3 &omega_, float dt_);

pMatrix4 to_pMatrix4(const pQuaternion &Quat_);
pVector3 Vec_Rotate(const pQuaternion &Quat_, const pVector3 &Vec3_);

pQuaternion QIntegrate(pQuaternion orientation_, const pVector3 &angularV_,
                       float dt_);
pQuaternion QSlerp(const pQuaternion &Quat1_, const pQuaternion &Quat2_,
                   float t_);
pQuaternion QNlerp(const pQuaternion &Quat1_, const pQuaternion &Quat2_,
                   float t_);

} // namespace portia

#include "portia.inl"
