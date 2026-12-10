// Function: je_crt_005339d0
// Address:  0x005339d0 (306 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:08:26.399Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005339d0
/*
 * Notes:
 * CGuiMessageBox::RecalculateLayout dynamically measures wrapped body text, computes minimum dialog dimensions from button and border metrics, centers the message label horizontally, repositions dialog buttons, updates total panel height, and centers the dialog on screen.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CGuiMessageBox*`, `ecx`, inherits `CGuiControlBase` with `CGuiRect m_Rect` at `+0x04` and virtual `SetExtent(CGuiRect*)` at `vtable+0x04`):
 *   - `+0x60`: `CGuiStyleInfo* m_pStyleInfo` (contains `CGuiFontMetrics m_Metrics` at `+0x58`).
 *   - `+0xd4`: `CGuiControlBase m_Label` (embedded label control with `m_Rect` at `this+0xd8`).
 *   - `+0x230`: `CGuiTextRenderer m_TextBox` (`ComputeLineWidth(int32_t)` and `ComputeTextHeight(int32_t)`).
 *   - `+0x2cc`: `int32_t m_nButtonHeight`, `+0x2d0`: `int32_t m_nMinButtonWidth`, `+0x2d4`: `int32_t m_nButtonY`.
 *   - `+0x594`: `int32_t m_nExtraWidth` (added to minimum width when bit 1 (`0x2`) of `m_nDialogFlags` at `+0x5c0` is set).
 * 
 * Algorithm and codegen notes:
 * - Increments `nLines` from 1 in a `do-while` loop until `ComputeLineWidth(nLines) <= 400`, applies the measured width to `m_Label`, queries `ComputeTextHeight(-1)`, and pads label width and height by `10` pixels.
 * - Computes `rectPanel.w = rectLabel.w + 40` and clamps it up to `m_nMinButtonWidth + m_pStyleInfo->GetPaddingWidth() * 4` (+ `m_nExtraWidth` when flag `0x2` is set).
 * - Centers `rectLabel.x = (rectPanel.w - rectLabel.w) / 2` (signed `cdq; sub; sar 1`), lays out buttons, sets `rectPanel.h = m_nButtonY + m_nButtonHeight + 20`, and calls `CenterDialog()`.
 * - Caching `CGuiTextRenderer* pText = &m_TextBox` orders `lea ebx, [esi+0x230]` ahead of `xor edi, edi`, and forwarding through `CGuiStyleInfo::GetPaddingWidth()` emits `mov eax, [esi+0x60]; lea ecx, [eax+0x58]` for an exact 97/97 match.
 */

#include "je_common.h"

struct CGuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

class CGuiControlBase {
public:
    virtual void V00() {}
    virtual void SetExtent(CGuiRect* pRect) {}

    CGuiRect m_Rect;
};

class CGuiTextRenderer {
public:
    int32_t ComputeLineWidth(int32_t nMaxLines);
    int32_t ComputeTextHeight(int32_t nLineLimit);
};

class CGuiFontMetrics {
public:
    int32_t GetPaddingWidth();
};

class CGuiStyleInfo {
public:
    uint8_t m_pad00[0x58];
    CGuiFontMetrics m_Metrics;

    int32_t GetPaddingWidth() { return m_Metrics.GetPaddingWidth(); }
};

class CGuiMessageBox : public CGuiControlBase {
public:
    uint8_t m_pad14[0x4c];
    CGuiStyleInfo* m_pStyleInfo;
    uint8_t m_pad64[0x70];
    CGuiControlBase m_Label;
    uint8_t m_padE8[0x148];
    CGuiTextRenderer m_TextBox;
    uint8_t m_pad231[0x9b];
    int32_t m_nButtonHeight;
    int32_t m_nMinButtonWidth;
    int32_t m_nButtonY;
    uint8_t m_pad2D8[0x2bc];
    int32_t m_nExtraWidth;
    uint8_t m_pad598[0x28];
    uint32_t m_nDialogFlags;

    void LayoutButtons();
    void CenterDialog();
    void RecalculateLayout();
};

void CGuiMessageBox::RecalculateLayout() {
    CGuiTextRenderer* pText = &m_TextBox;
    int32_t nLines = 0;
    int32_t nWidth;
    do {
        nLines++;
        nWidth = pText->ComputeLineWidth(nLines);
    } while (nWidth > 400);

    CGuiRect rectLabel = m_Label.m_Rect;
    rectLabel.w = nWidth;
    m_Label.SetExtent(&rectLabel);

    int32_t nHeight = m_TextBox.ComputeTextHeight(-1);
    rectLabel.w += 10;
    rectLabel.h = nHeight + 10;
    m_Label.SetExtent(&rectLabel);

    int32_t nMinWidth = m_nMinButtonWidth;
    CGuiRect rectPanel = m_Rect;
    rectPanel.w = rectLabel.w + 40;

    nMinWidth += m_pStyleInfo->GetPaddingWidth() * 4;
    if (m_nDialogFlags & 2) {
        nMinWidth += m_nExtraWidth;
    }
    if (rectPanel.w <= nMinWidth) {
        rectPanel.w = nMinWidth;
    }
    SetExtent(&rectPanel);

    rectLabel.x = (rectPanel.w - rectLabel.w) / 2;
    m_Label.SetExtent(&rectLabel);

    LayoutButtons();

    rectPanel.h = m_nButtonY + m_nButtonHeight + 20;
    SetExtent(&rectPanel);

    CenterDialog();
}
