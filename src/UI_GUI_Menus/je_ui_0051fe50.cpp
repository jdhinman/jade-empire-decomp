// Function: je_ui_0051fe50
// Address:  0x0051fe50 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:04:05.911Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051fe50
/*
 * Notes:
 * Role & Subsystem:
 * CGuiScrollBar::SetMaxRange (UI_GUI_Menus.cpp, VA 0x0051fe50, 57 bytes, called from VA 0x00522610) updates the maximum scroll/step range of a GUI scrollbar or slider control, clamping invalid values to 1, and triggers a layout/bounds refresh via virtual dispatch.
 * 
 * Parameters & Layout:
 * - `__thiscall` member function taking one 32-bit stack parameter (`int nMaxRange` at `[esp+0x4]`, returning `void`).
 * - `CGuiScrollBar` vtable slot 1 (offset `+0x04`): `virtual void UpdateBounds(CGuiRect* pBounds)`.
 * - `CGuiScrollBar::m_rectBounds` at offset `+0x04` (`CGuiRect`): control bounding rectangle passed by pointer to `UpdateBounds`.
 * - `CGuiScrollBar::m_bRequireNonZero` at offset `+0x98` (`int`): flag controlling whether `nMaxRange == 0` is disallowed and clamped to `1`.
 * - `CGuiScrollBar::m_nMaxRange` at offset `+0xa0` (`int`): stored maximum range value.
 * 
 * Algorithm & Side Effects:
 * 1. If `nMaxRange != m_nMaxRange`:
 *    - If `nMaxRange >= 0` and either `nMaxRange != 0` or `m_bRequireNonZero == 0`, stores `m_nMaxRange = nMaxRange`.
 *    - Otherwise clamps `m_nMaxRange = 1`.
 * 2. Unconditionally invokes `this->UpdateBounds(&m_rectBounds)` to refresh the control's layout/thumb geometry.
 * 
 * Codegen Notes:
 * MSVC 7.1 (`/O2`) keeps `this` in `ECX` and `nMaxRange` in `EAX` with no callee-saved register spills. Because `UpdateBounds(&m_rectBounds)` shares the same `__thiscall` single-argument stack footprint and `void` return type, the compiler performs sibling tail-call optimization: overwriting `[esp+0x4]` with `lea edx, [ecx+0x4]` and jumping directly to `DWORD PTR [eax+0x4]`.
 */

#include "je_common.h"

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiScrollBar {
public:
    virtual void Slot00() {}
    virtual void UpdateBounds(CGuiRect* pBounds) = 0;

    CGuiRect m_rectBounds;
    unsigned char m_pad14[0x84];
    int m_bRequireNonZero;
    int m_nField9C;
    int m_nMaxRange;

    void SetMaxRange(int nMaxRange);
};

void CGuiScrollBar::SetMaxRange(int nMaxRange) {
    if (m_nMaxRange != nMaxRange) {
        if (nMaxRange >= 0 && (nMaxRange != 0 || m_bRequireNonZero == 0)) {
            m_nMaxRange = nMaxRange;
        } else {
            m_nMaxRange = 1;
        }
    }
    UpdateBounds(&m_rectBounds);
}
