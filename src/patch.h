#pragma once
#include <Windows.h>

#include <array>
#include <cstdint>
#include <cstring>

template <size_t N> class Patch {
public:
  using Bytes = std::array<uint8_t, N>;

  Patch(uintptr_t address, const Bytes &expected, const Bytes &patched)
      : address_(address), expected_(expected), patched_(patched) {}

  bool Apply() {
    if (applied_)
      return true;
    if (std::memcmp(reinterpret_cast<void *>(address_), expected_.data(), N))
      return false;
    Write(patched_);
    applied_ = true;
    return true;
  }

  void Restore() {
    if (!applied_)
      return;
    Write(expected_);
    applied_ = false;
  }

  bool IsApplied() const { return applied_; }

private:
  void Write(const Bytes &bytes) const {
    void *target = reinterpret_cast<void *>(address_);
    DWORD old_protect;
    VirtualProtect(target, N, PAGE_EXECUTE_READWRITE, &old_protect);
    std::memcpy(target, bytes.data(), N);
    VirtualProtect(target, N, old_protect, &old_protect);
    FlushInstructionCache(GetCurrentProcess(), target, N);
  }

  uintptr_t address_;
  Bytes expected_;
  Bytes patched_;
  bool applied_ = false;
};
