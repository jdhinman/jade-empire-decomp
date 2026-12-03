// Function: je_game_0041f920
// Address:  0x0041f920 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:39:40.882Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041f920
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x0041F920, 136 bytes, ret 0x4) on a camera or orientation controller object that starts a timed look-at/aiming transition toward a tracked target object. Struct layout on `this` (`ecx`/`esi`): `+0x3c` holds a pointer to the target entity whose virtual method at vtable offset `+0xac` (slot 43) returns a 12-byte `Vec3` world position by value via MSVC's hidden sret stack pointer; `+0x7c..+0x87` stores the controller's origin `Vec3` (`x` at `+0x7c`, `y` at `+0x80`, `z` at `+0x84`); `+0x8c` stores the computed yaw/azimuth angle; `+0x90` stores the computed pitch/elevation angle; and `+0x94` and `+0x98` store the remaining and total transition timer/duration (typed as 32-bit integers, which MSVC 2003 assigns directly from `eax` without an extra float-copy register move, aligning the downstream register allocator for the vtable call and angle helper arguments). The method computes `dir = m_pTarget->GetPosition() - m_vOrigin` using an inlined `Vec3(fx, fy, fz)` constructor (evaluating `z`, `y`, `x` right-to-left onto the x87 stack and popping into `[esp+0x4..0xc]`), normalizes `dir` in place via `__thiscall` `je_render_005c0a70`, then calls two `__cdecl` spherical-angle helpers (`je_render_005c1480` and `je_render_005c14a0`) with deferred `add esp, 0x8` cleanup, offsetting the yaw (`fadd`) and complementing the pitch (`fsubr`). Edge cases: `m_pTarget` at `+0x3c` is dereferenced unconditionally without a null check, so callers must ensure a valid target is bound; zero-length deltas rely on `je_render_005c0a70` for safe normalization.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    void Normalize();
};

extern float __cdecl VectorToYaw(const Vec3& v);
extern float __cdecl VectorToPitch(const Vec3& v);

struct TargetObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual Vec3 GetPosition();
};

struct CameraController {
    uint32_t m_pad00[15];
    TargetObject* m_pTarget;
    uint32_t m_pad40[15];
    Vec3 m_vOrigin;
    uint32_t m_nField88;
    float m_fYaw;
    float m_fPitch;
    uint32_t m_nTimer;
    uint32_t m_nDuration;

    void sub_0041f920(uint32_t duration);
};

void CameraController::sub_0041f920(uint32_t duration) {
    m_nDuration = duration;
    m_nTimer = duration;
    Vec3 dir = m_pTarget->GetPosition() - m_vOrigin;
    dir.Normalize();
    m_fYaw = VectorToYaw(dir) + 3.1415927f;
    m_fPitch = 1.5707964f - VectorToPitch(dir);
}
