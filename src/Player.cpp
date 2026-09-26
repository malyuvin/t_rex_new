// #include "Player.hpp"
//
// #include <algorithm>
//
// Player::Player(float groundY) : groundY_(groundY) {
//     reset();
// }
//
// void Player::jump() {
//     if (!onGround_) return;
//
//     velocityY_ = JumpSpeed;
//     onGround_ = false;
// }
//
// void Player::update(float dt) {
//     velocityY_ += Gravity * dt;
//     position_.y += velocityY_ * dt;
//
//     if (position_.y >= groundY_) {
//         position_.y = groundY_;
//         velocityY_ = 0.f;
//         onGround_ = true;
//     }
// }
//
// void Player::draw(sf::RenderTarget& target) const {
//     const sf::Color color(45, 45, 45);
//
//     sf::RectangleShape body({34.f, 30.f});
//     body.setPosition(position_.x, position_.y - 30.f);
//     body.setFillColor(color);
//     target.draw(body);
//
//     sf::RectangleShape head({24.f, 22.f});
//     head.setPosition(position_.x + 24.f, position_.y - 52.f);
//     head.setFillColor(color);
//     target.draw(head);
//
//     sf::RectangleShape tail({18.f, 10.f});
//     tail.setPosition(position_.x - 15.f, position_.y - 23.f);
//     tail.setFillColor(color);
//     target.draw(tail);
//
//     sf::RectangleShape leg({7.f, 14.f});
//     leg.setPosition(position_.x + 7.f, position_.y - 2.f);
//     leg.setFillColor(color);
//     target.draw(leg);
//     leg.setPosition(position_.x + 25.f, position_.y - 2.f);
//     target.draw(leg);
//
//     sf::RectangleShape eye({3.f, 3.f});
//     eye.setPosition(position_.x + 40.f, position_.y - 45.f);
//     eye.setFillColor(sf::Color::White);
//     target.draw(eye);
// }
//
// sf::FloatRect Player::bounds() const {
//     return {position_.x - 8.f, position_.y - 52.f, 56.f, 52.f};
// }
//
// void Player::reset() {
//     position_ = {90.f, groundY_};
//     velocityY_ = 0.f;
//     onGround_ = true;
// }
