#include "no_recoil.h"

#include <vector>

#include "game.h"

namespace {

struct SavedGunInfo {
  GunInfo *info;
  short recoil;
  short maxRecoil;
};

bool enabled = false;
std::vector<SavedGunInfo> originals;

void restore_all() {
  for (const SavedGunInfo &saved : originals) {
    saved.info->recoil = saved.recoil;
    saved.info->maxRecoil = saved.maxRecoil;
  }
  originals.clear();
}

bool is_saved(const GunInfo *info) {
  for (const SavedGunInfo &saved : originals)
    if (saved.info == info)
      return true;
  return false;
}

} // namespace

void set_no_recoil(bool value) {
  enabled = value;
  if (!enabled)
    restore_all();
}

bool no_recoil_enabled() { return enabled; }

void run_no_recoil() {
  if (!enabled || !game.in_game)
    return;

  GunInfo *info = game.CurrentGunInfo();
  if (!info)
    return;

  if (!is_saved(info))
    originals.push_back({info, info->recoil, info->maxRecoil});
  info->recoil = 0;
  info->maxRecoil = 0;
}
