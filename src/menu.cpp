#include "menu.h"

#include <imgui.h>

#include "features/no_recoil/no_recoil.h"
#include "features/no_spread/no_spread.h"
#include "features/triggerbot/triggerbot.h"
#include "game.h"

static void DrawEntityList() {
  if (!game.in_game) {
    ImGui::TextUnformatted("Not in a game");
    return;
  }

  constexpr ImGuiTableFlags flags = ImGuiTableFlags_Borders |
                                    ImGuiTableFlags_RowBg |
                                    ImGuiTableFlags_SizingStretchProp;
  if (!ImGui::BeginTable("players", 3, flags))
    return;

  ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed);
  ImGui::TableSetupColumn("Name");
  ImGui::TableSetupColumn("Health", ImGuiTableColumnFlags_WidthFixed);
  ImGui::TableHeadersRow();

  int row = 0;
  for (const Player &player : game.players) {
    ImGui::TableNextRow();
    ImGui::TableNextColumn();
    ImGui::Text("%d", ++row);
    ImGui::TableNextColumn();
    ImGui::TextUnformatted(player.name);
    ImGui::TableNextColumn();
    ImGui::Text("%d", player.stats.health);
  }

  ImGui::EndTable();
}

static void PatchToggle(const char *label, bool (*is_enabled)(),
                        bool (*set_enabled)(bool), bool &failed) {
  bool enabled = is_enabled();
  if (ImGui::Checkbox(label, &enabled))
    failed = !set_enabled(enabled);
  if (failed) {
    ImGui::SameLine();
    ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                       "patch failed (game version?)");
  }
}

static void DrawFeatures() {
  static bool spread_failed = false;
  bool recoil = no_recoil_enabled();
  if (ImGui::Checkbox("No recoil / knockback", &recoil))
    set_no_recoil(recoil);
  PatchToggle("No spread", no_spread_enabled, set_no_spread, spread_failed);
  bool trigger = triggerbot_enabled();
  if (ImGui::Checkbox("Triggerbot", &trigger))
    set_triggerbot(trigger);
}

void Menu::Draw() {
  ImGui::SetNextWindowSize(ImVec2(360, 280), ImGuiCond_FirstUseEver);
  if (ImGui::Begin("Entity List"))
    DrawEntityList();
  ImGui::End();

  ImGui::SetNextWindowPos(ImVec2(380, 10), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(300, 120), ImGuiCond_FirstUseEver);

  if (ImGui::Begin("Features"))
    DrawFeatures();
  ImGui::End();
}
