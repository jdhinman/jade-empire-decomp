// Function: je_render_00647ae0
// Address:  0x00647ae0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:55:55.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647ae0
/*
 * Notes:
 * CAurD3D9ResourceTable::GetEntry (Aurora_Renderer_D3D9.cpp, 0x00647AE0, 42B) performs a bounds-checked lazy lookup into a fixed-capacity D3D9 renderer resource table, ensuring the requested slot is loaded before returning its pointer.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CAurD3D9ResourceTable` instance (`__thiscall`, 1 stack argument, `ret 4`).
 *   - `+0x20..+0xBF`: `void* m_aEntries[40]` — inline array of up to 40 resource pointers.
 *   - `+0xC0`: `int32_t m_nEntryCount` — number of active entries in `m_aEntries`.
 * - `nIndex` (`[esp+0xC]` after `push esi; push edi`, `int32_t`): zero-based slot index.
 * 
 * Algorithm & Callers:
 * 1. Validates `nIndex >= 0 && nIndex < m_nEntryCount`.
 * 2. If out of range, returns `NULL` (`xor eax, eax`).
 * 3. Otherwise calls `EnsureEntryLoaded(nIndex)` (0x00647840) to demand-load/prepare the resource slot, then returns `m_aEntries[nIndex]`.
 * Called from six D3D9 rendering pipeline paths (0x005D99C0, 0x005D9AF0, 0x005DAA10, 0x005DADD0, 0x005DC0B0, 0x005DCD10).
 * 
 * Edge Cases & Codegen:
 * If `m_nEntryCount <= 0` or `nIndex` is negative/out-of-bounds, `EnsureEntryLoaded` is skipped and `NULL` is returned. MSVC 7.1 `/O2` saves `this` in `esi` and `nIndex` in `edi`, keeps `ecx == this` live into `call 0x00647840`, and indexes `[esi+edi*4+0x20]` directly with separate inline epilogues for the hit and miss paths.
 */

#include "je_common.h"

class CAurD3D9ResourceTable {
public:
    uint8_t m_pad00[0x20];
    void* m_aEntries[40];
    int32_t m_nEntryCount;

    void EnsureEntryLoaded(int32_t nIndex);
    void* GetEntry(int32_t nIndex);
};

void* CAurD3D9ResourceTable::GetEntry(int32_t nIndex) {
    if (nIndex >= 0 && nIndex < m_nEntryCount) {
        EnsureEntryLoaded(nIndex);
        return m_aEntries[nIndex];
    }
    return 0;
}
