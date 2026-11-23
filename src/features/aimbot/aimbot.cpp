#include "aimbot.h"

#include <cmath>
#include <limits>

#include "game.h"
#include "math_utils.h"

namespace {

constexpr int AIM_KEY = VK_RBUTTON;

struct Angles {
  float yaw;
  float pitch;
};

Angles direction_to_angles(const Vector3 &delta) {
  float horizontal_dist = std::hypot(delta.x, delta.y);
  return {degrees(std::atan2(-delta.x, delta.y)) + 180.0f,
          degrees(std::atan2(delta.z, horizontal_dist))};
}

const Player *find_closest_target() {
  const Player &local = game.local_player;
  const Player *closest = nullptr;
  float closest_distance = std::numeric_limits<float>::max();

  for (const Player &player : game.players) {
    if (player.stats.health <= 0 || !game.IsEnemy(player))
      continue;

    Vector3 relative_pos = player.origin - local.origin;
    float distance = std::hypot(relative_pos.x, relative_pos.y);

    if (distance < closest_distance) {
      closest_distance = distance;
      closest = &player;
    }
  }

  return closest;
}

}

void run_aimbot() {
  if (!game.in_game || !(GetAsyncKeyState(AIM_KEY) & 0x8000))
    return;

  const Player *target = find_closest_target();
  if (!target)
    return;

  Angles angles =
      direction_to_angles(target->headOrigin - game.local_player.headOrigin);
  game.SetViewAngles(angles.yaw, angles.pitch);
}
