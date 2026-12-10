// Function: je_crt_005550e0
// Address:  0x005550e0 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:11:56.644Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005550e0
/*
 * Notes:
 * CGuiFilterPanel::CycleFilterMode (VA 0x005550e0, 266 bytes) cycles or validates the active category filter mode on a GUI list panel (__thiscall) and updates the panel's title/subtitle labels and item list whenever the active filter changes.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `edi`): `CGuiFilterPanel*`:
 *   - `+0xd4`: `int32_t m_nCurrentFilter` (active filter category ID, 1..4)
 *   - `+0x364`: embedded `CGuiLabel m_SubTitleLabel` (updated via `SetTextByStrRef` 0x005292f0 when non-zero StrRef)
 *   - `+0x14a0`: embedded `CGuiLabel m_TitleLabel` (updated via `SetTextByStrRef` 0x005292f0)
 *   - `+0x1e88`: `CExoIntArrayList m_aFilterModes` (`+0x1e88`: `m_nCount`, `+0x1e8c`: `m_nAllocated`, `+0x1e90`: `m_pElements`, `operator[]` at 0x0040a8e0)
 * - `bAdvance` (`[esp+0x4]`): when non-zero and `m_aFilterModes` is non-empty, advances `m_nCurrentFilter` to the next mode in `m_aFilterModes` (wrapping modulo `m_nCount`).
 * 
 * Algorithm & Side Effects:
 * 1. Saves `nOldFilter = m_nCurrentFilter`.
 * 2. If `m_aFilterModes.m_nCount == 0`, resets `m_nCurrentFilter = 1`. Otherwise, if `bAdvance` is non-zero, finds `m_nCurrentFilter` via linear scan (`IndexOf`, returning `-1` if absent), computes `nNextIndex = (index + 1) % m_nCount`, and sets `m_nCurrentFilter = (nNextIndex < m_nCount) ? m_aFilterModes[nNextIndex] : 1`.
 * 3. If `m_nCurrentFilter` changed from `nOldFilter`, maps modes 1..4 via a 4-entry jump table at 0x005551c0 to TLK StrRefs:
 *    - case 1: title `0x1f442`
 *    - case 2: title `0x1f443`
 *    - case 3: title `0x1f444`, subtitle `0x12f4f`
 *    - case 4: title `0x1d0b5`, subtitle `0x17f9f`
 * 4. Calls `m_TitleLabel.SetTextByStrRef(nTitleStrRef)`, conditionally calls `m_SubTitleLabel.SetTextByStrRef(nSubTitleStrRef)` when non-zero, and calls `RefreshList()` (0x00554ea0).
 * 
 * Compiler Codegen Notes:
 * - Passing `m_nCurrentFilter` (rather than `nOldFilter`) into the inlined `IndexOf` scan causes MSVC 7.1 to spill `nOldFilter` to `[esp+0x10]` (`push ecx`) while keeping `m_nCurrentFilter` in `ebx` and `m_aFilterModes.m_nCount` in `ebp`.
 * - Using a ternary `(nNextIndex < m_nCount) ? m_aFilterModes[nNextIndex] : 1` keeps the `m_nCount == 0` store separate from the modulo branch and matches all 73 instructions including the 4-entry jump table.
 */

#include "je_common.h"

struct CExoIntArrayList {
    int32_t m_nCount;
    int32_t m_nAllocated;
    int32_t* m_pElements;

    int32_t& operator[](int32_t nIndex);

    int32_t IndexOf(int32_t nValue) {
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == nValue) {
                return i;
            }
        }
        return -1;
    }
};

struct CGuiLabel {
    uint8_t m_pad00[0x10];
    void SetTextByStrRef(uint32_t nStrRef);
};

struct CGuiFilterPanel {
    uint8_t m_pad00[0xd4];
    int32_t m_nCurrentFilter;
    uint8_t m_padD8[0x28c];
    CGuiLabel m_SubTitleLabel;
    uint8_t m_pad374[0x112c];
    CGuiLabel m_TitleLabel;
    uint8_t m_pad14b0[0x9d8];
    CExoIntArrayList m_aFilterModes;

    void RefreshList();
    void CycleFilterMode(int32_t bAdvance);
};

void CGuiFilterPanel::CycleFilterMode(int32_t bAdvance) {
    int32_t nOldFilter = m_nCurrentFilter;

    if (m_aFilterModes.m_nCount == 0) {
        m_nCurrentFilter = 1;
    } else if (bAdvance) {
        int32_t nNextIndex = (m_aFilterModes.IndexOf(m_nCurrentFilter) + 1) % m_aFilterModes.m_nCount;
        m_nCurrentFilter = (nNextIndex < m_aFilterModes.m_nCount) ? m_aFilterModes[nNextIndex] : 1;
    }

    if (nOldFilter != m_nCurrentFilter) {
        uint32_t nTitleStrRef = 0;
        uint32_t nSubTitleStrRef = 0;
        switch (m_nCurrentFilter) {
            case 1:
                nTitleStrRef = 0x1f442;
                break;
            case 2:
                nTitleStrRef = 0x1f443;
                break;
            case 3:
                nTitleStrRef = 0x1f444;
                nSubTitleStrRef = 0x12f4f;
                break;
            case 4:
                nTitleStrRef = 0x1d0b5;
                nSubTitleStrRef = 0x17f9f;
                break;
        }
        m_TitleLabel.SetTextByStrRef(nTitleStrRef);
        if (nSubTitleStrRef != 0) {
            m_SubTitleLabel.SetTextByStrRef(nSubTitleStrRef);
        }
        RefreshList();
    }
}
