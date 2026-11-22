#include "menu.h"

#include <imgui.h>

#include "game.h"

static void DrawEntityList() {
  Player **playerList = Game::PlayerList();
  if (!playerList) {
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

  int playerCount = Game::PlayerCount();
  for (int i = 0; i < playerCount; i++) {
    Player *player = playerList[i];
    if (!player)
      continue;

    ImGui::TableNextRow();
    ImGui::TableNextColumn();
    ImGui::Text("%d", i);
    ImGui::TableNextColumn();
    ImGui::TextUnformatted(player->name);
    ImGui::TableNextColumn();
    ImGui::Text("%d", player->stats.health);
  }

  ImGui::EndTable();
}

void Menu::Draw() {
  ImGui::SetNextWindowSize(ImVec2(360, 280), ImGuiCond_FirstUseEver);
  if (ImGui::Begin("Entity List"))
    DrawEntityList();
  ImGui::End();
}
