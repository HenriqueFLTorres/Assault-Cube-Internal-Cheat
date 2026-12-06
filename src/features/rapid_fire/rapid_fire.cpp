#include "rapid_fire.h"

#include "game.h"

void run_rapid_fire() {
  if (game.in_game && (GetAsyncKeyState(VK_LBUTTON) & 0x8000))
    game.ResetRifleCooldown();
}
