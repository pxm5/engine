#pragma once
#include "../math/Vec2.h"
#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Glsl.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/System/Vector2.hpp"
#include <stdexcept>

// using namespace math;

// #include "SFML/Graphics/CircleShape.hpp"
// #include "SFML/Graphics/Color.hpp"
// #include "SFML/Graphics/Shape.hpp"
// #include "SFML/System/Vector2.hpp"
// #include "SFML/Window/Event.hpp"

// #include <SFML/Graphics.hpp>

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

        void bounce(const math::Vec2& norm) {
            float vn = math::vecDot(this->vel, norm);
            if (vn < 0.f)
            this->vel -= norm * 2 * (vn);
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

        void resetv(){
            vel*=0;
            accf*=0;
        }

    };

    struct Object {
      sf::RectangleShape shape;
      sf::Vector2f position;
      sf:: Color color;

      Object() : shape(sf::RectangleShape(sf::Vector2f(20, 100))), position(sf::Vector2f(0, 0)), color(sf::Color::White) {}
      Object(sf::Vector2f dim, sf::Vector2f pos, sf::Color c): shape(sf::RectangleShape(dim)), position(pos), color(c) {
          shape.setFillColor(color);
          shape.setPosition(position);
      }

    };

    // Could move these helper methods to Vec2.h for easier use.
    math::Vec2 convert(const sf::Vector2f vec){
        return math::Vec2(vec.x, vec.y);
    }

    sf::Vector2f convertInv(const math::Vec2 vec){
        return sf::Vector2f(vec.x, vec.y);
    }

    bool collison_CR(sf::CircleShape circle, Object rectangle){
        // Difference vector between the centers of the two objects.
        sf::Vector2f D = circle.getPosition() - rectangle.shape.getPosition();
        sf::Vector2f D_clamped = convertInv(math::clamp(convert(D), convert(rectangle.shape.getSize()) * -.5f, convert(rectangle.shape.getSize()) * .5f));
        sf::Vector2f D_prime = D_clamped + rectangle.shape.getPosition() - circle.getPosition();

        return convert(D_prime).length() < circle.getRadius();
    }



}
