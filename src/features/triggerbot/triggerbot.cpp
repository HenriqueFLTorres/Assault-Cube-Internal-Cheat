#include "triggerbot.h"

#include <Windows.h>

#include "game.h"

namespace {

bool enabled = false;
bool firing = false;

bool target_in_crosshair() {
  const Player *target = game.PlayerInCrosshair();
  return target && target->stats.health > 0 && game.IsEnemy(*target);
}

void release() {
  if (firing && !(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
    game.SetAttacking(false);
  firing = false;
}

} // namespace

void set_triggerbot(bool value) {
  enabled = value;
  if (!enabled)
    release();
}

bool triggerbot_enabled() { return enabled; }

void run_triggerbot() {
  if (!enabled || !game.in_game || game.local_player.stats.health <= 0) {
    release();
    return;
  }

  if (target_in_crosshair()) {
    game.SetAttacking(true);
    firing = true;
  } else {
    release();
  }
}
