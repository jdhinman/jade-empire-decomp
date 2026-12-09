// Function: je_crt_0055d6c0
// Address:  0x0055d6c0 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:29:16.403Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d6c0
/*
 * Notes:
 * Recalculates the width and height of a popup GUI panel from its embedded formatted text display, horizontally centers it within a 640-pixel screen width, and resizes its background child control to match.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI popup/notification panel layout (`CGuiCenteredPopupPanel::ResizeAndCenterToText`). Keeps the popup box snugly fitted around dynamically formatted text with fixed horizontal (50 px) and vertical (14 px) padding.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiCenteredPopupPanel*` (derives from `CGuiBaseControl`, virtual `+0x04` `SetExtent(SGuiExtent*)`):
 *   - `+0x04`: `SGuiExtent m_extent` (`left`, `top`, `width`, `height`)
 *   - `+0xd4`: `CGuiBaseControl m_backgroundBox` (`+0xd4` vtable, `+0xd8` `SGuiExtent m_extent`)
 *   - `+0x230`: `CGuiTextDisplay m_textDisplay` (`GetFormattedWidth` at `0x5277e0`, `GetFormattedHeight` at `0x5277c0`)
 * 
 * Algorithm & Side Effects:
 * 1. Copies `m_extent` to a local `panelExtent`.
 * 2. Sets `panelExtent.m_nWidth = m_textDisplay.GetFormattedWidth(1) + 50` and `panelExtent.m_nHeight = m_textDisplay.GetFormattedHeight(-1) + 14`.
 * 3. Computes centered `panelExtent.m_nLeft = (640 - panelExtent.m_nWidth) / 2` and applies it via virtual `SetExtent(&panelExtent)`.
 * 4. Copies `m_backgroundBox.m_extent` to a local `bgExtent`, zeroes `m_nLeft` and `m_nTop`, copies `panelExtent.m_nWidth` and `panelExtent.m_nHeight`, and applies via `m_backgroundBox.SetExtent(&bgExtent)`.
 * 
 * Edge Cases & Invariants:
 * - Straight-line layout with no conditional branches; signed division `(640 - width) / 2` handles widths exceeding 640 pixels cleanly.
 * 
 * Compiler Codegen:
 * MSVC 7.1 allocates a 0x20-byte stack frame for the two 16-byte `SGuiExtent` locals, lowers signed `/ 2` to `cdq; sub eax, edx; sar eax, 1`, and preserves dead initial copies of `bgExtent` before overwriting all four fields.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiBaseControl {
public:
    virtual void V00();
    virtual void SetExtent(SGuiExtent* pExtent);

    SGuiExtent m_extent;
};

class CGuiTextDisplay {
public:
    int GetFormattedWidth(int bIncludeMargin);
    int GetFormattedHeight(int nMaxLines);
};

class CGuiCenteredPopupPanel : public CGuiBaseControl {
public:
    unsigned char m_pad14[0xc0];
    CGuiBaseControl m_backgroundBox;
    unsigned char m_padE8[0x148];
    CGuiTextDisplay m_textDisplay;

    void ResizeAndCenterToText();
};

void CGuiCenteredPopupPanel::ResizeAndCenterToText() {
    SGuiExtent panelExtent = m_extent;
    panelExtent.m_nWidth = m_textDisplay.GetFormattedWidth(1) + 50;
    panelExtent.m_nHeight = m_textDisplay.GetFormattedHeight(-1) + 14;
    panelExtent.m_nLeft = (640 - panelExtent.m_nWidth) / 2;
    SetExtent(&panelExtent);

    SGuiExtent bgExtent = m_backgroundBox.m_extent;
    bgExtent.m_nLeft = 0;
    bgExtent.m_nTop = 0;
    bgExtent.m_nWidth = panelExtent.m_nWidth;
    bgExtent.m_nHeight = panelExtent.m_nHeight;
    m_backgroundBox.SetExtent(&bgExtent);
}
