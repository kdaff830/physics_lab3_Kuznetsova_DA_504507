
#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include "Constants.h"

namespace CCD {
  void reset();
  void discreteStep();
  void ccdStep();
  void draw(sf::RenderWindow& window);
}

namespace MultiRate {
  void reset();
  int step(bool multiRate);
  void draw(sf::RenderWindow& window);
}

enum class Mode {Discrete, CCD, Rate60, Rate240};

int main() {
  sf::RenderWindow window(sf::VideoMode({Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT}), "Physics lab 3! And New Year is coming!");
  window.setFramerateLimit(60);
  sf::Font font;
  if (!font.openFromFile("font.ttf")) return 1;
  sf::Text modeText(font);
  modeText.setCharacterSize(24);
  modeText.setFillColor(sf::Color(188, 71, 73));
  modeText.setPosition(sf::Vector2f(20.0f, 550.0f));
  Mode mode = Mode::Discrete;
  bool paused = false;
  CCD::reset();
  MultiRate::reset();
  sf::Clock clock;
  float accumulator = 0.0f;
  int frameCount = 0;
  float totalPhysicsMs = 0.0f;
  int totalSubsteps = 0;

  while (window.isOpen()) {
    const float frameTime = clock.restart().asSeconds();
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) window.close();

      if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) window.close();
        if (key->code == sf::Keyboard::Key::Space) paused = !paused;
        if (key->code == sf::Keyboard::Key::R) {
          CCD::reset();
          MultiRate::reset();
          accumulator = 0.0f;
        }

        if (key->code == sf::Keyboard::Key::Num1) {
          mode = Mode::Discrete;
          CCD::reset();
          frameCount = 0;
          totalPhysicsMs = 0.0f;
          totalSubsteps = 0;
        }
        if (key->code == sf::Keyboard::Key::Num2) {
          mode = Mode::CCD;
          CCD::reset();
          frameCount = 0;
          totalPhysicsMs = 0.0f;
          totalSubsteps = 0;
        }

        if (key->code == sf::Keyboard::Key::Num3) {
          mode = Mode::Rate60;
          MultiRate::reset();
          frameCount = 0;
          totalPhysicsMs = 0.0f;
          totalSubsteps = 0;
        }

        if (key->code == sf::Keyboard::Key::Num4) {
          mode = Mode::Rate240;
          MultiRate::reset();
          frameCount = 0;
          totalPhysicsMs = 0.0f;
          totalSubsteps = 0;
        }
      }
      if (mode == Mode::Discrete) modeText.setString("Mode: Discrete");
      else if (mode == Mode::CCD) modeText.setString("Mode: CCD");
      else if (mode == Mode::Rate60) modeText.setString("Mode: Multi-rate 60 Hz");
      else if (mode == Mode::Rate240) modeText.setString("Mode: Multi-rate 240 Hz");
    }

    float physicsMsThisFrame = 0.0f;
    int substepsThisFrame = 0;

    if (!paused) {
      accumulator += frameTime;

      while (accumulator >= Constants::DT_60) {
        auto start = std::chrono::steady_clock::now();
        if (mode == Mode::Discrete) CCD::discreteStep();
        else if (mode == Mode::CCD) CCD::ccdStep();
        else if (mode == Mode::Rate60) MultiRate::step(false);
        else if (mode == Mode::Rate240) substepsThisFrame += MultiRate::step(true);
        auto end = std::chrono::steady_clock::now();
        physicsMsThisFrame += std::chrono::duration<float, std::milli>(end - start).count();
        accumulator -= Constants::DT_60;
      }
    }

    totalPhysicsMs += physicsMsThisFrame;
    totalSubsteps += substepsThisFrame;
    frameCount++;

    if (frameCount == 60) {
      std::cout << "Physics time: " << totalPhysicsMs / 60.0f << " ms/frame, 240Hz steps: " << totalSubsteps / 60.0f << std::endl;
      frameCount = 0;
      totalPhysicsMs = 0.0f;
      totalSubsteps = 0;
    }

    window.clear(sf::Color(242, 232, 207));
    if (mode == Mode::Discrete || mode == Mode::CCD) CCD::draw(window);
    else MultiRate::draw(window);
    window.draw(modeText);
    window.display();
  }
  return 0;
}
