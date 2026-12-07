#include "fullbright.h"

#include "patch.h"
#include "structs.h"

namespace {

Patch<6> patch(Offsets::texEnvModulate, {0xC7, 0x07, 0x00, 0x21, 0x00, 0x00},
               {0xC7, 0x07, 0x01, 0x1E, 0x00, 0x00});

} // namespace

bool set_fullbright(bool enabled) {
  if (!enabled) {
    patch.Restore();
    return true;
  }
  return patch.Apply();
}

bool fullbright_enabled() { return patch.IsApplied(); }
