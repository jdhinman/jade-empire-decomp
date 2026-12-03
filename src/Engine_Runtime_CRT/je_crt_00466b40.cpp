// Function: je_crt_00466b40
// Address:  0x00466b40 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:48.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00466b40
/*
 * Notes:
 * Purpose: Proportional integer deduction method on an object (likely resource/inventory/stack pool) that computes a scaled quantity to deduct from a current count, updates the stored count, notifies an external target if present, and returns the deducted amount.
 * 
 * Struct & Global Offsets:
 * - `this+0x0c` (`int32_t m_nCurrent`): Current quantity/value, decremented by `nRemoved`.
 * - `this+0x2c` (`int32_t m_nMax`): Denominator/capacity bound; must be strictly positive.
 * - `g_pApp` (`AppGlobal*`): Global application/engine singleton pointer; `[g_pApp+0xa0]` holds `SubManager* m_pSub`.
 * 
 * ABI & Codegen Rationale:
 * - Non-static C++ class method (`__thiscall`, `this` in `ECX`, 1 `int32_t` stack argument, callee cleans 4 bytes with `ret 0x4`).
 * - `je_game_00424700` is a 0-arg `__thiscall` method on `m_pSub` returning `TargetObj*` in `EAX`.
 * - `je_crt_004f0b80` is a 2-arg `__thiscall` method on `TargetObj` receiving `(nRemoved, 0xe)` (`14`).
 * - Under MSVC 7.1 `/O2`, caching `m_nMax` in `EDI` and `m_nCurrent` in `ESI` before `imul`/`cdq`/`idiv` naturally produces `sub esi, edi; mov [ecx+0xc], esi` and schedules `pop esi` between `test eax, eax` and `je`.
 * 
 * Edge Cases:
 * - If `m_nMax <= 0`, returns `0` immediately without modifying `m_nCurrent` or calling external helpers (prevents division by zero and negative denominators).
 * - If `nCount > m_nMax`, clamps `nCount` to `m_nMax` so at most `m_nCurrent` is deducted; negative `nCount` is not clamped and would yield signed division behavior.
 * - If `GetTarget()` returns `NULL`, skips `je_crt_004f0b80` and still returns `nRemoved`.
 */

#include "je_common.h"

struct TargetObj {
    void Notify(int32_t amount, int32_t code);
};

struct SubManager {
    TargetObj* GetTarget();
};

struct AppGlobal {
    uint8_t pad00[0xa0];
    SubManager* m_pSub;
};

extern AppGlobal* g_pApp;

struct CResourcePool {
    uint8_t pad00[0x0c];
    int32_t m_nCurrent;
    uint8_t pad10[0x1c];
    int32_t m_nMax;

    int32_t Consume(int32_t nCount);
};

int32_t CResourcePool::Consume(int32_t nCount) {
    if (m_nMax <= 0) {
        return 0;
    }
    if (nCount > m_nMax) {
        nCount = m_nMax;
    }
    int32_t nRemoved = (m_nCurrent * nCount) / m_nMax;
    m_nCurrent -= nRemoved;
    TargetObj* pTarget = g_pApp->m_pSub->GetTarget();
    if (pTarget != 0) {
        pTarget->Notify(nRemoved, 0xe);
    }
    return nRemoved;
}
