#pragma once
#include <Windows.h>

#include <vector>

#include "structs.h"

struct Game {
  bool in_game = false;
  int game_mode = 0;
  int current_millis = 0;
  Player local_player{};
  std::vector<Player> players;
  ViewMatrix view_matrix{};

  void Update();
  bool IsTeamMode() const;
  bool IsEnemy(const Player &player) const;
  bool IsVisible(const Player &player) const;
  void SetViewAngles(float yaw, float pitch) const;
  void ResetRifleCooldown() const;
  GunInfo *CurrentGunInfo() const;
  const Player *PlayerInCrosshair() const;
  void SetAttacking(bool attacking) const;

  static HWND FindMainWindow();

private:
  Player *local_address = nullptr;
};

inline Game game;
