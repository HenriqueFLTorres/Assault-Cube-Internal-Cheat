#pragma once
#include <numbers>

constexpr float degrees(float radians) {
  return radians * (180.0f / std::numbers::pi_v<float>);
}
