// Function: je_ui_004378a0
// Address:  0x004378a0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:52:05.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004378a0
/*
 * Notes:
 * CAiActionEvaluator::CanExecuteSecondaryAction (VA 0x004378a0, 95 bytes, UI_GUI_Menus / Combat AI evaluator) is the direct twin of je_ui_00437840 (VA 0x00437840, 95 bytes, checking +0x148) and evaluates whether the target creature currently carries an active effect of category 0x4b at or above the AI evaluator's minimum tier (1, 2, or 3), gated by an enable/disable flag at +0x14c. Calling convention & registers: implicit __thiscall with `this` (CCombatAI / CAiActionEvaluator*) passed in ECX (saved to ESI), zero stack arguments, plain `ret` cleanup, returning an integer boolean (0 or 1) in EAX while caching zero in EDI (`xor edi, edi`). Struct layout & relationships: +0x0c `CCreatureOwner* m_pOwner` (target creature pointer on CCombatAI, which exposes `HasEffect`/`CheckCondition(int nType, int nSubType)` at VA 0x004b8200 forwarding to `m_EffectList.HasEffect` at creature+0x678), +0x14c `int32_t m_bDisabled` (non-zero short-circuits immediately to return 0 without calling 0x004b8200), and +0x168 `int32_t m_nMinTier` (starting tier selector: 1, 2, or fallback 3). Called exclusively by combat AI decision routine `je_crt_0043e7e0`. Edge cases & invariants: When `m_bDisabled != 0`, no creature queries occur and `m_pOwner` is not dereferenced; when `m_bDisabled == 0`, tier 1 cascades into tier 2 then tier 3 on misses, tier 2 cascades into tier 3, and any tier value other than 1 or 2 queries only tier 3. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Initializing `int32_t bResult = 0;` before the `m_bDisabled == 0` guard and writing cascading promotion (`nTier = 2;` on tier-1 miss followed by `if (!bResult) { if (nTier == 2 && ...) bResult = 1; else if (...) bResult = 1; }`) causes C2 to keep 0 in EDI (`xor edi, edi`), reuse EAX (`push eax`) when passing tier 1, jump-thread tier-1 failure directly to tier-2 `push 0x2`, and avoid the branchless `neg/sbb/neg` peephole on tier 3—emitting the exact `test eax, eax; mov eax, 1; jne; mov eax, edi` epilogue (38/38 instructions, stack_delta 0).
 */

#include "je_common.h"

class CCreatureOwner {
public:
    int32_t CheckCondition(int32_t nType, int32_t nTier);
};

class CAiActionEvaluator {
public:
    uint8_t m_pad00[0x0c];
    CCreatureOwner* m_pOwner;
    uint8_t m_pad10[0x13c];
    int32_t m_bDisabled;
    uint8_t m_pad150[0x18];
    int32_t m_nMinTier;

    int32_t CanExecuteSecondaryAction();
};

int32_t CAiActionEvaluator::CanExecuteSecondaryAction() {
    int32_t bResult = 0;
    int32_t nTier = m_nMinTier;
    if (m_bDisabled == 0) {
        if (nTier == 1) {
            if (m_pOwner->CheckCondition(0x4b, 1)) {
                bResult = 1;
            } else {
                nTier = 2;
            }
        }
        if (!bResult) {
            if (nTier == 2 && m_pOwner->CheckCondition(0x4b, 2)) {
                bResult = 1;
            } else if (m_pOwner->CheckCondition(0x4b, 3)) {
                bResult = 1;
            }
        }
    }
    return bResult;
}
