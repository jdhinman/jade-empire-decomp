// Function: je_render_0055a490
// Address:  0x0055a490 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:48:44.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a490
/*
 * Notes:
 * Role & Subsystem:
 * CGuiPanelController::SelectEntry updates the active selection on a panel's embedded list/display control, clearing a pending-selection flag bit and optionally resolving a sentinel index (-1) through a fallback lookup before synchronizing both the child control and the cached selection field.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CGuiPanelController* containing:
 *   - m_listControl (CGuiListControl, offset 0x898): embedded child control updated via SetSelectedIndex (at 0x5292f0).
 *   - m_nStateFlags (uint32_t, offset 0xce8): bitmask of panel state flags; bit 1 (0x02) is cleared on entry.
 *   - m_nSelectedIndex (int, offset 0x109c): cached currently selected entry index.
 * - nIndex (int, stack arg 1): requested entry index, or -1 to trigger fallback resolution.
 * - nFallbackKey (int, stack arg 2, callee-cleaned via ret 0x8): key passed to ResolveFallbackIndex (at 0x55a130) when nIndex == -1.
 * 
 * Algorithm & Side Effects:
 * 1. Clears bit 1 of this->m_nStateFlags (m_nStateFlags &= ~0x2).
 * 2. Checks whether nIndex == -1; if so, calls this->ResolveFallbackIndex(nFallbackKey) and replaces nIndex with the resolved value.
 * 3. Calls this->m_listControl.SetSelectedIndex(nIndex) on &this->m_listControl (this + 0x898).
 * 4. Stores the effective nIndex into this->m_nSelectedIndex (offset 0x109c).
 * 
 * Edge Cases & Invariants:
 * When nIndex is already a valid non-sentinel index (!= -1), nFallbackKey is never read and ResolveFallbackIndex is skipped.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), __thiscall caches nIndex in EDI and this in ESI, emits and DWORD PTR [esi+0xce8], 0xfffffffd directly in memory, leaves ECX intact for the conditional ResolveFallbackIndex call, then loads &m_listControl via lea ecx, [esi+0x898] before storing EDI to [esi+0x109c] and returning via ret 0x8.
 */

#include "je_common.h"

class CGuiListControl {
public:
    uint8_t m_data[0x450];
    void SetSelectedIndex(int nIndex);
};

class CGuiPanelController {
public:
    uint8_t m_pad00[0x898];
    CGuiListControl m_listControl;
    uint32_t m_nStateFlags;
    uint8_t m_padCEC[0x3b0];
    int m_nSelectedIndex;

    int ResolveFallbackIndex(int nKey);
    void SelectEntry(int nIndex, int nFallbackKey);
};

void CGuiPanelController::SelectEntry(int nIndex, int nFallbackKey) {
    m_nStateFlags &= ~0x2;
    if (nIndex == -1) {
        nIndex = ResolveFallbackIndex(nFallbackKey);
    }
    m_listControl.SetSelectedIndex(nIndex);
    m_nSelectedIndex = nIndex;
}
