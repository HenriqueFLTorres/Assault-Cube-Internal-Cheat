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
