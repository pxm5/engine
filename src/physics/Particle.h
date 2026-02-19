#pragma once
#include "../math/Vec2.h"
#include <stdexcept>

// using namespace math;

namespace physics {
    struct Particle {
        math::Vec2 pos;
        math::Vec2 vel;
        math::Vec2 accf; //Acculumulated force
        float mass;

        Particle(math::Vec2 p, math::Vec2 v, math::Vec2 a, float m): pos(p), vel(v), accf(a), mass(m){
            if (m < 0) throw std::invalid_argument("Mass cannot be negative");
        }

        void applyForce(const math::Vec2& force) {
            this->accf+=force;
        }

        void impulse(const math::Vec2& force) {
            this->vel+= force/this->mass;
        }

        math::Vec2 step(){
            float a_y = -accf.y/mass;
            float a_x = accf.x/mass;

            vel.y += a_y * 1/60; // Frame rate is 60, so each dt = 1/60
            vel.x += a_x * 1/60;

            pos.x += vel.x * 1/60;
            pos.y += vel.y * 1/60;

            accf.x = 0;
            accf.y = 0;

            return pos;
        }

    };
}
