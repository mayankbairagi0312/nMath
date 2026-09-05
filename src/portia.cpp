#include "portia.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>

namespace portia {
// VECTOR 2

float pVector2::Length() const { return sqrtf(x * x + y * y); }

pVector2 Normalized(const pVector2 &a) {
  float len = a.Length();
  if (len == 0.0f)
    return pVector2(0.0f);
  return a / len;
}

//==========  VECTOR 3

float pVector3::Length() const { return sqrtf(x * x + y * y + z * z); }

pVector3 Normalized(const pVector3 &a) {
  float len = a.Length();
  if (len == 0.0f)
    return pVector3(0.0f);
  return a / len;
}

pVector3 Min(const pVector3 &a, const pVector3 &b) {
  return pVector3(std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z));
}

pVector3 Max(const pVector3 &a, const pVector3 &b) {
  return pVector3(std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z));
}

//======================VECTOR 4=======================//

float pVector4::Length() const { return sqrtf(x * x + y * y + z * z + w * w); }

pVector4 Normalized(const pVector4 &a) {
  float len = a.Length();
  if (len == 0.0f)
    return pVector4(0.0f);
  return a / len;
}

//=====    MATRIX 4

pMatrix4 pMatrix4::operator+(const pMatrix4 &otr) const {
  pMatrix4 res;
  for (int i = 0; i < 16; ++i) {
    res.A[i] = this->A[i] + otr.A[i];
  }
  return res;
}
pMatrix4 pMatrix4::operator-(const pMatrix4 &otr) const {
  pMatrix4 res;
  for (int i = 0; i < 16; ++i) {
    res.A[i] = this->A[i] - otr.A[i];
  }
  return res;
}
pMatrix4 pMatrix4::operator*(const pMatrix4 &otr) const {
  pMatrix4 res;
  for (int col = 0; col < 4; col++)
    for (int row = 0; row < 4; row++) {
      res.A[col * 4 + row] = A[0 * 4 + row] * otr.A[col * 4 + 0] +
                             A[1 * 4 + row] * otr.A[col * 4 + 1] +
                             A[2 * 4 + row] * otr.A[col * 4 + 2] +
                             A[3 * 4 + row] * otr.A[col * 4 + 3];
    }
  return res;
}

pVector4 pMatrix4::operator*(const pVector4 &v_) const {
  return pVector4(A[0] * v_.x + A[4] * v_.y + A[8] * v_.z + A[12] * v_.w,
                  A[1] * v_.x + A[5] * v_.y + A[9] * v_.z + A[13] * v_.w,
                  A[2] * v_.x + A[6] * v_.y + A[10] * v_.z + A[14] * v_.w,
                  A[3] * v_.x + A[7] * v_.y + A[11] * v_.z + A[15] * v_.w);
}

float Determinant(const pMatrix4 &otr) {
  const float *m = otr.A;

  return m[0] * (m[5] * (m[10] * m[15] - m[11] * m[14]) -
                 m[9] * (m[6] * m[15] - m[7] * m[14]) +
                 m[13] * (m[6] * m[11] - m[7] * m[10]))

         - m[1] * (m[4] * (m[10] * m[15] - m[11] * m[14]) -
                   m[8] * (m[6] * m[15] - m[7] * m[14]) +
                   m[12] * (m[6] * m[11] - m[7] * m[10]))

         + m[2] * (m[4] * (m[9] * m[15] - m[11] * m[13]) -
                   m[8] * (m[5] * m[15] - m[7] * m[13]) +
                   m[12] * (m[5] * m[11] - m[7] * m[9]))

         - m[3] * (m[4] * (m[9] * m[14] - m[10] * m[13]) -
                   m[8] * (m[5] * m[14] - m[6] * m[13]) +
                   m[12] * (m[5] * m[10] - m[6] * m[9]));
}

pMatrix4 RotateX(float rad) {
  pVector3 x(1, 0, 0);
  return Rotate(rad, x);
}
pMatrix4 RotateY(float rad) {
  pVector3 y(0, 1, 0);
  return Rotate(rad, y);
}
pMatrix4 RotateZ(float rad) {
  pVector3 z(0, 0, 1);
  return Rotate(rad, z);
}
pMatrix4 Translate(const pVector3 &t) {
  pMatrix4 m = Identity();
  m.A[12] = t.x;
  m.A[13] = t.y;
  m.A[14] = t.z;
  return m;
}
pMatrix4 Scale(const pVector3 &s) {
  return pMatrix4{s.x, 0, 0, 0, 0, s.y, 0, 0, 0, 0, s.z, 0, 0, 0, 0, 1};
}

pMatrix4 Transpose(const pMatrix4 &otr) {
  pMatrix4 otrT = {0};

  for (int c = 0; c < 4; ++c) {
    for (int r = 0; r < 4; ++r) {
      otrT.A[c * 4 + r] = otr.A[r * 4 + c];
    }
  }

  return otrT;
}

pMatrix4 Inverse(const pMatrix4 &otr) { // todo .......
  return otr;
}

pMatrix4 Rotate(float rad, const pVector3 &axis) {

  float c = cosf(rad);
  float s = sinf(rad);

  float len = axis.Length();
  float X = axis.x / len;
  float Y = axis.y / len;
  float Z = axis.z / len;

  return pMatrix4{c + X * X * (1 - c),
                  Y * X * (1 - c) + Z * s,
                  Z * X * (1 - c) - Y * s,
                  0,

                  X * Y * (1 - c) - Z * s,
                  c + Y * Y * (1 - c),
                  Z * Y * (1 - c) + X * s,
                  0,

                  X * Z * (1 - c) + Y * s,
                  Y * Z * (1 - c) - X * s,
                  c + Z * Z * (1 - c),
                  0,

                  0,
                  0,
                  0,
                  1};
}

pMatrix4 Look_At(const pVector3 &eye_, const pVector3 &center_,
                 const pVector3 &up_) {

  auto fwd_ = Normalized(center_ - eye_);
  auto side_ = Normalized(CrossProduct(fwd_, up_));
  auto Up_ = Normalized(CrossProduct(side_, fwd_));

  return pMatrix4{side_.x,
                  Up_.x,
                  -fwd_.x,
                  0,
                  side_.y,
                  Up_.y,
                  -fwd_.y,
                  0,
                  side_.z,
                  Up_.z,
                  -fwd_.z,
                  0,
                  -DotProduct(side_, eye_),
                  -DotProduct(Up_, eye_),
                  DotProduct(fwd_, eye_),
                  1

  };
}

pMatrix4 Perspective(float FOV_, float aspect_, float nearZ_, float farZ_) {
  float f = 1.0f / tan(FOV_ / 2.0f);

  return {f / aspect_,
          0,
          0,
          0,
          0,
          f,
          0,
          0,
          0,
          0,
          -(farZ_ + nearZ_) / (farZ_ - nearZ_),
          -1,
          0,
          0,
          -(2.0f * farZ_ * nearZ_) / (farZ_ - nearZ_),
          0};
}

pMatrix4 Ortho(float Left_, float Right_, float Bottom_, float Top_,
               float nearZ_, float farZ_) {
  return {2 / (Right_ - Left_),
          0,
          0,
          0,

          0,
          2 / (Top_ - Bottom_),
          0,
          0,

          0,
          0,
          -2 / (farZ_ - nearZ_),
          0,

          -(Right_ + Left_) / (Right_ - Left_),
          -(Top_ + Bottom_) / (Top_ - Bottom_),
          -(farZ_ + nearZ_) / (farZ_ - nearZ_),
          1};
}

// Quaternions ===========>>>>>>>>>>>

pQuaternion operator*(float scalar_, const pQuaternion &Quat_) {
  return {scalar_ * Quat_.w, scalar_ * Quat_.x, scalar_ * Quat_.y,
          scalar_ * Quat_.z};
}

float pQuaternion::Length() const {
  return sqrtf(w * w + x * x + y * y + z * z);
}

pQuaternion QNormalize(const pQuaternion &Quat_) {
  float len = Quat_.Length();
  if (len == 0.0f)
    return pQuaternion(1, 0, 0, 0);
  float mag = Quat_.Length();
  return {Quat_.w / mag, Quat_.x / mag, Quat_.y / mag, Quat_.z / mag};
}
pQuaternion Conjugate(const pQuaternion &Quat_) {
  return {Quat_.w, -Quat_.x, -Quat_.y, -Quat_.z};
}
pQuaternion QInverse(const pQuaternion &Quat_) {

  float lensq = Quat_.w * Quat_.w + Quat_.x * Quat_.x + Quat_.y * Quat_.y +
                Quat_.z * Quat_.z;

  if (lensq == 0.0f)
    return pQuaternion(1, 0, 0, 0);

  pQuaternion conj_ = Conjugate(Quat_);

  if (fabsf(lensq - 1.0f) < 1e-6f)
    return conj_;

  return {conj_.w / lensq, conj_.x / lensq, conj_.y / lensq, conj_.z / lensq};
}

float QDotProduct(const pQuaternion &Quat1_, const pQuaternion &Quat2_) {
  return Quat1_.w * Quat2_.w + Quat1_.x * Quat2_.x + Quat1_.y * Quat2_.y +
         Quat1_.z * Quat2_.z;
}

pQuaternion from_AxisAngle(const pVector3 &Axis_, float AngleRad_) {
  pVector3 axis = Axis_;

  float lensq = Axis_.x * Axis_.x + Axis_.y * Axis_.y + Axis_.z * Axis_.z;
  if (lensq == 0.0f)
    return pQuaternion(1, 0, 0, 0);

  if (fabsf(lensq - 1.0f) > 1e-6f)
    axis = Normalized(Axis_);

  auto half_angle = AngleRad_ / 2;
  auto s = sinf(half_angle);

  return {cosf(half_angle), axis.x * s, axis.y * s, axis.z * s};
}

pQuaternion from_AngularVelocity(const pVector3 &omega_, float dt_) {
  float lensq = omega_.x * omega_.x + omega_.y * omega_.y + omega_.z * omega_.z;
  if (lensq == 0.0f)
    return pQuaternion(1, 0, 0, 0);

  auto len = omega_.Length();

  auto omega = omega_ / len;
  auto angle = len * dt_;
  auto half_angle_ = angle / 2;
  auto s = sinf(half_angle_);

  return {cosf(half_angle_), omega.x * s, omega.y * s, omega.z * s};
}

pMatrix4 to_pMatrix4(const pQuaternion &Quat_) {
  float w = Quat_.w;
  float x = Quat_.x;
  float y = Quat_.y;
  float z = Quat_.z;

  float xx = x * x;
  float yy = y * y;
  float zz = z * z;
  float xy = x * y;
  float xz = x * z;
  float yz = y * z;
  float wx = w * x;
  float wy = w * y;
  float wz = w * z;

  return pMatrix4{1 - 2 * (yy + zz),
                  2 * (xy + wz),
                  2 * (xz - wy),
                  0,
                  2 * (xy - wz),
                  1 - 2 * (xx + zz),
                  2 * (yz + wx),
                  0,
                  2 * (xz + wy),
                  2 * (yz - wx),
                  1 - 2 * (xx + yy),
                  0,
                  0,
                  0,
                  0,
                  1};
}

pVector3 Vec_Rotate(const pQuaternion &Quat_, const pVector3 &Vec3_) {
  auto inv_ = QInverse(Quat_);
  pVector3 v(Quat_.x, Quat_.y, Quat_.z);

  pQuaternion ro(0, Vec3_.x, Vec3_.y, Vec3_.z);
  pQuaternion q(Quat_ * ro * inv_);

  return pVector3(q.x, q.y, q.z);
}

pQuaternion QIntegrate(pQuaternion orientation_, const pVector3 &angularV_,
                       float dt_) {
  float Lensq = DotProduct(angularV_, angularV_);
  if (Lensq < 1e-8f)
    return orientation_;

  // float Len = sqrt(Lensq);
  /// auto axis = angularV_/ Len;
  // auto dq = from_AxisAngle( axis,Len*dt_);

  auto dq = 0.5f * orientation_ *
            pQuaternion(0, angularV_.x, angularV_.y, angularV_.z) * dt_;

  orientation_ = orientation_ + dq;

  return QNormalize(orientation_);
}

pQuaternion QSlerp(const pQuaternion &Quat1_, const pQuaternion &Quat2_,
                   float t_) {
  auto Q1 = QNormalize(Quat1_);
  auto Q2 = QNormalize(Quat2_);

  auto dot = QDotProduct(Quat1_, Quat2_);

  if (dot < 0.0f) {
    Q2 = {-Q2.w, -Q2.x, -Q2.y, -Q2.z};

    dot = -dot;
  }

  auto angle = acosf(Clamp(dot, -1.0f, 1.0f));

  if (dot > 1.0f - EPSILON) {
    return QNormalize((1.0f - t_) * Q1 + t_ * Q2);
  }

  float s = sinf(angle);

  return (sinf((1 - t_) * angle) / s) * Quat1_ +
         (sinf((t_)*angle) / s) * Quat2_;
}

pQuaternion QNlerp(const pQuaternion &Quat1_, const pQuaternion &Quat2_,
                   float t_) {
  auto Q1 = QNormalize(Quat1_);
  auto Q2 = QNormalize(Quat2_);

  if (QDotProduct(Quat1_, Quat2_) < 0.0f) {
    Q2 = {-Q2.w, -Q2.x, -Q2.y, -Q2.z};
  }

  return QNormalize((1.0f - t_) * Q1 + t_ * Q2);
}
} // namespace portia
