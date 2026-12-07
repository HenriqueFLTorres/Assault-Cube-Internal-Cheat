#pragma once
#include <cstddef>
#include <cstdint>

struct Offsets {
  static constexpr uintptr_t localPlayer = 0x58AC00;
  static constexpr uintptr_t playerCount = 0x58AC0C;
  static constexpr uintptr_t playerList = 0x58AC04;
  static constexpr uintptr_t viewMatrix = 0x57DFD0;
  static constexpr uintptr_t gameMode = 0x58ABF8;
  static constexpr uintptr_t currentMillis = 0x57F10C;

  static constexpr uintptr_t raycubelos = 0x4C18E0;
  static constexpr uintptr_t playerInCrosshair = 0x4CC890;
  static constexpr uintptr_t attackPhysicsSpreadJump = 0x4C8C51;
};

struct Vector2 {
  float x;
  float y;
};

struct Vector3 {
  float x;
  float y;
  float z;
};

Vector3 operator+(const Vector3 &a, const Vector3 &b);
Vector3 operator-(const Vector3 &a, const Vector3 &b);

// Column-major OpenGL model-view-projection matrix
struct ViewMatrix {
  float m[16];
};

struct Weapon {
  char pad_0000[4];
  int WeaponIndex;
  struct Player *Owner;
  struct GunInfo *info;
  struct AmmoMags *AmmoMags;
  struct CurrentMag *CurrentMag;
  char pad_0018[4];
  int shotsCount;
};

struct GunInfo {
  char pad_0000[0x54];
  short recoil;
  char pad_0056[6];
  short recoilIncrease;
  short recoilBase;
  short maxRecoil;
  short recoilBackFade;
};

struct CurrentMag {
  int ammo;
};

struct AmmoMags {
  int ammoInMags;
  char pad_0004[32];
  int currentAmmo;
};

struct Stats {
  int pad[1];
  int health;
  int armor;
};

struct Player {
  char pad[4];
  Vector3 headOrigin;
  Vector3 vel;
  Vector3 vel2;
  Vector3 origin;
  Vector3 view;
  float punch;
  char pad_0044[4];
  int YVelMaybe;
  float radius;
  float eyeHeight;
  float maxEyeHeight;
  float aboveEye;
  bool N000003BA;
  bool isInGround;
  char pad_005E[7];
  bool isIdle;
  bool isScoping;
  bool N000003CA;
  int lastJumpFrame;
  char pad_006C[120];
  int lastVisibleMillis;
  Stats stats;
  char pad_00F4[112];
  int rifleCooldown;
  char pad_0168[156];
  bool isAttacking;
  char name[16];
  char pad_0215[247];
  int team;
  char pad_0310[84];
  struct Weapon *Weapon;
};

// Unmapped Player offsets:
//   State/Alive = 0x76 (byte)
//   Frags = 0x1DC  Flags = 0x1E0  Deaths = 0x1E4  Role = 0x200

static_assert(sizeof(void *) == 4, "Build as x86 (Win32), not x64");

static_assert(offsetof(Player, headOrigin) == 0x4, "Player::headOrigin");
static_assert(offsetof(Player, vel) == 0x10, "Player::vel");
static_assert(offsetof(Player, origin) == 0x28, "Player::origin");
static_assert(offsetof(Player, view) == 0x34, "Player::view");
static_assert(offsetof(Player, radius) == 0x4C, "Player::radius");
static_assert(offsetof(Player, eyeHeight) == 0x50, "Player::eyeHeight");
static_assert(offsetof(Player, aboveEye) == 0x58, "Player::aboveEye");
static_assert(offsetof(Player, isScoping) == 0x66, "Player::isScoping");
static_assert(offsetof(Player, lastVisibleMillis) == 0xE4,
              "Player::lastVisibleMillis");
static_assert(offsetof(Player, stats) + offsetof(Stats, health) == 0xEC,
              "health");
static_assert(offsetof(Player, stats) + offsetof(Stats, armor) == 0xF0,
              "armor");
static_assert(offsetof(Player, rifleCooldown) == 0x164, "Player::rifleCooldown");
static_assert(offsetof(Player, isAttacking) == 0x204, "Player::isAttacking");
static_assert(offsetof(Player, name) == 0x205, "Player::name");
static_assert(offsetof(Player, team) == 0x30C, "Player::team");
static_assert(offsetof(Player, Weapon) == 0x364, "Player::Weapon");

static_assert(offsetof(Weapon, Owner) == 0x8, "Weapon::Owner");
static_assert(offsetof(Weapon, info) == 0xC, "Weapon::info");
static_assert(offsetof(Weapon, AmmoMags) == 0x10, "Weapon::AmmoMags");
static_assert(offsetof(GunInfo, recoil) == 0x54, "GunInfo::recoil");
static_assert(offsetof(GunInfo, maxRecoil) == 0x60, "GunInfo::maxRecoil");
static_assert(offsetof(Weapon, CurrentMag) == 0x14, "Weapon::CurrentMag");
static_assert(offsetof(Weapon, shotsCount) == 0x1C, "Weapon::shotsCount");
static_assert(offsetof(AmmoMags, currentAmmo) == 0x24, "AmmoMags::currentAmmo");
