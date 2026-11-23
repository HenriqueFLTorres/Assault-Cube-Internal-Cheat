#pragma once
#include <cmath>
#include <numbers>

constexpr float degrees(float radians) {
  return radians * (180.0f / std::numbers::pi_v<float>);
}

inline float wrap_degrees(float angle) { return std::remainder(angle, 360.0f); }
