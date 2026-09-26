// #pragma once
//
// #include <SFML/Graphics.hpp>
//
// class Player {
// public:
//     explicit Player(float groundY);
//
//     void jump();
//     void update(float dt);
//     void draw(sf::RenderTarget& target) const;
//     sf::FloatRect bounds() const;
//     void reset();
//
// private:
//     float groundY_;
//     sf::Vector2f position_;
//     float velocityY_ = 0.f;
//     bool onGround_ = true;
//     static constexpr float Gravity = 1850.f;
//     static constexpr float JumpSpeed = -700.f;
// };
