#pragma once
#include <cstdint>
#include <cstddef>

namespace Offsets {

// --- PlayerController (ветка 1, arm64) ---
constexpr ptrdiff_t Player_CharacterBiped      = 0x30; // BipedMap*
constexpr ptrdiff_t Player_ArmsBiped           = 0x38;
constexpr ptrdiff_t Player_Team                = 0x49;
constexpr ptrdiff_t Player_AimController       = 0x50;
constexpr ptrdiff_t Player_WeaponryController  = 0x58;
constexpr ptrdiff_t Player_MovementController  = 0x68;
constexpr ptrdiff_t Player_MainCamera          = 0xB0;
constexpr ptrdiff_t Player_FPSCamera           = 0xB8;
constexpr ptrdiff_t Player_Transform           = 0xC8;
constexpr ptrdiff_t Player_PhotonPlayer        = 0x120;

// --- PhotonPlayer ---
constexpr ptrdiff_t Photon_ActorNr             = 0x10;
constexpr ptrdiff_t Photon_NameField           = 0x18;
constexpr ptrdiff_t Photon_UserId              = 0x20;

// --- BipedMap (PlayerController + 0x30) ---
constexpr ptrdiff_t Bone_Head                  = 0x18;
constexpr ptrdiff_t Bone_Neck                  = 0x20;
constexpr ptrdiff_t Bone_Spine1                = 0x28;
constexpr ptrdiff_t Bone_Spine2                = 0x30;
constexpr ptrdiff_t Bone_LeftShoulder          = 0x38;
constexpr ptrdiff_t Bone_LeftUpperarm          = 0x40;
constexpr ptrdiff_t Bone_LeftForearm           = 0x48;
constexpr ptrdiff_t Bone_LeftHand              = 0x50;
constexpr ptrdiff_t Bone_RightShoulder         = 0x58;
constexpr ptrdiff_t Bone_RightUpperarm         = 0x60;
constexpr ptrdiff_t Bone_RightForearm          = 0x68;
constexpr ptrdiff_t Bone_Hip                   = 0x78;

// --- RVA относительно базы libil2cpp.so ---
constexpr uintptr_t RVA_Camera_GetMain             = 0x2323530;
constexpr uintptr_t RVA_GetWorldToCameraMatrix   = 0x232295C;
constexpr uintptr_t RVA_GetProjectionMatrix      = 0x2322A24;
constexpr uintptr_t RVA_WorldToScreenPoint       = 0x232304C;
constexpr uintptr_t RVA_Transform_GetPosition      = 0x283FFC0;
constexpr uintptr_t RVA_Transform_GetRotation      = 0x28402A0;

// --- Начальные значения Transform (требуют проверки в рантайме) ---
constexpr ptrdiff_t Transform_CachedPtr          = 0x10;
constexpr ptrdiff_t Transform_NativeData_Init    = 0x38;
constexpr ptrdiff_t Transform_NativeIndex_Init   = 0x40;

} // namespace Offsets
