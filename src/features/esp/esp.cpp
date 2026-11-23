#include "esp.h"

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>
#include <optional>
#include <string>

#include "game.h"

namespace {

constexpr ImU32 COLOR_HEALTHY = IM_COL32(50, 168, 82, 255);
constexpr ImU32 COLOR_INJURED = IM_COL32(255, 218, 36, 255);
constexpr ImU32 COLOR_CRITICAL = IM_COL32(255, 0, 0, 255);

constexpr float MIN_CLIP_W = 0.1f;
constexpr float BOX_ROUNDING = 2.0f;
constexpr float NAME_GAP = 2.0f;
constexpr float HEALTH_GAP = 4.0f;
constexpr int CIRCLE_SAMPLES = 8;

struct Box {
  ImVec2 min;
  ImVec2 max;
};

constexpr ImU32 health_color(int health) {
  if (health >= 70)
    return COLOR_HEALTHY;
  if (health >= 40)
    return COLOR_INJURED;
  return COLOR_CRITICAL;
}

std::optional<ImVec2> world_to_screen(const Vector3 &pos) {
  const ViewMatrix matrix = Game::GetViewMatrix();
  const float *m = matrix.m;
  float clip_x = pos.x * m[0] + pos.y * m[4] + pos.z * m[8] + m[12];
  float clip_y = pos.x * m[1] + pos.y * m[5] + pos.z * m[9] + m[13];
  float clip_w = pos.x * m[3] + pos.y * m[7] + pos.z * m[11] + m[15];

  if (clip_w < MIN_CLIP_W)
    return std::nullopt;

  float ndc_x = clip_x / clip_w;
  float ndc_y = clip_y / clip_w;
  ImVec2 display = ImGui::GetIO().DisplaySize;
  return ImVec2((ndc_x + 1.0f) * 0.5f * display.x,
                (1.0f - ndc_y) * 0.5f * display.y);
}

std::optional<Box> compute_bounding_box(const Vector3 &feet, float radius,
                                        const Vector3 &head) {
  auto head_screen = world_to_screen(head);
  auto feet_screen = world_to_screen(feet);
  if (!head_screen || !feet_screen)
    return std::nullopt;

  float min_x = std::numeric_limits<float>::max();
  float max_x = std::numeric_limits<float>::lowest();
  bool any_sample_visible = false;

  for (int i = 0; i < CIRCLE_SAMPLES; ++i) {
    float angle = 2.0f * std::numbers::pi_v<float> * i / CIRCLE_SAMPLES;
    Vector3 sample = feet + Vector3{radius * std::cos(angle),
                                    radius * std::sin(angle), 0.0f};
    if (auto sample_screen = world_to_screen(sample)) {
      min_x = std::min(min_x, sample_screen->x);
      max_x = std::max(max_x, sample_screen->x);
      any_sample_visible = true;
    }
  }

  if (!any_sample_visible)
    return std::nullopt;

  return Box{ImVec2(min_x, head_screen->y), ImVec2(max_x, feet_screen->y)};
}

void draw_player(ImDrawList *draw, const Player &player) {
  Vector3 head = player.headOrigin + Vector3{0.0f, 0.0f, player.aboveEye};
  auto box = compute_bounding_box(player.origin, player.radius, head);
  if (!box)
    return;

  draw->AddRect(box->min, box->max, IM_COL32_WHITE, BOX_ROUNDING);

  ImVec2 name_size = ImGui::CalcTextSize(player.name);
  draw->AddText(ImVec2((box->min.x + box->max.x - name_size.x) / 2,
                       box->min.y - name_size.y - NAME_GAP),
                IM_COL32_WHITE, player.name);

  draw->AddText(ImVec2(box->max.x + HEALTH_GAP, box->min.y),
                health_color(player.stats.health),
                std::to_string(player.stats.health).c_str());
}

} // namespace

void draw_esp() {
  Player **players = Game::PlayerList();
  if (!players)
    return;

  ImDrawList *draw = ImGui::GetBackgroundDrawList();
  int player_count = Game::PlayerCount();
  for (int i = 0; i < player_count; ++i) {
    Player *player = players[i];
    if (player && player->stats.health > 0)
      draw_player(draw, *player);
  }
}
