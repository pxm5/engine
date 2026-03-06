#include "pingpong.hpp"
#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Color.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/System/Vector2.hpp"
#include "SFML/Window/Event.hpp"
#include "SFML/Window/Keyboard.hpp"
#include "../math/Vec2.h"
#include "../physics/Particle.h"
#include <SFML/Graphics.hpp>
#include <cstdint>
#include <iostream>
#include <random>

int pingpong() {
    // random number gen
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distr(-3000, 3000);

    math::Vec2 position = math::Vec2(1920.f/2, 1080.f/2);
    math::Vec2 velocity = math::Vec2(0, 0);
    math::Vec2 accforce = math::Vec2(0, 0);
    float mass = 10; // Mass is in kg
    const math::Vec2 unit_v = math::Vec2(0, -1);
    const math::Vec2 unit_h = math::Vec2(-1, 0);

    physics::Particle par = physics::Particle(position, velocity, accforce, mass);


    sf::RenderWindow window(sf::VideoMode({1920, 1080}), "My window");
    window.setFramerateLimit(120);
    sf::CircleShape ball(30);

    physics::Object paddle1 = physics::Object(
        sf::Vector2f(20, 100),
        sf::Vector2f(1920-100, 1080.f/2),
        sf::Color::Red
    );

    physics::Object paddle2 = physics::Object(
        sf::Vector2f(20, 100),
        sf::Vector2f(0+100, 1080.f/2),
        sf::Color::Blue
    );

    uint8_t n_bounces = 0;

    paddle1.shape.setOrigin(paddle1.shape.getGeometricCenter());
    paddle2.shape.setOrigin(paddle2.shape.getGeometricCenter());
    ball.setOrigin(ball.getGeometricCenter());
    // par.impulse(math::Vec2(std::rand() * 3001 + 10, std::rand() * 3001 + 10));
    par.impulse(math::Vec2(3000, 1000));

    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>() ){
                window.close();
            }
        }

        // Bounds checks for the paddles, and then move. the second value in the vector is the move speed
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && paddle1.shape.getPosition().y > 0 +50){
            paddle1.shape.move(sf::Vector2f(0, -8));
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) && paddle1.shape.getPosition().y < 1080 -50){
            paddle1.shape.move(sf::Vector2f(0, 8));
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) && paddle2.shape.getPosition().y > 0 +50){
            paddle2.shape.move(sf::Vector2f(0, -8));
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) && paddle2.shape.getPosition().y < 1080 -50){
            paddle2.shape.move(sf::Vector2f(0, 8));
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::H)) {
            par.resetv();
            ball.setPosition(sf::Vector2f(1920.f/2, 1080.f/2));
            par.pos = math::Vec2(1920.f/2, 1080.f/2);
            par.impulse(math::Vec2(distr(gen), distr(gen)));
        }

        // Collision detection for the ball and the paddles.
        if (physics::collison_CR(ball, paddle1)) {
            std::cout << "Bounce 1 ";
            par.bounce(unit_h);
            n_bounces++;
        }
        if (physics::collison_CR(ball, paddle2)) {
            std::cout << "Bounce 2 ";
            par.bounce(unit_h * -1);
            n_bounces++;
        }


        window.clear();
        // par.applyForce(math::Vec2(0, -980.f));
        par.step();
        ball.setPosition(sf::Vector2f(par.pos.x, par.pos.y));
        window.draw(paddle1.shape);
        window.draw(paddle2.shape);
        window.draw(ball);
        window.display();

        // Boundary checks
        if (par.pos.y > 1080 - ball.getRadius()){
            par.bounce(unit_v);
        }
        else if (par.pos.x > 1920 - ball.getRadius()){
            // par.bounce(unit_h);
            par.resetv();
            ball.setPosition(sf::Vector2f(1920.f/2, 1080.f/2));
            par.pos = math::Vec2(1920.f/2, 1080.f/2);
            par.impulse(math::Vec2(distr(gen), distr(gen))) ;
            n_bounces =0;

        }
        else if (par.pos.x < 0 + ball.getRadius()){
            // par.bounce(unit_h * -1);
            par.resetv();
            ball.setPosition(sf::Vector2f(1920.f/2, 1080.f/2));
            par.pos = math::Vec2(1920.f/2, 1080.f/2);
            par.impulse(math::Vec2(distr(gen), distr(gen)));
            n_bounces=0;
        }
        else if (par.pos.y < 0 + ball.getRadius()){
            par.bounce(unit_v * -1);
        }

        // if (n_bounces % 10 == 0 && n_bounces >=10) {
        //     par.vel += math::Vec2(0.5*n_bounces, 0.5*n_bounces);
        // }

        // std::cout << ball.getGeometricCenter().x << " " << ball.getGeometricCenter().y;
    }

    return 0;
}

int main() { return pingpong();}
