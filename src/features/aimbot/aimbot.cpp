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

Player *find_closest_target(const Player &local) {
  Player **players = Game::PlayerList();
  if (!players)
    return nullptr;

  bool team_mode = Game::IsTeamMode();
  Player *closest = nullptr;
  float closest_distance = std::numeric_limits<float>::max();

  int player_count = Game::PlayerCount();
  for (int i = 0; i < player_count; ++i) {
    Player *player = players[i];
    if (!player || player->stats.health <= 0)
      continue;
    if (team_mode && player->team == local.team)
      continue;

    Vector3 relative_pos = player->origin - local.origin;
    float distance = std::hypot(relative_pos.x, relative_pos.y);

    if (distance < closest_distance) {
      closest_distance = distance;
      closest = player;
    }
  }

  return closest;
}

}

void run_aimbot() {
  if (!(GetAsyncKeyState(AIM_KEY) & 0x8000))
    return;

  Player *local = Game::LocalPlayer();
  if (!local)
    return;

  Player *target = find_closest_target(*local);
  if (!target)
    return;

  Angles angles = direction_to_angles(target->headOrigin - local->headOrigin);
  local->view.x = angles.yaw;
  local->view.y = angles.pitch;
}
