
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include <iostream>

namespace CCD {
  sf::Vector2f ccdPos(Constants::START_X, Constants::START_Y);
  sf::Vector2f ccdVel(Constants::SPEED, 0.0f);

  void reset() {
    ccdPos = sf::Vector2f(Constants::START_X, Constants::START_Y);
    ccdVel = sf::Vector2f(Constants::SPEED, 0.0f);
  }

  void discreteStep() {
    ccdPos += ccdVel * Constants::DT_60;
    bool overlapsWall =
      ccdPos.x + Constants::RADIUS >= Constants::WALL_LEFT &&
      ccdPos.x - Constants::RADIUS <= Constants::WALL_RIGHT &&
      ccdPos.y + Constants::RADIUS >= Constants::WALL_TOP &&
      ccdPos.y - Constants::RADIUS <= Constants::WALL_BOTTOM;
    if (overlapsWall) ccdVel.x = -ccdVel.x;
  }

  void ccdStep() {
    float timeRemaining = Constants::DT_60;
    while (timeRemaining > 0.0f) {
      if (ccdVel.x == 0.0f) {
        ccdPos += ccdVel * timeRemaining;
        break;
      }
      bool movingRight = ccdVel.x > 0.0f;
      float contactX = movingRight ? Constants::WALL_LEFT - Constants::RADIUS : Constants::WALL_RIGHT + Constants::RADIUS;
      float hitTime = (contactX - ccdPos.x) / ccdVel.x;
      if (hitTime < 0.0f || hitTime > timeRemaining) {
        ccdPos += ccdVel * timeRemaining;
        break;
      }
      float hitY = ccdPos.y + ccdVel.y * hitTime;
      bool overlapsVertically = hitY + Constants::RADIUS >= Constants::WALL_TOP && hitY - Constants::RADIUS <= Constants::WALL_BOTTOM;
      if (!overlapsVertically) {
        ccdPos += ccdVel * timeRemaining;
        break;
      }
      timeRemaining -= hitTime;
      sf::Vector2f normal = movingRight ? sf::Vector2f(-1.0f, 0.0f) : sf::Vector2f(1.0f, 0.0f);
      float velocityAlongNormal = ccdVel.x * normal.x + ccdVel.y * normal.y;
      float impulseMagnitude = -(1.0f + Constants::RESTITUTION) * velocityAlongNormal * Constants::MASS;
      sf::Vector2f impulse(impulseMagnitude * normal.x, impulseMagnitude * normal.y);
      ccdVel += impulse / Constants::MASS;
      std::cout << "Impulse: " << impulse.x  << ", " << impulse.y << "; speed: " << ccdVel.x  << ", " << ccdVel.y << ".\n" << std::endl;
    }
  }

  void draw(sf::RenderWindow& window) {
    sf::RectangleShape wall(sf::Vector2f(Constants::WALL_RIGHT - Constants::WALL_LEFT, Constants::WALL_BOTTOM - Constants::WALL_TOP));
    wall.setPosition(sf::Vector2f( Constants::WALL_LEFT, Constants::WALL_TOP));
    wall.setFillColor(sf::Color(188, 71, 73));
    window.draw(wall);
    sf::CircleShape ball(Constants::RADIUS);

    ball.setOrigin(sf::Vector2f(Constants::RADIUS, Constants::RADIUS));
    ball.setPosition(ccdPos);
    ball.setFillColor(sf::Color(56, 102, 65));
    window.draw(ball);
  }
}
