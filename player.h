#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>

class Player {
 private:
  sf::RectangleShape shape;
  float speed;
  float size;

 public:
  Player(float x, float y, float size);

  void update(sf::RenderWindow& window);
  void draw(sf::RenderWindow& window);
  void reset(float x,float y);

  sf::FloatRect getBounds() const;
};

#endif
