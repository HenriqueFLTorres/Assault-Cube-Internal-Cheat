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

bool Game::IsVisible(const Player &player) const {
  constexpr int GRACE_MS = 50;
  return player.lastVisibleMillis >= current_millis - GRACE_MS;
}

void Game::SetViewAngles(float yaw, float pitch) const {
  if (!local_address)
    return;
  local_address->view.x = yaw;
  local_address->view.y = pitch;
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
