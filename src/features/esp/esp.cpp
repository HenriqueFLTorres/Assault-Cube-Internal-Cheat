#include "esp.h"

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>
#include <optional>
#include <string>

#include "game.h"
#include "render_utils.h"

namespace {

constexpr ImU32 COLOR_HEALTHY = IM_COL32(50, 168, 82, 255);
constexpr ImU32 COLOR_INJURED = IM_COL32(255, 218, 36, 255);
constexpr ImU32 COLOR_CRITICAL = IM_COL32(255, 0, 0, 255);
constexpr ImU32 COLOR_VISIBLE = IM_COL32_WHITE;
constexpr ImU32 COLOR_HIDDEN = IM_COL32(128, 128, 128, 255);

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

  ImU32 box_color = game.IsVisible(player) ? COLOR_VISIBLE : COLOR_HIDDEN;
  draw->AddRect(box->min, box->max, box_color, BOX_ROUNDING);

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
  ImDrawList *draw = ImGui::GetBackgroundDrawList();
  for (const Player &player : game.players) {
    if (player.stats.health > 0)
      draw_player(draw, player);
  }
}
