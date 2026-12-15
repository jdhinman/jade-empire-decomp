// Function: je_crt_0050cd30
// Address:  0x0050cd30 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:07:15.345Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cd30
/*
 * Notes:
 * Subsystem & Role:
 * Game effect application handler in Engine_Runtime_CRT.cpp (CGameEffectHandler::OnApplyFloatModifier). Reads float parameter slot 0 from an applied `CGameEffect` instance and writes it into a float modifier field on the target creature object, then returns the global effect-apply status code.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses MSVC __thiscall (or __stdcall with 3 stack arguments, `ret 0xC`, ignoring ECX):
 * - `CGameObject* pTarget` (`[esp+0x04]` on entry): candidate game object receiving the effect.
 * - `CGameEffect* pEffect` (`[esp+0x08]` on entry): effect descriptor holding typed parameter slots.
 * - `int32_t bLoadingGame` (`[esp+0x0C]` on entry): unused third parameter in the standard effect-handler callback signature.
 * Returns `int32_t` in EAX loaded from `g_nEffectApplySuccess` (global status word initialized to `1`).
 * 
 * Key Struct Offsets & Virtual Dispatch:
 * - `CGameObject` vtable offset `0x18` (slot 6, `AsCreature()`): virtual downcast returning `CGameCreature*` or NULL if `pTarget` is not a creature.
 * - `CGameCreature + 0x4A0`: `float m_fEffectModifier` — destination float attribute overwritten by the effect.
 * - `CGameEffect::GetFloat(int32_t nIndex)`: validates `0 <= nIndex < 4` (with debug assertion referencing `cgameeffect.cpp`) and returns `m_fFloatParams[nIndex]` from offset `+0x58` on x87 `ST(0)`.
 * 
 * Algorithm, Side Effects & Edge Cases:
 * 1. Guards `pTarget != NULL` and invokes `pTarget->AsCreature()` via vtable slot 6; if either is NULL, returns `g_nEffectApplySuccess` immediately without modifying state.
 * 2. Guards `pEffect != NULL`; when non-NULL, calls `pTarget->AsCreature()` a second time into a local `CGameCreature*`, invokes `pEffect->GetFloat(0)`, and stores the returned x87 `ST(0)` float directly into `pCreature->m_fEffectModifier` (`fstp DWORD PTR [esi+0x4a0]`).
 * 3. Returns `g_nEffectApplySuccess` on all paths.
 * 
 * Compiler Codegen Notes:
 * Binding `CGameCreature* pCreature = pTarget->AsCreature();` before evaluating `pEffect->GetFloat(0)` forces MSVC .NET 2003 (`/O2`) to evaluate `AsCreature()` first (avoiding a stack spill of the x87 return value), keeps `pEffect` live across the virtual call in `edi`, and writes `ST(0)` directly with `fstp DWORD PTR [esi+0x4a0]`. Using a single tail `return g_nEffectApplySuccess;` after the nested `if` blocks allows MSVC to shrink-wrap `push edi` inside the `pTarget && AsCreature()` branch and emit two separate epilogues (`pop edi; pop esi; ret 0xc` vs `pop esi; ret 0xc`), each loading `eax` from `g_nEffectApplySuccess`.
 */

#include <stddef.h>

extern int32_t g_nEffectApplySuccess;

class CGameEffect {
public:
    float GetFloat(int32_t nIndex);
};

class CGameCreature {
public:
    unsigned char m_pad00[0x4A0];
    float m_fEffectModifier;
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual CGameCreature* AsCreature();
};

class CGameEffectHandler {
public:
    int32_t OnApplyFloatModifier(CGameObject* pTarget, CGameEffect* pEffect, int32_t bLoadingGame);
};

int32_t CGameEffectHandler::OnApplyFloatModifier(CGameObject* pTarget, CGameEffect* pEffect, int32_t bLoadingGame) {
    if (pTarget != NULL && pTarget->AsCreature() != NULL) {
        if (pEffect != NULL) {
            CGameCreature* pCreature = pTarget->AsCreature();
            pCreature->m_fEffectModifier = pEffect->GetFloat(0);
        }
    }
    return g_nEffectApplySuccess;
}
