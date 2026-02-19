#pragma once
#include <cmath>
#include "Vec2.h"

namespace math {
// This matrix is row-major
    struct Mat2{
        float m00, m01, m10, m11;

        // Initialize the identity matrix and rotation matrix given an angle
        Mat2() : m00(1), m01(0), m10(0), m11(1) {}
        Mat2(float rad) : m00(std::cos(rad)), m01(-std::sin(rad)), m10(std::sin(rad)), m11(std::cos(rad)) {}

        Mat2(float a, float b, float c, float d) : m00(a), m01(b), m10(c), m11(d) {}

        Vec2 operator*(const Vec2& vec) const{
            return Vec2{
                   m00 * vec.x + m01 * vec.y,
                   m10 * vec.x + m11 * vec.y
               };
        }

        Mat2 operator*(const Mat2& other) const{
            return Mat2{
                m00 * other.m00 + m01 * other.m10,
                m00 * other.m01 + m01 * other.m11,
                m10 * other.m00 + m11 * other.m10,
                m10 * other.m01 + m11 * other.m11
                };
        }

    };
}
