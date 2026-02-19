
#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Color.hpp"
#include "SFML/System/Vector2.hpp"
#include "SFML/Window/Event.hpp"
#include "math/Vec2.h"
#include "physics/Particle.h"

#include <SFML/Graphics.hpp>

int main() {

    math::Vec2 position = math::Vec2(100, 100);
    math::Vec2 velocity = math::Vec2(0, 0);
    math::Vec2 accforce = math::Vec2(0, 0);
    float mass = 10; // Mass is in kg

    physics::Particle par = physics::Particle(position, velocity, accforce, mass);
    par.impulse(math::Vec2(5000, 0));


    sf::RenderWindow window(sf::VideoMode({1920, 1080}), "My window");
    window.setFramerateLimit(60);
    sf::CircleShape shape(50);
    shape.setFillColor(sf::Color::White);
    shape.setOrigin(sf::Vector2f(50.f, 50.f));

    while (window.isOpen()){

        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
        }

        window.clear();
        par.applyForce(math::Vec2(0, -980.f));
        par.step();
        shape.setPosition(sf::Vector2f(par.pos.x, par.pos.y));
        window.draw(shape);
        window.display();

    }




    return 0;
}
