// Function: je_crt_004bbb00
// Address:  0x004bbb00 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:51:02.247Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bbb00
/*
 * Notes:
 * CWSCreature::ApplyAttributeDeltaIfUnblocked (Engine_Runtime_CRT.cpp, 0x004BBB00, 42B) conditionally applies a floating-point attribute delta to a creature's embedded stat/resource tracker unless a blocking status effect of type 1 is currently active.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): creature/actor instance (`__thiscall`, 1 stack argument, `ret 4`).
 *   - `+0x484`: embedded `CWSCreatureAttribute m_attribute` sub-object passed by address (`lea ecx, [esi+0x484]`) to 0x00456730.
 *   - `+0x550`: `CWSEffectTracker* m_pEffectTracker` pointer queried via 0x004FC7F0.
 * - `fAmount` (`[esp+0x8]` after `push esi`, `float`): delta value forwarded to `ApplyModifier(fAmount, 1)`.
 * 
 * Algorithm & Callers:
 * 1. Calls `m_pEffectTracker->HasActiveEffect(1)` (0x004FC7F0), which scans the active effect array for an entry matching effect type `1`.
 * 2. If the check returns `0` (not blocked/immune), invokes `m_attribute.ApplyModifier(fAmount, 1)` (0x00456730), which resolves the owner's stat table via `g_pAppManager` (`0x0076C924`) and applies the floating-point delta with notify flag `1`.
 * Called from AI, animation, and combat event paths (0x0040D9B0, 0x0042BA90, 0x004EBFD0, 0x004EC620).
 * 
 * Edge Cases & Codegen:
 * Assumes `m_pEffectTracker` is non-null. Because `fAmount` is forwarded without x87 arithmetic, MSVC 7.1 `/O2` transfers it as a 32-bit dword via `mov eax, [esp+0x8]; push 1; push eax` rather than `fld`/`fstp`.
 */

#include "je_common.h"

class CWSEffectTracker {
public:
    int32_t HasActiveEffect(int32_t nEffectType);
};

class CWSCreatureAttribute {
public:
    uint8_t m_aData[0x20];
    void ApplyModifier(float fAmount, int32_t bNotify);
};

class CWSCreature {
public:
    uint8_t m_pad00[0x484];
    CWSCreatureAttribute m_attribute;
    uint8_t m_pad4A4[0xAC];
    CWSEffectTracker* m_pEffectTracker;

    void ApplyAttributeDeltaIfUnblocked(float fAmount);
};

void CWSCreature::ApplyAttributeDeltaIfUnblocked(float fAmount) {
    if (!m_pEffectTracker->HasActiveEffect(1)) {
        m_attribute.ApplyModifier(fAmount, 1);
    }
}
