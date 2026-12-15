// Function: je_crt_0056e7e0
// Address:  0x0056e7e0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:48:19.500Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e7e0
/*
 * Notes:
 * Subsystem & Role:
 * Animation/controller initialization routine (`CAnimationManager::InitializeFromData`, `__thiscall`, 55 bytes) in `Engine_Runtime_CRT.cpp`, sitting directly adjacent to element registration (`0x56e820`) on the same manager class. Resets the manager's update flag, loads new source data, rebuilds internal lookup tables, and flags whether active entries are present.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX` -> `ESI`): pointer to `CAnimationManager` with key fields:
 *   - `+0xFF8`: `CAnimationList* m_pActiveList` (pointer to list structure whose `int32_t m_nNumElements` sits at `+0x00`).
 *   - `+0x1000`: `int32_t m_bNeedsUpdate` (dirty/update flag reset to `0` before loading).
 *   - `+0x1014`: `int32_t m_bHasActiveEntries` (set to `1` when the rebuilt active list is non-empty).
 * - `pData` (`[esp+0x4]`): pointer or handle forwarded to `LoadAnimationData` (`0x56e070`).
 * 
 * Algorithm & Edge Cases:
 * 1. Resets `m_bNeedsUpdate = 0`.
 * 2. Calls `LoadAnimationData(pData)` (`0x56e070`) and then `RebuildAnimationTable()` (`0x56db20`).
 * 3. Dereferences `m_pActiveList` (`[esi+0xff8]`) and tests `m_pActiveList->m_nNumElements != 0`; if non-zero, sets `m_bHasActiveEntries = 1` (note: it does not clear `m_bHasActiveEntries` to `0` if empty, relying on prior state or `LoadAnimationData`/`RebuildAnimationTable`).
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`, saving only `ESI` for `this`, interleaving `mov DWORD PTR [esi+0x1000], 0` between `push eax` and `call 0x56e070` while `ECX` still holds `this`, and returning via `ret 0x4`.
 */

#include "je_common.h"

struct CAnimationList {
    int32_t m_nNumElements;
};

class CAnimationManager {
public:
    unsigned char m_pad00[0xFF8];
    CAnimationList* m_pActiveList;
    int32_t m_nReservedFFC;
    int32_t m_bNeedsUpdate;
    unsigned char m_pad1004[0x10];
    int32_t m_bHasActiveEntries;

    void LoadAnimationData(void* pData);
    void RebuildAnimationTable();
    void InitializeFromData(void* pData);
};

void CAnimationManager::InitializeFromData(void* pData) {
    m_bNeedsUpdate = 0;
    LoadAnimationData(pData);
    RebuildAnimationTable();
    if (m_pActiveList->m_nNumElements != 0) {
        m_bHasActiveEntries = 1;
    }
}
