#include "aimbot.h"

#include <cmath>
#include <optional>

#include "game.h"
#include "math_utils.h"

namespace {

constexpr int AIM_KEY = VK_RBUTTON;
constexpr float MAX_FOV = 30.0f;

struct Angles {
  float yaw;
  float pitch;
};

Angles direction_to_angles(const Vector3 &delta) {
  float horizontal_dist = std::hypot(delta.x, delta.y);
  return {degrees(std::atan2(-delta.x, delta.y)) + 180.0f,
          degrees(std::atan2(delta.z, horizontal_dist))};
}

std::optional<Angles> find_best_target() {
  const Player &local = game.local_player;
  if (local.stats.health <= 0)
    return std::nullopt;

  std::optional<Angles> best;
  float best_fov = MAX_FOV;

  for (const Player &player : game.players) {
    if (player.stats.health <= 0 || !game.IsEnemy(player) ||
        !game.IsVisible(player))
      continue;

    Angles angles = direction_to_angles(player.headOrigin - local.headOrigin);
    float yaw_diff = wrap_degrees(angles.yaw - local.view.x);
    float pitch_diff = angles.pitch - local.view.y;
    float fov = std::hypot(yaw_diff, pitch_diff);

    if (fov < best_fov) {
      best_fov = fov;
      best = angles;
    }
  }

  return best;
}

} // namespace

void run_aimbot() {
  if (!game.in_game || !(GetAsyncKeyState(AIM_KEY) & 0x8000))
    return;

  if (auto angles = find_best_target())
    game.SetViewAngles(angles->yaw, angles->pitch);
}
