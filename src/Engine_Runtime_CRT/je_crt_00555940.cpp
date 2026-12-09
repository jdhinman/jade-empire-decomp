// Function: je_crt_00555940
// Address:  0x00555940 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:26:04.616Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555940
/*
 * Notes:
 * CGuiDynamicTextBox::SetFormattedText updates a dynamic GUI text box's string and style settings, and when auto-resizing is enabled, reflows the panel dimensions in two passes to fit the rendered content.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiDynamicTextBox`, storing its 16-byte `SGuiExtent m_Extent` (`left, top, width, height`) at `+0x4`, `CGuiTextRenderer m_InnerRenderer` at `+0x308`, and `CGuiTextRenderer m_TextElement` at `+0x364`.
 * - Stack arguments (`__thiscall`, `ret 0x18` = 24 bytes): `const char* sText` (`+0x0`), 16-byte `SGuiTextStyle style` passed by value (`+0x4..+0x13`, with `m_bAutoResize` at `+0x10`), and `int nMeasureFlags` (`+0x14`).
 * 
 * Algorithm & Side Effects:
 * - Calls `m_TextElement.SetText(sText)` and `m_TextElement.SetTextStyle(&style)`.
 * - If `style.m_bAutoResize != 0`:
 *   1. Copies `m_Extent` into `rBounds` and calls `ResizePanel(m_InnerRenderer.GetContentWidth(nMeasureFlags) + rBounds.m_nHeight, rBounds.m_nHeight)`.
 *   2. Computes `nHeightDelta = m_InnerRenderer.GetLineHeight(-1) - rBounds.m_nHeight`.
 *   3. Re-reads `rBounds = m_Extent` and calls `ResizePanel(rBounds.m_nWidth + nHeightDelta, m_InnerRenderer.GetLineHeight(-1))`.
 * 
 * Compiler Codegen:
 * - Passing `m_InnerRenderer.GetContentWidth(nMeasureFlags) + rBounds.m_nHeight` inline inside `ResizePanel(...)` pushes `ebx` (`rBounds.m_nHeight`) before evaluating `GetContentWidth`, matching the exact 63-instruction schedule and `sub esp, 0x10` frame.
 */

#include "je_common.h"

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct SGuiTextStyle {
    int m_nAlign;
    int m_nWrapMode;
    int m_nPadding;
    int m_bAutoResize;
};

class CGuiTextRenderer {
public:
    void SetText(const char* sText);
    void SetTextStyle(const SGuiTextStyle* pStyle);
    int GetLineHeight(int nLineIndex);
    int GetContentWidth(int nFlags);
};

class CGuiDynamicTextBox {
public:
    void ResizePanel(int nWidth, int nHeight);
    void SetFormattedText(const char* sText, SGuiTextStyle style, int nMeasureFlags);

    unsigned char m_padA[0x4];
    SGuiExtent m_Extent;
    unsigned char m_padB[0x2f4];
    CGuiTextRenderer m_InnerRenderer;
    unsigned char m_padC[0x5b];
    CGuiTextRenderer m_TextElement;
};

void CGuiDynamicTextBox::SetFormattedText(const char* sText, SGuiTextStyle style, int nMeasureFlags) {
    m_TextElement.SetText(sText);
    m_TextElement.SetTextStyle(&style);
    if (style.m_bAutoResize != 0) {
        SGuiExtent rBounds = m_Extent;
        ResizePanel(m_InnerRenderer.GetContentWidth(nMeasureFlags) + rBounds.m_nHeight, rBounds.m_nHeight);
        int nHeightDelta = m_InnerRenderer.GetLineHeight(-1) - rBounds.m_nHeight;
        rBounds = m_Extent;
        ResizePanel(rBounds.m_nWidth + nHeightDelta, m_InnerRenderer.GetLineHeight(-1));
    }
}
