// Function: je_ui_00520170
// Address:  0x00520170 (265 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:56:16.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00520170
/*
 * Notes:
 * CGuiScrollBar::GetValueFromPosition maps a 1D screen-space drag coordinate along a GUI scrollbar track to an integer scroll index in `[0, m_nMaxValue]` for either vertical or horizontal orientation in the Aurora GUI subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (`CGuiScrollBar*`):
 *   - `+0x004` (`CGuiRect m_rect`): outer scrollbar bounding box `(x, y, w, h)`.
 *   - `+0x098` (`int32_t m_nMaxValue`): maximum scroll value corresponding to the end of the track.
 *   - `+0x17c` (`CGuiRect m_thumb.m_rect`): draggable thumb subcontrol bounding box.
 *   - `+0x214` (`CGuiRect m_arrow.m_rect`): end-cap arrow button bounding box (two arrows occupy `2 * arrow.h` vertically or `2 * arrow.w` horizontally).
 * - `nCoord` (`int32_t`, `[esp+0x44]`): input screen-space Y coordinate (vertical) or X coordinate (horizontal).
 * 
 * Algorithm and edge cases:
 * Snapshots the scrollbar, thumb, and arrow rectangles into a 3-element `CGuiRect` array (`aRects[2] = bar`, `aRects[0] = thumb`, `aRects[1] = arrow`). Selects vertical orientation when `m_rect.h > m_rect.w` and horizontal otherwise. Along the active axis, computes the track start `nMin = max(0, bar.origin + arrow.extent)` and usable travel span `nSpan = max(1, bar.extent - 2 * arrow.extent - thumb.extent)`. Computes `nPos = nCoord - nMin`: if `nPos <= 0` or `nSpan <= 1`, returns `0`; if `nPos >= nSpan`, returns `m_nMaxValue`; otherwise returns `(m_nMaxValue * nPos) / nSpan`.
 * 
 * Compiler codegen notes:
 * Storing the three 16-byte rectangles in `CGuiRect aRects[3]` initialized in `(bar, thumb, arrow)` order prevents MSVC 7.1 from overlaying `rcArrow` and `rcBar`, generating the exact `0x30`-byte stack frame with all four callee-saved pushes at the prologue (`L1..L4`). Ternary `< 0 ? 0 : x` emits branchless `xor; test; setl; sub 1; and`, matching all 102 instructions with `stack_delta == 0`.
 */

#include "je_common.h"

struct CGuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct CGuiSubControl {
    CGuiRect m_rect;

    inline CGuiRect GetRect() { return m_rect; }
};

struct CGuiScrollBar {
    uint32_t m_vtable;
    CGuiRect m_rect;
    uint8_t m_pad14[0x84];
    int32_t m_nMaxValue;
    uint8_t m_pad9c[0xe0];
    CGuiSubControl m_thumb;
    uint8_t m_pad18c[0x88];
    CGuiSubControl m_arrow;

    inline CGuiRect GetRect() { return m_rect; }
    int32_t GetValueFromPosition(int32_t nCoord);
};

int32_t CGuiScrollBar::GetValueFromPosition(int32_t nCoord) {
    CGuiRect aRects[3];
    aRects[2] = GetRect();
    aRects[0] = m_thumb.GetRect();
    aRects[1] = m_arrow.GetRect();

    if (m_rect.h > m_rect.w) {
        int32_t nMin = (aRects[2].y + aRects[1].h < 0) ? 0 : (aRects[2].y + aRects[1].h);
        int32_t nRawSpan = aRects[2].h - 2 * aRects[1].h - aRects[0].h;
        int32_t nSpan = (nRawSpan < 1) ? 1 : nRawSpan;
        int32_t nPos = nCoord - nMin;
        if (nPos <= 0 || nSpan <= 1) {
            return 0;
        }
        if (nPos >= nSpan) {
            return m_nMaxValue;
        }
        return (m_nMaxValue * nPos) / nSpan;
    } else {
        int32_t nMin = (aRects[2].x + aRects[1].w < 0) ? 0 : (aRects[2].x + aRects[1].w);
        int32_t nRawSpan = aRects[2].w - 2 * aRects[1].w - aRects[0].w;
        int32_t nSpan = (nRawSpan < 1) ? 1 : nRawSpan;
        int32_t nPos = nCoord - nMin;
        if (nPos <= 0 || nSpan <= 1) {
            return 0;
        }
        if (nPos >= nSpan) {
            return m_nMaxValue;
        }
        return (m_nMaxValue * nPos) / nSpan;
    }
}
