// Function: je_crt_004569c0
// Address:  0x004569c0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:34:52.390Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004569c0
/*
 * Notes:
 * Releases and resets the global focus-effects table cache (`g_aFocusEffects`, a `CExoArrayList`-layout container located at `0x0076C610`). The adjacent loader function at `0x004569F0` populates this array lazily from the `focuseffects` 2DA table whenever `m_nNum <= 0`, and engine teardown (`0x00469FA0`) invokes `ClearFocusEffects` to reclaim the cached table memory.
 * 
 * Container layout (12 bytes):
 * - `+0x00` (`0x0076C610`): `int m_nNum` — active element count in the focus-effects array.
 * - `+0x04` (`0x0076C614`): `int m_nArraySize` — allocated element capacity.
 * - `+0x08` (`0x0076C618`): `CFocusEffectEntry* m_pElement` — heap-allocated buffer of POD focus-effect records.
 * 
 * Algorithm and side effects:
 * 1. Loads `g_aFocusEffects.m_pElement` and checks whether it is non-null.
 * 2. If non-null, frees the buffer via `operator delete[]` (`0x006B2306`), then clears `m_pElement` and `m_nArraySize` to zero.
 * 3. Unconditionally clears `m_nNum` to zero so subsequent queries treat the cache as uninitialized and reload `focuseffects.2da`.
 * 
 * Edge cases and codegen notes:
 * - Safe to call repeatedly or before initialization: when `m_pElement` is already null, the deallocation branch is skipped and `m_nNum` is still zeroed.
 * - Under MSVC .NET 2003 (`/O2`), zero is materialized once in callee-saved `esi` (`xor esi, esi`) and reused across the null check (`cmp eax, esi`) and all three global zero stores (`m_pElement`, `m_nArraySize`, `m_nNum`).
 * - Modders editing `focuseffects.2da` at runtime must call this cleanup routine (or reset `m_nNum` via a clean reload) to force the loader at `0x004569F0` to re-parse the 2DA table.
 */

#include "je_common.h"

struct CFocusEffectEntry {
    int m_nId;
};

struct CFocusEffectArray {
    int m_nNum;
    int m_nArraySize;
    CFocusEffectEntry* m_pElement;
};

extern CFocusEffectArray g_aFocusEffects;

void ClearFocusEffects() {
    if (g_aFocusEffects.m_pElement != 0) {
        delete[] g_aFocusEffects.m_pElement;
        g_aFocusEffects.m_pElement = 0;
        g_aFocusEffects.m_nArraySize = 0;
    }
    g_aFocusEffects.m_nNum = 0;
}
