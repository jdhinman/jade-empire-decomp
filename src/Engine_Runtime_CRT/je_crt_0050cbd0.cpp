// Function: je_crt_0050cbd0
// Address:  0x0050cbd0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:29:23.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cbd0
/*
 * Notes:
 * CGameEffectHandler::OnApplyEffect (0x0050cbd0) handles applying an animation-triggering game effect to a target CGameObject, invoking a creature animation/state transition when the target resolves to a creature and the effect is active.
 * 
 * Subsystem & Layout:
 * Part of the Aurora game-effect / creature runtime subsystem. Uses CGameObject's polymorphic downcast table (vtable offset +0x18, slot 6: AsCreature()) to check whether the target object is a CGameCreature instance.
 * 
 * Parameters, Globals & Callees:
 * - pTarget ([esp+0x4], __thiscall / ret 0x8): CGameObject* effect target (may be NULL)
 * - bActive ([esp+0x8]): int32_t activation flag/context (non-zero triggers the animation)
 * - Callee 0x004be030: CGameCreature::SetAnimationState(0x4c, 0, -1, 2.0f) — passes animation ID 0x4C (76), flags 0, duration/parameter -1, and float 2.0f (0x40000000).
 * - Global 0x006f4e74 (g_nEffectStatusSuccess, u32=1): status code returned unconditionally in EAX.
 * 
 * Algorithm & Edge Cases:
 * Short-circuits pTarget != NULL, pTarget->AsCreature() != NULL, and bActive != 0. When all three hold, calls pTarget->AsCreature() a second time and invokes 0x004be030 on the returned creature pointer. Always returns the global status dword at 0x006f4e74 regardless of whether the animation fired.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) preserves pTarget in ESI and does not CSE the two virtual AsCreature() calls. Because the compiler pushes the four immediate arguments for 0x004be030 (including IEEE-754 2.0f as push 0x40000000) before invoking the second virtual call, it cleanly threads ECX from EAX straight into the callee.
 */

#include "je_common.h"

class CGameCreature {
public:
    void SetAnimationState(int32_t nAnimation, int32_t nFlags, int32_t nDuration, float fSpeed);
};

class CGameObject {
public:
    virtual void VSlot0() = 0;
    virtual void VSlot1() = 0;
    virtual void VSlot2() = 0;
    virtual void VSlot3() = 0;
    virtual void VSlot4() = 0;
    virtual void VSlot5() = 0;
    virtual CGameCreature* AsCreature() = 0;
};

extern int32_t g_nEffectStatusSuccess;

class CGameEffectHandler {
public:
    int32_t OnApplyEffect(CGameObject* pTarget, int32_t bActive);
};

int32_t CGameEffectHandler::OnApplyEffect(CGameObject* pTarget, int32_t bActive) {
    if (pTarget != 0 && pTarget->AsCreature() != 0 && bActive != 0) {
        pTarget->AsCreature()->SetAnimationState(0x4c, 0, -1, 2.0f);
    }
    return g_nEffectStatusSuccess;
}
