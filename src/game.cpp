#include "game.h"

#include <cstdint>

template <typename T> static T Read(uintptr_t address) {
  return *reinterpret_cast<T *>(address);
}

void Game::Update() {
  players.clear();

  local_address = Read<Player *>(Offsets::localPlayer);
  Player **list = Read<Player **>(Offsets::playerList);
  in_game = local_address && list;
  if (!in_game)
    return;

  local_player = *local_address;
  view_matrix = Read<ViewMatrix>(Offsets::viewMatrix);
  game_mode = Read<int>(Offsets::gameMode);
  current_millis = Read<int>(Offsets::currentMillis);

  int count = Read<int>(Offsets::playerCount);
  for (int i = 0; i < count; ++i) {
    if (Player *player = list[i])
      players.push_back(*player);
  }
}

bool Game::IsTeamMode() const {
  switch (game_mode) {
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

bool Game::IsEnemy(const Player &player) const {
  return !IsTeamMode() || player.team != local_player.team;
}

static bool RayCubeLos(const Vector3 &from, const Vector3 &to, float margin) {
  const Vector3 *pFrom = &from;
  const Vector3 *pTo = &to;
  bool visible;
#if defined(_MSC_VER) && !defined(__clang__)
  uintptr_t fn = Offsets::raycubelos;
  __asm {
    mov ecx, pFrom
    mov edx, pTo
    movss xmm2, margin
    call fn
    mov visible, al
  }
#else
  register float m asm("xmm2") = margin;
  asm volatile("call *%[fn]"
               : "=a"(visible), "+c"(pFrom), "+d"(pTo), "+x"(m)
               : [fn] "r"(Offsets::raycubelos)
               : "xmm0", "xmm1", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7",
                 "memory", "cc");
#endif
  return visible;
}

bool Game::IsVisible(const Player &player) const {
  return RayCubeLos(local_player.headOrigin, player.headOrigin, 0.0f);
}

void Game::SetViewAngles(float yaw, float pitch) const {
  if (!local_address)
    return;
  local_address->view.x = yaw;
  local_address->view.y = pitch;
}

void Game::ResetRifleCooldown() const {
  if (local_address)
    local_address->rifleCooldown = 0;
}

HWND Game::FindMainWindow() {
  HWND result = nullptr;
  EnumWindows(
      [](HWND hwnd, LPARAM lParam) -> BOOL {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid != GetCurrentProcessId() || hwnd == GetConsoleWindow() ||
            !IsWindowVisible(hwnd) || GetWindow(hwnd, GW_OWNER))
          return TRUE;
        *reinterpret_cast<HWND *>(lParam) = hwnd;
        return FALSE;
      },
      reinterpret_cast<LPARAM>(&result));
  return result;
}
