#include "menu.h"

#include <imgui.h>

#include "features/fullbright/fullbright.h"
#include "features/no_recoil/no_recoil.h"
#include "features/no_spread/no_spread.h"
#include "features/rapid_fire/rapid_fire.h"
#include "features/triggerbot/triggerbot.h"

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
  static bool fullbright_failed = false;
  bool recoil = no_recoil_enabled();
  if (ImGui::Checkbox("No recoil / knockback", &recoil))
    set_no_recoil(recoil);
  PatchToggle("No spread", no_spread_enabled, set_no_spread, spread_failed);
  bool trigger = triggerbot_enabled();
  if (ImGui::Checkbox("Triggerbot", &trigger))
    set_triggerbot(trigger);
  bool rapid_fire = rapid_fire_enabled();
  if (ImGui::Checkbox("Rapid fire", &rapid_fire))
    set_rapid_fire(rapid_fire);
  PatchToggle("Fullbright", fullbright_enabled, set_fullbright,
              fullbright_failed);
}

void Menu::Draw() {
  ImGui::SetNextWindowPos(ImVec2(380, 10), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(300, 160), ImGuiCond_FirstUseEver);

  if (ImGui::Begin("Features"))
    DrawFeatures();
  ImGui::End();
}
