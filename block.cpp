#include "block.h"

#include "globals.h"

Enemy::Enemy(float x, float y, float sizex, float sizey, sf::Vector2f target) {
  shape.setFillColor(sf::Color::Blue);
  shape.setPosition({x, y});
  shape.setSize({sizex, sizey});
  direction = target;
}

void Enemy::update(float speed, float dt) {
  Vector2f pos = shape.getPosition();
  pos += speed * direction * dt;
  if (pos.x <= 0.0 || pos.x >= WIDTH - shape.getSize().x) {
    direction.x = -1 * direction.x;
  }
  if (pos.y <= 0.0 || pos.y >= HEIGHT - shape.getSize().y) {
    direction.y = -1 * direction.y;
  }

  shape.setPosition(pos);
}

void Enemy::draw(sf::RenderWindow& window) { window.draw(shape); }

sf::FloatRect Enemy::getBounds() const { return shape.getGlobalBounds(); }