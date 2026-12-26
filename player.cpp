#include "player.h"
using namespace std;
Player::Player(float x, float y, float size) {
  this->size = size;
  speed = 250.f;

  shape.setPosition({x, y});
  shape.setSize({size, size});
  shape.setFillColor(sf::Color::Red);
}

void Player::reset(float x,float y){
  shape.setPosition({x,y});
}

void Player::update(sf::RenderWindow& window) {
  if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
    sf::Vector2i mouse = sf::Mouse::getPosition(window);
    sf::Vector2f pos((float)(mouse.x) - size / 2.0f,
                     (float)(mouse.y) - size / 2.0f);

    pos.x =
        max(0.0f, min(static_cast<float>(window.getSize().x) - size, pos.x));
    pos.y =
        max(0.0f, min(static_cast<float>(window.getSize().y) - size, pos.y));
    shape.setPosition(pos);
  }
}

void Player::draw(sf::RenderWindow& window) { window.draw(shape); }

// collision detection

sf::FloatRect Player::getBounds() const { return shape.getGlobalBounds(); }