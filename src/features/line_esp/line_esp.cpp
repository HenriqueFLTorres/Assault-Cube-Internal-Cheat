#include "line_esp.h"

#include <imgui.h>

#include "game.h"
#include "render_utils.h"

namespace {

constexpr ImU32 ENEMY_COLOR = IM_COL32(255, 0, 0, 160);
constexpr ImU32 TEAM_COLOR = IM_COL32(0, 255, 0, 120);
constexpr int HIDDEN_ALPHA = 60;
constexpr float LINE_THICKNESS = 1.0f;

} // namespace

void draw_line_esp() {
  if (!game.in_game)
    return;

  ImVec2 display = ImGui::GetIO().DisplaySize;
  ImVec2 origin(display.x / 2.0f, display.y);
  ImDrawList *draw_list = ImGui::GetBackgroundDrawList();

  for (const Player &player : game.players) {
    if (player.stats.health <= 0)
      continue;

    auto position = world_to_screen(player.origin);
    if (!position)
      continue;

    ImU32 color = game.IsEnemy(player) ? ENEMY_COLOR : TEAM_COLOR;
    if (!game.IsVisible(player))
      color = with_alpha(color, HIDDEN_ALPHA);

    draw_list->AddLine(origin, *position, color, LINE_THICKNESS);
  }
}
