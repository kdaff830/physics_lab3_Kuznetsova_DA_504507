#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include "Constants.h"

namespace MultiRate {
  struct MovingCircle {
    sf::Vector2f pos;
    sf::Vector2f vel;
    float radius;
  };

  struct StaticCircle {
    sf::Vector2f pos;
    float radius;
  };

  std::vector<MovingCircle> normalObjects;
  std::vector<MovingCircle> fastObjects;
  std::vector<StaticCircle> staticObjects;

  void reset() {
    normalObjects.clear();
    fastObjects.clear();
    staticObjects.clear();

    for (int i = 0; i < Constants::STATIC_COUNT; ++i) staticObjects.push_back({sf::Vector2f(517.0f, 100.0f + i * 100.0f), Constants::STATIC_RADIUS});

    for (int i = 0; i < Constants::NORMAL_COUNT; ++i) {
      float x = 80.0f + (i % 10) * 80.0f;
      float y = 40.0f + (i / 10) * 180.0f;
      float angle = i * 0.7f;
      normalObjects.push_back({sf::Vector2f(x, y), sf::Vector2f(80.0f * std::cos(angle), 80.0f * std::sin(angle)), Constants::NORMAL_RADIUS});
    }

    for (int i = 0; i < Constants::FAST_COUNT; ++i) {
      float y = 100.0f + i * 100.0f;
      float direction = (i % 2 == 0) ? 1.0f : -1.0f;
      float startX = (i % 2 == 0) ? 100.0f : 800.0f;
      fastObjects.push_back({sf::Vector2f(startX, y), sf::Vector2f(direction * Constants::FAST_SPEED, 0.0f), Constants::FAST_RADIUS});
    }
  }

  void updateNormalObjects() {
    for (auto& obj : normalObjects) { //static objects
      obj.pos += obj.vel * Constants::DT_60;

      if (obj.pos.x - obj.radius < 0.0f || obj.pos.x + obj.radius > Constants::WINDOW_WIDTH) obj.vel.x = -obj.vel.x;
      if (obj.pos.y - obj.radius < 0.0f || obj.pos.y + obj.radius > Constants::WINDOW_HEIGHT) obj.vel.y = -obj.vel.y;

      for (const auto& obstacle : staticObjects) {
        float dx = obj.pos.x - obstacle.pos.x;
        float dy = obj.pos.y - obstacle.pos.y;
        float minDistance = obj.radius + obstacle.radius;
        float distanceSquared = dx * dx + dy * dy;

        if (distanceSquared <= minDistance * minDistance) {
          float distance = std::sqrt(distanceSquared);
          sf::Vector2f normal;

          if (distance > 0.0f) normal = sf::Vector2f(dx / distance, dy / distance);
          else normal = sf::Vector2f(1.0f, 0.0f);

          obj.pos = obstacle.pos + normal * minDistance;
          float dot = obj.vel.x * normal.x + obj.vel.y * normal.y;

          if (dot < 0.0f) {
            obj.vel.x -= 2.0f * dot * normal.x;
            obj.vel.y -= 2.0f * dot * normal.y;
          }
        }
      }
    }

    for (int i = 0; i < normalObjects.size(); ++i) { // normal objects
      for (int j = i + 1; j < normalObjects.size(); ++j) {
        auto& a = normalObjects[i];
        auto& b = normalObjects[j];

        float dx = b.pos.x - a.pos.x;
        float dy = b.pos.y - a.pos.y;
        float minDistance = a.radius + b.radius;
        float distanceSquared = dx * dx + dy * dy;

        if (distanceSquared <= minDistance * minDistance) {
          float distance = std::sqrt(distanceSquared);
          sf::Vector2f normal;

          if (distance > 0.0f) normal = sf::Vector2f(dx / distance, dy / distance);
          else normal = sf::Vector2f(1.0f, 0.0f);

          float overlap = minDistance - distance;
          a.pos -= normal * (overlap / 2.0f);
          b.pos += normal * (overlap / 2.0f);
          float dot =(a.vel.x - b.vel.x) * normal.x + (a.vel.y - b.vel.y) * normal.y;

          if (dot > 0.0f) {
            a.vel.x -= dot * normal.x;
            a.vel.y -= dot * normal.y;

            b.vel.x += dot * normal.x;
            b.vel.y += dot * normal.y;
          }
        }
      }
    }
  }

  void updateFastObjects(float dt) {
    for (auto& proj : fastObjects) {
      proj.pos += proj.vel * dt;

      for (auto& obstacle : staticObjects) {
        float dx = proj.pos.x - obstacle.pos.x;
        float dy = proj.pos.y - obstacle.pos.y;
        float minDistance = proj.radius + obstacle.radius;
        float realDistance = dx * dx + dy * dy;

        if (realDistance <= minDistance * minDistance) {
          float distance = std::sqrt(realDistance);
          sf::Vector2f normal;
          if (distance > 0.0f) normal = sf::Vector2f(dx / distance, dy / distance); // normalised normal :)
          else normal = sf::Vector2f(1.0f, 0.0f);
          proj.pos = obstacle.pos + normal * minDistance;
          float dot = proj.vel.x * normal.x + proj.vel.y * normal.y; // dot product of speed and normal
          if (dot < 0.0f) {
            proj.vel.x -= 2.0f * dot * normal.x;
            proj.vel.y -= 2.0f * dot * normal.y;
          }
        }
      }
    }
  }


  int step(bool multiRate) {
    updateNormalObjects();
    if (!multiRate) {
      updateFastObjects(Constants::DT_60);
      return 0;
    }
    else {
      for (int i = 0; i < 4; ++i) updateFastObjects(Constants::DT_240);
      return 4;
    }
  }

  void drawCircle(sf::RenderWindow& window, sf::Vector2f pos, float radius, sf::Color color) {
    sf::CircleShape circle(radius);
    circle.setOrigin(sf::Vector2f(radius, radius));
    circle.setPosition(pos);
    circle.setFillColor(color);
    window.draw(circle);
}

  void draw(sf::RenderWindow& window) {
    for (auto& obj : staticObjects) drawCircle(window, obj.pos, obj.radius, sf::Color(56, 102, 65));
    for (auto& obj : normalObjects) drawCircle(window, obj.pos, obj.radius, sf::Color(167, 201, 87));
    for (auto& obj : fastObjects) drawCircle(window, obj.pos, obj.radius, sf::Color(188, 71, 73));
  }

}
