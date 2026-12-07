#include "radar.h"

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <numbers>

#include "game.h"
#include "math_utils.h"

namespace {

constexpr ImVec2 WINDOW_POS(10.0f, 10.0f);
constexpr float WINDOW_ROUNDING = 8.0f;
constexpr float WINDOW_BG_ALPHA = 0.75f;

constexpr float RADAR_SIZE = 200.0f;
constexpr float RADAR_HALF = RADAR_SIZE / 2.0f;
constexpr float RADAR_SCALE = 1.0f;
constexpr float RING_RADIUS = RADAR_HALF / 2.0f;
constexpr float RING_ROUNDING = 4.0f;
constexpr float VIEW_FOV = 90.0f;

constexpr float DOT_RADIUS = 3.0f;
constexpr float EDGE_DOT_RADIUS = 2.0f;

constexpr float EDGE_MARGIN = DOT_RADIUS + WINDOW_ROUNDING * 0.3f;
constexpr float ARROW_HALF_WIDTH = 3.0f;
constexpr float ARROW_LENGTH = 6.0f;
constexpr float ARROW_BASE_OFFSET = 1.0f;

constexpr float LABEL_FONT_SIZE = 12.0f;
constexpr float LABEL_PADDING = 2.0f;

constexpr ImU32 LOCAL_PLAYER_COLOR = IM_COL32(255, 255, 255, 255);
constexpr ImU32 TEAM_COLOR = IM_COL32(0, 255, 0, 255);
constexpr ImU32 ENEMY_COLOR = IM_COL32(255, 0, 0, 255);
constexpr ImU32 AXIS_COLOR = IM_COL32(255, 255, 255, 25);
constexpr ImU32 FOV_COLOR = IM_COL32(255, 255, 255, 20);
constexpr ImU32 LABEL_COLOR = IM_COL32(255, 255, 255, 200);
constexpr int HIDDEN_ALPHA = 110;
constexpr int EDGE_ALPHA = 160;

ImU32 with_alpha(ImU32 color, int alpha) {
  return (color & ~IM_COL32_A_MASK) |
         (static_cast<ImU32>(alpha) << IM_COL32_A_SHIFT);
}

ImVec2 offset(const ImVec2 &point, float x, float y) {
  return ImVec2(point.x + x, point.y + y);
}

void draw_background(ImDrawList *draw_list, const ImVec2 &min,
                     const ImVec2 &max, const ImVec2 &middle) {
  draw_list->AddLine(ImVec2(min.x, middle.y), ImVec2(max.x, middle.y),
                     AXIS_COLOR);
  draw_list->AddLine(ImVec2(middle.x, min.y), ImVec2(middle.x, max.y),
                     AXIS_COLOR);

  constexpr float up = -std::numbers::pi_v<float> / 2.0f;
  float half_fov = radians(VIEW_FOV) / 2.0f;
  draw_list->PathLineTo(middle);
  draw_list->PathArcTo(middle, RADAR_HALF - EDGE_MARGIN, up - half_fov,
                       up + half_fov);
  draw_list->PathFillConvex(FOV_COLOR);

  ImVec2 ring_min = offset(middle, -RING_RADIUS, -RING_RADIUS);
  ImVec2 ring_max = offset(middle, RING_RADIUS, RING_RADIUS);
  draw_list->AddRect(ring_min, ring_max, AXIS_COLOR, RING_ROUNDING);

  char label[16];
  std::snprintf(label, sizeof(label), "%.0fu", RING_RADIUS / RADAR_SCALE);
  ImGui::PushFont(nullptr, LABEL_FONT_SIZE);
  ImVec2 text_size = ImGui::CalcTextSize(label);
  draw_list->AddText(ImVec2(ring_max.x - text_size.x,
                            ring_min.y - text_size.y - LABEL_PADDING),
                     LABEL_COLOR, label);
  ImGui::PopFont();
}

void draw_player(ImDrawList *draw_list, const ImVec2 &middle, float x, float y,
                 const Player &player) {
  constexpr float limit = RADAR_HALF - EDGE_MARGIN;
  float overflow = std::max(std::abs(x), std::abs(y)) / limit;
  bool pinned = overflow > 1.0f;
  if (pinned) {
    x /= overflow;
    y /= overflow;
  }

  ImU32 color = game.IsEnemy(player) ? ENEMY_COLOR : TEAM_COLOR;
  if (pinned)
    color = with_alpha(color, EDGE_ALPHA);
  else if (!game.IsVisible(player))
    color = with_alpha(color, HIDDEN_ALPHA);

  draw_list->AddCircleFilled(offset(middle, x, y),
                             pinned ? EDGE_DOT_RADIUS : DOT_RADIUS, color);
}

void draw_local_player(ImDrawList *draw_list, const ImVec2 &middle) {
  draw_list->AddCircleFilled(middle, DOT_RADIUS, LOCAL_PLAYER_COLOR);
  draw_list->AddTriangleFilled(
      offset(middle, -ARROW_HALF_WIDTH, -ARROW_BASE_OFFSET),
      offset(middle, 0.0f, -ARROW_LENGTH),
      offset(middle, ARROW_HALF_WIDTH, -ARROW_BASE_OFFSET), LOCAL_PLAYER_COLOR);
}

} // namespace

void draw_radar() {
  if (!game.in_game)
    return;

  ImGui::SetNextWindowPos(WINDOW_POS, ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowBgAlpha(WINDOW_BG_ALPHA);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, WINDOW_ROUNDING);
  bool open = ImGui::Begin(
      "Radar", nullptr,
      ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse |
          ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar);
  ImGui::PopStyleVar(2);
  if (!open) {
    ImGui::End();
    return;
  }

  ImVec2 min = ImGui::GetCursorScreenPos();
  ImVec2 max = offset(min, RADAR_SIZE, RADAR_SIZE);
  ImVec2 middle = offset(min, RADAR_HALF, RADAR_HALF);
  ImGui::Dummy(ImVec2(RADAR_SIZE, RADAR_SIZE));

  ImDrawList *draw_list = ImGui::GetWindowDrawList();
  draw_background(draw_list, min, max, middle);

  const Player &local = game.local_player;
  float yaw = radians(local.view.x);
  float cos_yaw = std::cos(yaw);
  float sin_yaw = std::sin(yaw);

  for (const Player &player : game.players) {
    if (player.stats.health <= 0)
      continue;

    Vector3 relative = player.headOrigin - local.headOrigin;
    float x = (cos_yaw * relative.x + sin_yaw * relative.y) * RADAR_SCALE;
    float y = (-sin_yaw * relative.x + cos_yaw * relative.y) * RADAR_SCALE;
    draw_player(draw_list, middle, x, y, player);
  }

  draw_local_player(draw_list, middle);
  ImGui::End();
}
