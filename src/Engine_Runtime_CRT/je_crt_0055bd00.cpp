// Function: je_crt_0055bd00
// Address:  0x0055bd00 (272 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:17:36.872Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bd00
/*
 * Notes:
 * CGuiMessageBox::AutoResizeToText (VA 0x0055bd00, 272 bytes) dynamically sizes and centers a GUI message box and its embedded label control (__thiscall, 0 stack arguments) so that its text fits within two-thirds of the display width with a 16-pixel margin around all sides.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `ebx`): `CGuiMessageBox*` deriving from `CGuiControl`:
 *   - `+0x00`: vtable pointer (`SetRect` at `+0x04`)
 *   - `+0x04`: `CGuiRect m_Rect` (16-byte panel bounding rectangle: left, top, width, height)
 *   - `+0xd4`: embedded `CGuiControl m_Label` (vtable at `+0xd4`, `CGuiRect m_Rect` at `+0xd8`)
 *   - `+0x230`: embedded `CGuiTextLayout m_TextLayout` (`MeasureWidthForLines` at 0x005277e0, `MeasureHeight` at 0x005277c0)
 * - Global: `g_nScreenWidth` (0x0075b3b0, default 640).
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nMaxWidth = (g_nScreenWidth * 2) / 3` and initializes `nTextWidth = g_nScreenWidth + 1`, `nLines = 0`.
 * 2. Loops while `nTextWidth > nMaxWidth`, incrementing `nLines` and measuring `m_TextLayout.MeasureWidthForLines(nLines)`.
 * 3. Copies `m_Label.m_Rect` into `rcLabel`, sets `rcLabel.m_nWidth = nTextWidth`, and calls `(&m_Label)->SetRect(&rcLabel)` to re-wrap the label text.
 * 4. Measures the wrapped height via `nTextHeight = m_TextLayout.MeasureHeight(-1)`, updates `rcLabel` with a 16-pixel inset (`m_nLeft = 16`, `m_nTop = 16`, `m_nHeight = nTextHeight`), and re-applies `(&m_Label)->SetRect(&rcLabel)`.
 * 5. Copies `m_Rect` into `rcPanel`, centers it in 640x480 virtual GUI space (`(640 - rcLabel.m_nWidth) / 2`, `(480 - rcLabel.m_nHeight) / 2`) with 32-pixel total padding (`nTextWidth + 32`, `nTextHeight + 32`), and calls `SetRect(&rcPanel)`.
 * 
 * Compiler Codegen Notes:
 * - Signed division by 3 emits MSVC 7.1's `0x55555556` magic multiply; reading `rcLabel.m_nWidth`/`rcLabel.m_nHeight` for centering while adding 32 to `nTextWidth`/`nTextHeight` matches all 90 instructions with a 0x20-byte frame holding both 16-byte `CGuiRect` locals.
 */

#include "je_common.h"

extern int32_t g_nScreenWidth;

struct CGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

struct CGuiControl {
    virtual void VFunc00();
    virtual void SetRect(const CGuiRect* pRect);

    CGuiRect m_Rect;
};

struct CGuiTextLayout {
    int32_t MeasureHeight(int32_t nMaxLines);
    int32_t MeasureWidthForLines(int32_t nLineCount);
};

struct CGuiMessageBox : public CGuiControl {
    uint8_t m_pad14[0xc0];
    CGuiControl m_Label;
    uint8_t m_padE8[0x148];
    CGuiTextLayout m_TextLayout;

    void AutoResizeToText();
};

void CGuiMessageBox::AutoResizeToText() {
    int32_t nMaxWidth = (g_nScreenWidth * 2) / 3;
    int32_t nTextWidth = g_nScreenWidth + 1;
    int32_t nLines = 0;

    while (nTextWidth > nMaxWidth) {
        ++nLines;
        nTextWidth = m_TextLayout.MeasureWidthForLines(nLines);
    }

    CGuiRect rcLabel = m_Label.m_Rect;
    rcLabel.m_nWidth = nTextWidth;
    (&m_Label)->SetRect(&rcLabel);

    int32_t nTextHeight = m_TextLayout.MeasureHeight(-1);
    rcLabel.m_nLeft = 16;
    rcLabel.m_nTop = 16;
    rcLabel.m_nHeight = nTextHeight;
    (&m_Label)->SetRect(&rcLabel);

    CGuiRect rcPanel = m_Rect;
    rcPanel.m_nLeft = (640 - rcLabel.m_nWidth) / 2;
    rcPanel.m_nTop = (480 - rcLabel.m_nHeight) / 2;
    rcPanel.m_nWidth = nTextWidth + 32;
    rcPanel.m_nHeight = nTextHeight + 32;
    SetRect(&rcPanel);
}
