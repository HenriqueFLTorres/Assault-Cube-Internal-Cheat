#include "no_spread.h"

#include "patch.h"
#include "structs.h"

namespace {

Patch<6> patch(Offsets::attackPhysicsSpreadJump,
               {0x0F, 0x8E, 0x99, 0x00, 0x00, 0x00},
               {0xE9, 0x9A, 0x00, 0x00, 0x00, 0x90});

} // namespace

bool set_no_spread(bool enabled) {
  if (!enabled) {
    patch.Restore();
    return true;
  }
  return patch.Apply();
}

bool no_spread_enabled() { return patch.IsApplied(); }
