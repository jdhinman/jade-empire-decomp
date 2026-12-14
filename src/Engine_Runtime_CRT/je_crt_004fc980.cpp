// Function: je_crt_004fc980
// Address:  0x004fc980 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:09:04.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fc980
/*
 * Notes:
 * Subsystem & Role:
 * `CNWSObjectIdList::CountMatchingObjects` (`Engine_Runtime_CRT.cpp`, VA `0x004fc980`, 50 bytes) is a `__thiscall` helper method that counts how many object IDs stored in an `OBJECT_ID` list satisfy a filter predicate. It is called from four game-logic sites (`0x00434010`, `0x0046fd40`, `0x004bfeb0`, `0x004ecc70`).
 * 
 * Parameters & Struct Layout:
 * - `this` (`ecx`, preserved in `edi`): `CNWSObjectIdList*` instance.
 *   - `+0x00`: `int m_nCount` — number of active object IDs in the list.
 *   - `+0x04`: `int m_nCapacity` — allocated capacity.
 *   - `+0x08`: `uint32_t* m_pObjectIds` — backing array of `OBJECT_ID` entries read by `MatchesFilter`.
 * - `int nFilter` (`[esp+0x4]`, cached in `ebp` inside the loop): filter value forwarded to `MatchesFilter(int nIndex, int nFilter)` (`0x004fc6b0`), which resolves `m_pObjectIds[nIndex]` via `CServerExoApp::GetGameObject` and checks the resulting creature object.
 * 
 * Algorithm & Edge Cases:
 * 1. Initializes `nCount = 0` (`ebx`) and `i = 0` (`esi`).
 * 2. If `m_nCount <= 0`, skips the loop and returns `0` immediately without saving `ebp`.
 * 3. Otherwise iterates `i` from `0` while `i < m_nCount` (re-reading `m_nCount` each iteration in case `MatchesFilter` aliases memory), increments `nCount` whenever `MatchesFilter(i, nFilter)` returns non-zero, and returns `nCount` (`ret 0x4`).
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /G7`, which emits `add ebx, 1` and `add esi, 1` instead of `inc` and performs shrink-wrapped `push ebp` / `pop ebp` around the guarded loop body.
 */

#include "je_common.h"

class CNWSObjectIdList {
public:
    int m_nCount;
    int m_nCapacity;
    uint32_t* m_pObjectIds;

    int MatchesFilter(int nIndex, int nFilter);
    int CountMatchingObjects(int nFilter);
};

int CNWSObjectIdList::CountMatchingObjects(int nFilter) {
    int nCount = 0;
    for (int i = 0; i < m_nCount; ++i) {
        if (MatchesFilter(i, nFilter)) {
            ++nCount;
        }
    }
    return nCount;
}
