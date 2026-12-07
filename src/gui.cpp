#include "gui.h"

#include <imgui.h>
#include <imgui_impl_dx9.h>
#include <imgui_impl_win32.h>

#include "features/esp/esp.h"
#include "features/line_esp/line_esp.h"
#include "features/radar/radar.h"
#include "menu.h"
#include "overlay.h"

bool Gui::Init(Overlay &target) {
  overlay = &target;

  ImGui::CreateContext();
  ImGui::GetIO().IniFilename = nullptr;
  ImGui::StyleColorsDark();

  if (!ImGui_ImplWin32_Init(overlay->Handle()) ||
      !ImGui_ImplDX9_Init(overlay->Device())) {
    ImGui::DestroyContext();
    return false;
  }
  return true;
}

void Gui::Shutdown() {
  if (open)
    Toggle();
  ImGui_ImplDX9_Shutdown();
  ImGui_ImplWin32_Shutdown();
  ImGui::DestroyContext();
}

void Gui::BeginFrame() {
  ImGui_ImplDX9_NewFrame();
  ImGui_ImplWin32_NewFrame();
  ImGui::NewFrame();
}

void Gui::EndFrame() {
  ImGui::Render();
  ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
}

void Gui::Render() {
  BeginFrame();

  draw_esp();
  draw_radar();
  draw_line_esp();

  if (open)
    Menu::Draw();

  EndFrame();
}

void Gui::Toggle() {
  open = !open;
  overlay->SetInteractive(open);
}
