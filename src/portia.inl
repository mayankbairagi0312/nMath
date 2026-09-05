#pragma once
#include <cassert>

namespace portia {
// VEC2
//++++++========++++

constexpr pVector2::pVector2() : x(0), y(0) {}
constexpr pVector2::pVector2(float m) : x(m), y(m) {}
constexpr pVector2::pVector2(float m_, float c_) : x(m_), y(c_) {}

//>>============= OPR
constexpr pVector2 pVector2::operator+(const pVector2 &otr) const {
  return pVector2(this->x + otr.x, this->y + otr.y);
}
constexpr pVector2 pVector2::operator-(const pVector2 &otr) const {
  return pVector2(this->x - otr.x, this->y - otr.y);
}

constexpr pVector2 pVector2::operator-() const {
  return pVector2(-(this->x), -(this->y));
}

constexpr pVector2 &pVector2::operator+=(const pVector2 &otr) {
  this->x = this->x + otr.x;
  this->y = this->y + otr.y;
  return *this;
}
constexpr pVector2 &pVector2::operator-=(const pVector2 &otr) {
  this->x = this->x - otr.x;
  this->y = this->y - otr.y;
  return *this;
}

// component wise multi
constexpr pVector2 &pVector2::operator*=(const pVector2 &otr) {
  this->x = this->x * otr.x;
  this->y = this->y * otr.y;
  return *this;
}

//>>============== vector scalar opr
constexpr pVector2 pVector2::operator*(float scalar) const {
  return pVector2(x * scalar, y * scalar);
}

constexpr pVector2 pVector2::operator/(float scalar) const {

  assert(scalar != 0.0f);
  return pVector2(x / scalar, y / scalar);
}

constexpr pVector2 &pVector2::operator*=(float scalar) {
  this->x = this->x * scalar;
  this->y = this->y * scalar;
  return *this;
}
constexpr pVector2 &pVector2::operator/=(float scalar) {
  assert(scalar != 0.0f);
  x /= scalar;
  y /= scalar;
  return *this;
}

constexpr pVector2 operator*(float scalar, const pVector2 &vec) {
  return {vec.x * scalar, vec.y * scalar};
}

constexpr float DotProduct(const pVector2 &b, const pVector2 &c) {
  return (b.x * c.x + b.y * c.y);
}
constexpr float CrossProduct(const pVector2 &a, const pVector2 &b) {
  return a.x * b.y - a.y * b.x;
}
constexpr pVector2 Perpendicular(const pVector2 &v) {
  return pVector2(v.y, -v.x);
}

//==========  VECTOR 3

/// CTOR
constexpr pVector3::pVector3() : x(0), y(0), z(0) {}
constexpr pVector3::pVector3(float m) : x(m), y(m), z(0) {}
constexpr pVector3::pVector3(float m_, float k_, float c_)
    : x(m_), y(k_), z(c_) {}

//>>============= OPR
constexpr pVector3 pVector3::operator+(const pVector3 &otr) const {
  return pVector3(this->x + otr.x, this->y + otr.y, this->z + otr.z);
}
constexpr pVector3 pVector3::operator-(const pVector3 &otr) const {
  return pVector3(this->x - otr.x, this->y - otr.y, this->z - otr.z);
}

constexpr pVector3 pVector3::operator-() const {
  return pVector3(-(this->x), -(this->y), -(this->z));
}

constexpr pVector3 &pVector3::operator+=(const pVector3 &otr) {
  this->x = this->x + otr.x;
  this->y = this->y + otr.y;
  this->z = this->z + otr.z;
  return *this;
}
constexpr pVector3 &pVector3::operator-=(const pVector3 &otr) {
  this->x = this->x - otr.x;
  this->y = this->y - otr.y;
  this->z = this->z - otr.z;
  return *this;
}

// component wise multi
constexpr pVector3 &pVector3::operator*=(const pVector3 &otr) {
  this->x = this->x * otr.x;
  this->y = this->y * otr.y;
  this->z = this->z * otr.z;
  return *this;
}

//>>============== vector scalar opr
constexpr pVector3 pVector3::operator*(float scalar) const {
  return pVector3(x * scalar, y * scalar, z * scalar);
}

constexpr pVector3 pVector3::operator/(float scalar) const {

  assert(scalar != 0.0f);
  return pVector3(x / scalar, y / scalar, z / scalar);
}

constexpr pVector3 &pVector3::operator*=(float scalar) {
  this->x = this->x * scalar;
  this->y = this->y * scalar;
  this->z = this->z * scalar;
  return *this;
}

constexpr pVector3 &pVector3::operator/=(float scalar) {
  assert(scalar != 0.0f);
  x /= scalar;
  y /= scalar;
  z /= scalar;
  return *this;
}

constexpr pVector3 operator*(float scalar, const pVector3 &vec) {
  return {vec.x * scalar, vec.y * scalar, vec.z * scalar};
}

constexpr float DotProduct(const pVector3 &b, const pVector3 &c) {
  return (b.x * c.x + b.y * c.y + b.z * c.z);
}
constexpr pVector3 CrossProduct(const pVector3 &a, const pVector3 &b) {
  return pVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                  a.x * b.y - a.y * b.x);
}

//======================VECTOR 4=======================//

/// CTOR
constexpr pVector4::pVector4() : x(0), y(0), z(0), w(0) {}
constexpr pVector4::pVector4(float m) : x(m), y(m), z(0), w(m) {}
constexpr pVector4::pVector4(float b_, float s_, float d_, float k_)
    : x(b_), y(s_), z(d_), w(k_) {}

//>>============= OPR
constexpr pVector4 pVector4::operator+(const pVector4 &otr) const {
  return pVector4(this->x + otr.x, this->y + otr.y, this->z + otr.z,
                  this->w + otr.w);
}
constexpr pVector4 pVector4::operator-(const pVector4 &otr) const {
  return pVector4(this->x - otr.x, this->y - otr.y, this->z - otr.z,
                  this->w - otr.w);
}

constexpr pVector4 pVector4::operator-() const {
  return pVector4(-(this->x), -(this->y), -(this->z), -(this->w));
}

constexpr pVector4 &pVector4::operator+=(const pVector4 &otr) {
  this->x = this->x + otr.x;
  this->y = this->y + otr.y;
  this->z = this->z + otr.z;
  this->w = this->w + otr.w;
  return *this;
}
constexpr pVector4 &pVector4::operator-=(const pVector4 &otr) {
  this->x = this->x - otr.x;
  this->y = this->y - otr.y;
  this->z = this->z - otr.z;
  this->w = this->w - otr.w;
  return *this;
}

// component wise multi
constexpr pVector4 &pVector4::operator*=(const pVector4 &otr) {
  this->x = this->x * otr.x;
  this->y = this->y * otr.y;
  this->z = this->z * otr.z;
  this->w = this->w * otr.w;
  return *this;
}

//>>============== vector scalar opr
constexpr pVector4 pVector4::operator*(float scalar) const {
  return pVector4(x * scalar, y * scalar, z * scalar, w * scalar);
}

constexpr pVector4 pVector4::operator/(float scalar) const {

  assert(scalar != 0.0f);
  return pVector4(x / scalar, y / scalar, z / scalar, w / scalar);
}

constexpr pVector4 &pVector4::operator*=(float scalar) {
  this->x = this->x * scalar;
  this->y = this->y * scalar;
  this->z = this->z * scalar;
  this->w = this->w * scalar;
  return *this;
}

constexpr pVector4 &pVector4::operator/=(float scalar) {
  assert(scalar != 0.0f);
  x /= scalar;
  y /= scalar;
  z /= scalar;
  w /= scalar;
  return *this;
}

constexpr pVector4 operator*(float scalar, const pVector4 &vec) {
  return {vec.x * scalar, vec.y * scalar, vec.z * scalar, vec.w * scalar};
}

constexpr float DotProduct(const pVector4 &b, const pVector4 &c) {
  return (b.x * c.x + b.y * c.y + b.z * c.z + b.w * c.w);
}
constexpr pVector4 CrossProduct(const pVector4 &a, const pVector4 &b) {
  return pVector4(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                  a.x * b.y - a.y * b.x, 0.0f);
}

//=====    MATRIX 4

constexpr pMatrix4::pMatrix4() {
  for (int i = 0; i < 16; ++i) {
    A[i] = 0;
  }
}
constexpr pMatrix4::pMatrix4(float m) {
  for (int i = 0; i < 16; ++i) {
    A[i] = m;
  }
}
constexpr pMatrix4::pMatrix4(std::initializer_list<float> values) {
  assert(values.size() == 16);
  int i = 0;
  for (float v : values)
    A[i++] = v;
}
constexpr pMatrix4 Identity() {
  return pMatrix4{

      1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
      0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
}

// Quaternions ===========>>>>>>>>>>>

constexpr pQuaternion::pQuaternion() : w(1), x(0), y(0), z(0) {}
constexpr pQuaternion::pQuaternion(float w_) : w(w_), x(0), y(0), z(0) {}
constexpr pQuaternion::pQuaternion(float w_, float x_, float y_, float z_)
    : w(w_), x(x_), y(y_), z(z_) {}

constexpr pQuaternion pQuaternion::operator+(const pQuaternion &otr) const {
  return pQuaternion(this->w + otr.w, this->x + otr.x, this->y + otr.y,
                     this->z + otr.z);
}

constexpr pQuaternion pQuaternion::operator-(const pQuaternion &otr) const {
  return pQuaternion(this->w - otr.w, this->x - otr.x, this->y - otr.y,
                     this->z - otr.z);
}

constexpr pQuaternion pQuaternion::operator*(const pQuaternion &otr) const {
  return {w * otr.w - x * otr.x - y * otr.y - z * otr.z,
          w * otr.x + x * otr.w + y * otr.z - z * otr.y,
          w * otr.y - x * otr.z + y * otr.w + z * otr.x,
          w * otr.z + x * otr.y - y * otr.x + z * otr.w};
}

constexpr pQuaternion pQuaternion::operator*(float scalar_) const {
  return {scalar_ * w, scalar_ * x, scalar_ * y, scalar_ * z};
}
} // namespace portia
