#include "rapid_fire.h"

#include "game.h"

namespace {

bool enabled = false;

} // namespace

void set_rapid_fire(bool value) { enabled = value; }

bool rapid_fire_enabled() { return enabled; }

void run_rapid_fire() {
  if (enabled && game.in_game && game.local_player.isAttacking)
    game.ResetRifleCooldown();
}
