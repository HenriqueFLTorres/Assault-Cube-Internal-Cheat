#include <Windows.h>
#include <cstdio>

#include "features/aimbot/aimbot.h"
#include "features/fullbright/fullbright.h"
#include "features/no_recoil/no_recoil.h"
#include "features/no_spread/no_spread.h"
#include "features/rapid_fire/rapid_fire.h"
#include "features/triggerbot/triggerbot.h"
#include "game.h"
#include "gui.h"
#include "overlay.h"

static bool KeyPressed(int key) { return (GetAsyncKeyState(key) & 1) != 0; }

static FILE *OpenConsole() {
  AllocConsole();
  SetConsoleTitleW(L"ac_internal");
  FILE *f = nullptr;
  freopen_s(&f, "CONOUT$", "w", stdout);
  return f;
}

static void CloseConsole(FILE *f) {
  if (f)
    fclose(f);
  FreeConsole();
}

static void Run() {
  std::printf("[*] Waiting for game window...\n");
  HWND gameWindow = nullptr;
  while (!(gameWindow = Game::FindMainWindow()))
    Sleep(100);
  std::printf("[+] Game window: %p\n", static_cast<void *>(gameWindow));

  Overlay overlay;
  if (!overlay.Create(gameWindow)) {
    std::printf("[!] Failed to create overlay\n");
    return;
  }

  Gui gui;
  if (!gui.Init(overlay)) {
    std::printf("[!] Failed to initialise ImGui\n");
    overlay.Destroy();
    return;
  }

  std::printf("[+] Ready. INSERT = menu, END = unload\n");

  while (!KeyPressed(VK_END) && overlay.PumpMessages()) {
    overlay.FollowTarget();
    if (!overlay.IsVisible()) {
      Sleep(50);
      continue;
    }

    if (KeyPressed(VK_INSERT))
      gui.Toggle();

    game.Update();
    run_aimbot();
    run_no_recoil();
    run_triggerbot();
    run_rapid_fire();

    if (overlay.BeginScene()) {
      gui.Render();
      overlay.EndScene();
    }
  }

  std::printf("[*] Unloading...\n");
  set_no_recoil(false);
  set_no_spread(false);
  set_triggerbot(false);
  set_fullbright(false);
  gui.Shutdown();
  overlay.Destroy();
}

DWORD WINAPI MainThread(LPVOID lpParam) {
  FILE *console = OpenConsole();
  std::printf("[+] Injected\n");

  Run();

  CloseConsole(console);
  FreeLibraryAndExitThread(static_cast<HMODULE>(lpParam), 0);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(hModule);
    if (HANDLE hThread =
            CreateThread(nullptr, 0, MainThread, hModule, 0, nullptr))
      CloseHandle(hThread);
  }
  return TRUE;
}
