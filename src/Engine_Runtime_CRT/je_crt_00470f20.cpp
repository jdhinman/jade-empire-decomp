// Function: je_crt_00470f20
// Address:  0x00470f20 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:37:18.002Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00470f20
/*
 * Notes:
 * Role & Subsystem:
 * Stack push helper (`CStateEntryStack::PushStateEntry`) backed by BioWare's `CExoArrayList` container (`exobase.h`), called from 0x00441050. Pushes a new entry pointer onto the stack and optionally inherits a 32-bit context/state field from the current top-of-stack entry before appending.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): `CStateEntryStack` (embeds or inherits `CExoArrayList<CStateStackEntry*>`):
 *   - `+0x00` (`int m_nCount`): current number of stacked entries.
 * - pEntry (`CStateStackEntry*`, `[esp+4]` at entry): entry pointer to push; `+0x0C` (`uint32_t m_nInheritedContext`) receives the top entry's `+0x0C` value when inheritance is requested.
 * - bInheritFromTop (`int`, `[esp+8]` at entry): non-zero flag enabling inheritance from the previous top entry.
 * 
 * Algorithm & Side Effects:
 * If `bInheritFromTop` is non-zero and `m_nCount > 0`, calls `GetTopEntry()` (0x00470E70, which bounds-checks `m_nCount - 1` via `exobase.h` and returns the last element), reads `[pTop + 0x0C]`, and stores it into `[pEntry + 0x0C]`. Unconditionally appends `pEntry` by const reference via `AppendEntry(pEntry)` (0x004064A0) and cleans 8 bytes of stack arguments (`ret 8`).
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) tests `[esp+8]` (`bInheritFromTop`) before `push esi`, caches `this` in `esi`, leaves `ecx` intact for the `GetTopEntry()` call, and passes `&pEntry` via `lea edx, [esp+8]` to match the `CStateStackEntry* const&` parameter of `AppendEntry`.
 */

#include "je_common.h"

struct CStateStackEntry {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nInheritedContext;
};

class CStateEntryStack {
public:
    int m_nCount;

    CStateStackEntry* GetTopEntry();
    void AppendEntry(CStateStackEntry* const& pEntry);

    void PushStateEntry(CStateStackEntry* pEntry, int bInheritFromTop);
};

void CStateEntryStack::PushStateEntry(CStateStackEntry* pEntry, int bInheritFromTop) {
    if (bInheritFromTop && m_nCount > 0) {
        pEntry->m_nInheritedContext = GetTopEntry()->m_nInheritedContext;
    }
    AppendEntry(pEntry);
}
