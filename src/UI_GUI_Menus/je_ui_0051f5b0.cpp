// Function: je_ui_0051f5b0
// Address:  0x0051f5b0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:00:13.058Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f5b0
/*
 * Notes:
 * CGuiListControl::SetSelectedIndex updates the active selection index when a different non-negative index is supplied, then refreshes the control layout by tail-calling virtual `UpdateBounds`.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CGuiListControl*`, passed in ECX): polymorphic GUI list/scroll control in `UI_GUI_Menus.cpp`.
 * - `this + 0x00`: vtable pointer with slot 1 (`+0x04`) `virtual void UpdateBounds(const CGuiRect& rBounds)`.
 * - `this + 0x04` (`CGuiRect m_rectBounds`): embedded layout/bounds structure passed by reference (`&m_rectBounds`) to `UpdateBounds`.
 * - `this + 0xA8` (`int m_nSelectedIndex`): currently selected item index.
 * - `nIndex` (`int`, `[esp + 0x04]`): candidate new selection index.
 * 
 * Algorithm and side effects:
 * 1. Loads `nIndex` into `eax` and compares it against `m_nSelectedIndex` (`[ecx + 0xA8]`); if unchanged, returns immediately (`ret 0x4`).
 * 2. Checks `nIndex >= 0` (`test eax, eax; jl`); negative values are ignored and return immediately.
 * 3. Computes `&m_rectBounds` (`lea edx, [ecx + 0x4]`), stores `m_nSelectedIndex = nIndex`, loads the vtable pointer from `[ecx]`, overwrites the incoming stack slot `[esp + 0x04]` with `edx`, and tail-jumps to `UpdateBounds` (`jmp DWORD PTR [eax + 0x4]`).
 * 
 * Edge cases and invariants:
 * - No-op when `nIndex == m_nSelectedIndex` or `nIndex < 0`, avoiding redundant layout recalculations.
 * - Upper-bound clamping (if any) is enforced either by callers or inside `UpdateBounds`.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` tail-call-optimizes `UpdateBounds(m_rectBounds)` by reusing the single 4-byte `__thiscall` stack parameter slot (`mov DWORD PTR [esp+0x4], edx; jmp DWORD PTR [eax+0x4]`), requiring no frame or callee-saved registers (37 bytes, 11 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiListControl {
public:
    virtual void Slot00();
    virtual void UpdateBounds(const CGuiRect& rBounds);

    CGuiRect m_rectBounds;
    uint8_t m_pad014[0x94];
    int m_nSelectedIndex;

    void SetSelectedIndex(int nIndex);
};

void CGuiListControl::SetSelectedIndex(int nIndex) {
    if (m_nSelectedIndex != nIndex && nIndex >= 0) {
        m_nSelectedIndex = nIndex;
        UpdateBounds(m_rectBounds);
    }
}
