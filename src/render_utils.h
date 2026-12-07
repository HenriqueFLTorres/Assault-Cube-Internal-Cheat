#pragma once
#include <imgui.h>

#include <optional>

#include "structs.h"

std::optional<ImVec2> world_to_screen(const Vector3 &pos);

constexpr ImU32 with_alpha(ImU32 color, int alpha) {
  return (color & ~IM_COL32_A_MASK) |
         (static_cast<ImU32>(alpha) << IM_COL32_A_SHIFT);
}
