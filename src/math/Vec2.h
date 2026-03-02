#include <cmath>
#include <stdexcept>
#include <algorithm>
#pragma once

namespace math {
    struct Vec2 {
        double x, y;

        // Constructors
        Vec2() : x(0), y(0) {}
        Vec2(double a, double b): x(a), y(b) {}

        // Operators override
        Vec2 operator+(const Vec2& other) const { return Vec2{this->x + other.x, this->y + other.y}; }
        Vec2 operator-(const Vec2& other) const { return Vec2{this->x - other.x, this->y - other.y}; }
        Vec2 operator*(float scale) const { return Vec2{this->x * scale, this->y * scale}; }
        Vec2 operator/(float scale) const { return Vec2{this->x / scale, this->y / scale}; }

        // Mutators override
        Vec2& operator+=(const Vec2& other) { this->x+=other.x; this->y+=other.y; return *this;}
        Vec2& operator-=(const Vec2& other) { this->x-=other.x; this->y-=other.y; return *this;}
        Vec2& operator*=(float scale) { this->x*=scale; this->y*=scale; return *this;}
        Vec2& operator/=(float scale) { this->x/=scale; this->y/=scale; return *this;}



        // Vector methods
        float length() const{ return std::sqrt(x*x + y*y); }
        float lengthSq() const{ return std::pow(this->length(), 2); }
        Vec2 normalized() const{
            float magnitude = this->length();
            if (magnitude == 0){throw std::runtime_error("Magnitude is 0; cannot normalize");}
            return Vec2{x/magnitude, y/magnitude};
        }

        void normalize(){
            float magnitude = this->length();
            if (magnitude == 0) throw std::runtime_error("Magnitude is 0; cannot normalize");
            this->x /= magnitude;
            this->y /= magnitude;
        }
    };

    float vecDot(const Vec2& a, const Vec2& b){
        return a.x*b.x + a.y*b.y;
    }

    Vec2 vecCross(const Vec2&a, const Vec2& b){
        return Vec2{a.x * b.x, a.y * b.y};
    }

    Vec2 clamp(math::Vec2 D, const Vec2 &min, const Vec2 &max){
        return Vec2(
            std::max(min.x, std::min(max.x, D.x)),
            std::max(min.y, std::min(max.y, D.y))
        );
    }

}
