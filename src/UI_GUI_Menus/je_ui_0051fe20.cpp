// Function: je_ui_0051fe20
// Address:  0x0051fe20 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:52:21.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051fe20
/*
 * Notes:
 * CGuiScrollBar::SetCurrentValue (UI_GUI_Menus.cpp, 0x0051FE20, 42B) clamps an integer scroll/slider position to the valid range `[0, m_nMaxValue]`, updates the control's current value, and refreshes layout geometry by tail-calling virtual `SetExtent(m_extent)`.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CGuiScrollBar` / slider control instance (`__thiscall`, 1 stack argument).
 *   - `+0x00`: vtable pointer; slot `+0x04` is `virtual void SetExtent(const CGuiExtent& extent)`.
 *   - `+0x04`: `CGuiExtent m_extent` — control bounding rectangle (left, top, width, height) passed by const reference to `SetExtent`.
 *   - `+0x98`: `int32_t m_nMaxValue` — upper bound for clamping.
 *   - `+0x9C`: `int32_t m_nCurrentValue` — clamped current scroll/slider position.
 * - `nValue` (`[esp+0x4]`, `int32_t`): requested new position.
 * 
 * Algorithm & Callers:
 * 1. If `nValue < 0`, clamps `nValue = 0`.
 * 2. Otherwise, if `nValue > m_nMaxValue`, clamps `nValue = m_nMaxValue`.
 * 3. Stores the clamped value to `m_nCurrentValue`.
 * 4. Invokes `SetExtent(m_extent)` to reposition the thumb/track geometry.
 * Called by GUI list/scroll update routines (0x005231A0, 0x00523A40, 0x00588600).
 * 
 * Edge Cases & Codegen:
 * If `m_nMaxValue < 0`, a negative `nValue` still clamps to `0` because the `< 0` check runs first. Because both `SetCurrentValue` and virtual `SetExtent` are `__thiscall` with a single 4-byte stack argument, MSVC 7.1 `/O2` performs sibling tail-call optimization: overwriting `[esp+0x4]` with `&m_extent` (`lea edx, [ecx+0x4]`) and jumping directly via `jmp DWORD PTR [eax+0x4]`.
 */

#include "je_common.h"

struct CGuiExtent {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CGuiScrollBar {
public:
    virtual ~CGuiScrollBar();
    virtual void SetExtent(const CGuiExtent& extent);

    CGuiExtent m_extent;
    uint8_t m_pad14[0x84];
    int32_t m_nMaxValue;
    int32_t m_nCurrentValue;

    void SetCurrentValue(int32_t nValue);
};

void CGuiScrollBar::SetCurrentValue(int32_t nValue) {
    if (nValue < 0) {
        nValue = 0;
    } else if (nValue > m_nMaxValue) {
        nValue = m_nMaxValue;
    }
    m_nCurrentValue = nValue;
    SetExtent(m_extent);
}
