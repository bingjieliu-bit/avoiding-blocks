#ifndef ENEMY_H
#define ENEMY_H


#include "player.h"
using namespace sf;

#include <SFML/Graphics.hpp>

class Enemy {
 private:
  RectangleShape shape;
  Vector2f direction;
  

 public:
  Enemy(float x, float y, float sizex, float sizey, sf::Vector2f target);

  void update(float speed, float dt);
  void draw(RenderWindow& window);

  FloatRect getBounds() const;
};

#endif