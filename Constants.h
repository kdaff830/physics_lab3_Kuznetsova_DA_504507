
#pragma once

namespace Constants {

  constexpr unsigned WINDOW_WIDTH = 900;
  constexpr unsigned WINDOW_HEIGHT = 600;

  constexpr float DT_60 = 1.0f / 60.0f;
  constexpr float DT_240 = 1.0f / 240.0f;

  constexpr float SPEED = 2000.0f;
  constexpr float RADIUS = 8.0f;
  constexpr float MASS = 1.0f;
  constexpr float RESTITUTION = 1.0f;

  constexpr float WALL_LEFT = 510.0f;
  constexpr float WALL_RIGHT = 520.0f;
  constexpr float WALL_TOP = 100.0f;
  constexpr float WALL_BOTTOM = 500.0f;

  constexpr float START_X = 100.0f;
  constexpr float START_Y = 300.0f;

  constexpr int NORMAL_COUNT = 30;
  constexpr int STATIC_COUNT = 5;
  constexpr int FAST_COUNT = 5;

  constexpr float NORMAL_RADIUS = 6.0f;
  constexpr float STATIC_RADIUS = 12.0f;
  constexpr float FAST_RADIUS = 4.0f;

  constexpr float FAST_SPEED = 2000.0f;

}
