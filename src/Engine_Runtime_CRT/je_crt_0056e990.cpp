// Function: je_crt_0056e990
// Address:  0x0056e990 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:39:32.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e990
/*
 * Notes:
 * Updates the text and color of a drop-shadowed GUI label control (both foreground and shadow text layers), sets the shadow alpha to `0.8f`, and optionally auto-resizes the control to fit the formatted text dimensions.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI shadowed label/tooltip control (`CGuiTooltipLabel::SetLabelText`). Synchronizes the primary text display (`+0x290`) and drop-shadow text display (`+0x480`), then resizes the outer extent via `ResizeToDimensions` (`0x56e8f0`) when `bAutoResize` is non-zero.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiTooltipLabel*` containing:
 *   - `+0x04`: `SGuiExtent m_extent` (`left, top, width, height`)
 *   - `+0x234`: `CGuiTextSubControl m_measureText` (`GetFormattedWidth` at `0x5277e0`, `GetFormattedHeight` at `0x5277c0`)
 *   - `+0x290`: `CGuiTextSubControl m_mainText` (`SetTextString` at `0x529280`, `SetTextColor` at `0x5276a0`)
 *   - `+0x480`: `CGuiTextSubControl m_shadowText`
 *   - `+0x4ac`: `float m_fShadowAlpha` (`0.8f` = `0x3f4ccccd`)
 * - `szText` (`const char*`), `vColor` (`SGuiColorVec`, 12 bytes by value), `bAutoResize` (`int`), `bIncludeMargin` (`int`).
 * 
 * Algorithm & Side Effects:
 * 1. Sets string and color on `m_mainText` (`&vColor`) and `m_shadowText` (`&g_vShadowTextColor` at `0x76cc74`), and writes `m_fShadowAlpha = 0.8f`.
 * 2. If `bAutoResize != 0`, copies `m_extent`, calls `ResizeToDimensions(m_measureText.GetFormattedWidth(bIncludeMargin), ext.m_nHeight)`, re-copies `m_extent`, and calls `ResizeToDimensions(ext.m_nWidth, m_measureText.GetFormattedHeight(-1))`.
 * 
 * Edge Cases & Invariants:
 * - When `bAutoResize == 0`, only updates text, colors, and shadow alpha without querying formatted dimensions.
 * 
 * Compiler Codegen:
 * MSVC 7.1 reserves `0x10` bytes on the stack for the local `SGuiExtent` copy, passes `&vColor` directly from its by-value stack parameter slot (`[esp+0x24]`), and only saves/restores `ebp` inside the `bAutoResize` branch.
 */

struct SGuiColorVec {
    float r;
    float g;
    float b;
};

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

extern SGuiColorVec g_vShadowTextColor;

class CGuiTextSubControl {
public:
    int GetFormattedWidth(int bIncludeMargin);
    int GetFormattedHeight(int nMaxLines);
    void SetTextColor(SGuiColorVec* pColor);
    void SetTextString(const char* szText);
};

class CGuiTooltipLabel {
public:
    unsigned char m_pad00[0x4];
    SGuiExtent m_extent;
    unsigned char m_pad14[0x220];
    CGuiTextSubControl m_measureText;
    unsigned char m_pad235[0x5b];
    CGuiTextSubControl m_mainText;
    unsigned char m_pad291[0x1ef];
    CGuiTextSubControl m_shadowText;
    unsigned char m_pad481[0x2b];
    float m_fShadowAlpha;

    void ResizeToDimensions(int nWidth, int nHeight);
    void SetLabelText(const char* szText, SGuiColorVec vColor, int bAutoResize, int bIncludeMargin);
};

void CGuiTooltipLabel::SetLabelText(const char* szText, SGuiColorVec vColor, int bAutoResize, int bIncludeMargin) {
    m_mainText.SetTextString(szText);
    m_mainText.SetTextColor(&vColor);
    m_shadowText.SetTextString(szText);
    m_shadowText.SetTextColor(&g_vShadowTextColor);
    m_fShadowAlpha = 0.8f;

    if (bAutoResize) {
        SGuiExtent ext = m_extent;
        ResizeToDimensions(m_measureText.GetFormattedWidth(bIncludeMargin), ext.m_nHeight);
        ext = m_extent;
        ResizeToDimensions(ext.m_nWidth, m_measureText.GetFormattedHeight(-1));
    }
}
