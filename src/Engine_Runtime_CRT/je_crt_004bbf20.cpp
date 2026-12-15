// Function: je_crt_004bbf20
// Address:  0x004bbf20 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:59:52.034Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bbf20
/*
 * Notes:
 * Subsystem & Role:
 * `CCreatureObject::ClearStateVisualEffect` is a creature state visual-effect cleanup method in `Engine_Runtime_CRT.cpp` (called from multiple combat/state transition routines including `0x440530`, `0x4442c0`, `0x447ff0`, `0x4c9430`, `0x4c9ee0`, and `0x4ccb70`). It determines which of two state visual effect IDs applies to the creature, checks whether that effect is active, and removes it if present.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` method taking no stack arguments (`ret`).
 * - `CCreatureObject` field at `+0x08`: `CObjectHandle m_oidSelf` (4-byte object handle wrapper with a self-assignment-guarded copy constructor).
 * - Callees:
 *   - `CCreatureObject::IsAlternateStateActive()` (`0x4b74b0`, `__thiscall`)
 *   - `HasVisualEffect(CObjectHandle, int nEffectId, int bActiveOnly)` (`0x502e30`, cdecl)
 *   - `RemoveVisualEffect(CObjectHandle, int nEffectId, int bImmediate)` (`0x5039c0`, cdecl)
 * 
 * Algorithm, Edge Cases & Codegen:
 * - Selects effect ID `0xB6` (182) by default, or `0xBF` (191) if `IsAlternateStateActive()` returns non-zero.
 * - Queries `HasVisualEffect(m_oidSelf, nEffectId, 1)`; if active (non-zero), calls `RemoveVisualEffect(m_oidSelf, nEffectId, 0)`.
 * - Passing the 4-byte `CObjectHandle` by value with an inline copy constructor `if (this != &other) m_nId = other.m_nId;` reproduces MSVC 7.1 `/O2`'s exact stack-slot reservation (`push ecx; mov eax, esp; cmp eax, esi; je`) and `add esi, 0x8` hoisting before both cdecl calls.
 */

#include "je_common.h"

struct CObjectHandle {
    unsigned int m_nId;

    CObjectHandle(const CObjectHandle& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

extern "C" int HasVisualEffect(CObjectHandle oidTarget, int nEffectId, int bActiveOnly);
extern "C" void RemoveVisualEffect(CObjectHandle oidTarget, int nEffectId, int bImmediate);

class CCreatureObject {
public:
    unsigned char m_pad00[0x8];
    CObjectHandle m_oidSelf;

    int IsAlternateStateActive();
    void ClearStateVisualEffect();
};

void CCreatureObject::ClearStateVisualEffect() {
    int nEffectId = 0xB6;
    if (IsAlternateStateActive()) {
        nEffectId = 0xBF;
    }

    if (HasVisualEffect(m_oidSelf, nEffectId, 1)) {
        RemoveVisualEffect(m_oidSelf, nEffectId, 0);
    }
}
