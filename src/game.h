#pragma once
#include <Windows.h>
#include <cstdint>

#include "structs.h"

namespace Game {

template <typename T> T Read(uintptr_t address) {
  return *reinterpret_cast<T *>(address);
}

inline Player *LocalPlayer() { return Read<Player *>(Offsets::localPlayer); }
inline Player **PlayerList() { return Read<Player **>(Offsets::playerList); }
inline int PlayerCount() { return Read<int>(Offsets::playerCount); }
inline ViewMatrix GetViewMatrix() { return Read<ViewMatrix>(Offsets::viewMatrix); }
inline int GameMode() { return Read<int>(Offsets::gameMode); }

inline bool IsTeamMode() {
  switch (GameMode()) {
  case 0:  // team deathmatch
  case 4:  // team survivor
  case 5:  // capture the flag
  case 7:  // bot team deathmatch
  case 11: // team one shot, one kill
  case 13: // hunt the flag
  case 14: // team keep the flag
  case 16: // team pistol frenzy
  case 17: // team last swiss standing
  case 20: // bot team survivor
  case 21: // bot team one shot, one kill
    return true;
  default:
    return false;
  }
}

inline HWND FindMainWindow() {
  HWND result = nullptr;
  EnumWindows(
      [](HWND hwnd, LPARAM lParam) -> BOOL {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid != GetCurrentProcessId() || hwnd == GetConsoleWindow() ||
            !IsWindowVisible(hwnd) ||
            GetWindow(hwnd, GW_OWNER))
          return TRUE;
        *reinterpret_cast<HWND *>(lParam) = hwnd;
        return FALSE;
      },
      reinterpret_cast<LPARAM>(&result));
  return result;
}

}
