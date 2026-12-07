#include "render_utils.h"

#include "game.h"

namespace {

constexpr float MIN_CLIP_W = 0.1f;

} // namespace

std::optional<ImVec2> world_to_screen(const Vector3 &pos) {
  const float *m = game.view_matrix.m;
  float clip_x = pos.x * m[0] + pos.y * m[4] + pos.z * m[8] + m[12];
  float clip_y = pos.x * m[1] + pos.y * m[5] + pos.z * m[9] + m[13];
  float clip_w = pos.x * m[3] + pos.y * m[7] + pos.z * m[11] + m[15];

  if (clip_w < MIN_CLIP_W)
    return std::nullopt;

  float ndc_x = clip_x / clip_w;
  float ndc_y = clip_y / clip_w;
  ImVec2 display = ImGui::GetIO().DisplaySize;
  return ImVec2((ndc_x + 1.0f) * 0.5f * display.x,
                (1.0f - ndc_y) * 0.5f * display.y);
}
