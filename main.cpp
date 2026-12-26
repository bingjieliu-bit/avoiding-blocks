#include <SFML/Graphics.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <sstream>

#include "block.h"
#include "globals.h"
#include "player.h"

using namespace std;
extern const double WIDTH = 800.0;
extern const double HEIGHT = 600.0;
int main() {
  sf::RenderWindow window(sf::VideoMode({800u, 600u}), "Survival Game");

  window.setFramerateLimit(60);

  // Create the player at the center.
  const float playerSize = 50.0f;
  Player player(WIDTH / 2.0 - playerSize / 2.0, HEIGHT / 2.0 - playerSize / 2.0,
                playerSize);

  //  Create four enemies at the corners.

  std::array<Enemy, 4> enemies = {
      Enemy(0, 0, 100, 60, {1, 1}), Enemy(WIDTH - 150, 0, 150, 80, {-1, 1}),
      Enemy(0, HEIGHT - 120, 120, 120, {1, -1}),
      Enemy(WIDTH - 75, HEIGHT - 175, 75, 175, {-1, -1})};

  //  Game settings.
  const float initialEnemySpeed = 200.0f;
  const float acceleration = 15.0f;
  bool gameStarted = false;
  bool gameOver = false;
  float survivedTime = 0;
  sf::Clock deltaClock;
  sf::Clock survivalClock;

  // 4. Main game loop.

  while (window.isOpen()) {
    // SFML 3 event handling.
    while (const std::optional<sf::Event> event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
      if (const auto* mousePressed =
              event->getIf<sf::Event::MouseButtonPressed>()) {
        // Left click: start the game by clicking the player
        if (mousePressed->button == sf::Mouse::Button::Left && !gameStarted) {
          sf::Vector2f mousePos(static_cast<float>(mousePressed->position.x),
                                static_cast<float>(mousePressed->position.y));

          if (player.getBounds().contains(mousePos)) {
            gameStarted = true;
            survivalClock.restart();
          }
        }

        // Right click: restart after game over
        if (mousePressed->button == sf::Mouse::Button::Right && gameOver) {
          gameStarted = false;
          gameOver = false;
          survivedTime = 0.0f;

          survivalClock.restart();

          // Reset the player and enemies
          player.reset(WIDTH / 2.0 - playerSize / 2.0,
                       HEIGHT / 2.0 - playerSize / 2.0);

          enemies = {Enemy(0, 0, 100, 60, {1, 1}),
                     Enemy(WIDTH - 150, 0, 150, 80, {-1, 1}),
                     Enemy(0, HEIGHT - 120, 120, 120, {1, -1}),
                     Enemy(WIDTH - 75, HEIGHT - 175, 75, 175, {-1, -1})};
        }
      }
    }

    // Time since previous frame.
    float dt = deltaClock.restart().asSeconds();

    // Total survival time.
    float elapsed = survivalClock.getElapsedTime().asSeconds();

    if (gameStarted && !gameOver) {
      // 5. Player movement.
      player.update(window);
      float enemyspeed = initialEnemySpeed + acceleration * elapsed;

      for (int i = 0; i < 4; i++) {
        enemies[i].update(enemyspeed, dt);
        survivedTime = elapsed;
        if (player.getBounds().findIntersection(enemies[i].getBounds())) {
          gameOver = true;
          break;
        }
      }
    }

    //  Update window title.
    std::ostringstream title;

    if (!gameStarted) {
      title << "Survival Game | Click the player to start!";
    } else if (gameOver) {
      title << "GAME OVER! Survived: " << survivedTime << " seconds";
    } else {
      title << "Survival Game | Time: " << elapsed << " s";
    }

    window.setTitle(title.str());

    // 9. Draw everything.
    window.clear(sf::Color::White);
    player.draw(window);
    for (int i = 0; i < 4; i++) {
      enemies[i].draw(window);
    }
    window.display();
  }

  return 0;
}
