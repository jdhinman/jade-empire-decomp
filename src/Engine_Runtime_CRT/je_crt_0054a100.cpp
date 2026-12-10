// Function: je_crt_0054a100
// Address:  0x0054a100 (257 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:01:39.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054a100
/*
 * Notes:
 * CGuiLayoutDialog::UpdatePanelBounds (0x0054A100) synchronizes the bounding rectangles of three paired UI panels with their corresponding layout sub-frames, expanding each panel's rectangle outward on all four sides by the panel's border thickness.
 * 
 * Parameters (thiscall):
 * - this (ECX): CGuiLayoutDialog* dialog/screen instance containing the panel and sub-frame arrays.
 * 
 * Key Structure Offsets:
 * - CGuiLayoutDialog + 0x2990: CGuiPanel m_aPanels[3] (stride 0x2C4 bytes: panels at +0x2990, +0x2C54, +0x2F18).
 * - CGuiPanel vtable + 0x04: virtual void SetRect(const CGuiRect* pRect).
 * - CGuiPanel + 0x1C4: CGuiBorder m_border (borders at +0x2B54, +0x2E18, +0x30DC), exposing int32_t GetBorderSize() (0x00526C10).
 * - CGuiLayoutDialog + 0x31DC: CGuiSubFrame m_aSubFrames[3] (stride 0x22C bytes), each storing a 16-byte CGuiRect (`m_nX`, `m_nY`, `m_nWidth`, `m_nHeight`) at sub-frame offset +0x04 (offsets +0x31E0, +0x340C, +0x3638).
 * 
 * Algorithm & Side Effects:
 * For each of the three panel indices i = 0, 1, 2 in sequence:
 * 1. Copies m_aSubFrames[i].m_rect into a stack-local CGuiRect rc.
 * 2. Queries nBorder = m_aPanels[i].m_border.GetBorderSize().
 * 3. Inflates the rectangle: `rc.m_nX -= nBorder`, `rc.m_nY -= nBorder`, `rc.m_nWidth += nBorder * 2`, `rc.m_nHeight += nBorder * 2`.
 * 4. Applies the adjusted bounds via virtual call `m_aPanels[i].SetRect(&rc)`.
 * 
 * Compiler Codegen Notes:
 * Writing the three panel updates straight-line sharing a single local `CGuiRect rc` (16-byte frame `sub esp, 0x10`) reproduces the exact unrolled 69-instruction sequence with `add eax, eax` for `nBorder * 2` and direct memory `sub`/`add` updates to `[esp+0x4..0x10]`.
 */

#include "je_common.h"

struct CGuiRect {
    int32_t m_nX;
    int32_t m_nY;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CGuiBorder {
public:
    uint8_t m_pad00[0x100];

    int32_t GetBorderSize();
};

class CGuiPanel {
public:
    virtual void V00();
    virtual void SetRect(const CGuiRect* pRect);

    uint8_t m_pad04[0x1C0];
    CGuiBorder m_border;
};

struct CGuiSubFrame {
    uint32_t m_nField00;
    CGuiRect m_rect;
    uint8_t m_pad14[0x218];
};

class CGuiLayoutDialog {
public:
    uint8_t m_pad00[0x2990];
    CGuiPanel m_aPanels[3];
    CGuiSubFrame m_aSubFrames[3];

    void UpdatePanelRect(int32_t i) {
        CGuiRect rc = m_aSubFrames[i].m_rect;
        int32_t nBorder = m_aPanels[i].m_border.GetBorderSize();
        rc.m_nX -= nBorder;
        rc.m_nY -= nBorder;
        rc.m_nWidth += nBorder * 2;
        rc.m_nHeight += nBorder * 2;
        m_aPanels[i].SetRect(&rc);
    }

    void UpdatePanelBounds();
};

void CGuiLayoutDialog::UpdatePanelBounds() {
    CGuiRect rc;
    int32_t nBorder;

    rc = m_aSubFrames[0].m_rect;
    nBorder = m_aPanels[0].m_border.GetBorderSize();
    rc.m_nX -= nBorder;
    rc.m_nY -= nBorder;
    rc.m_nWidth += nBorder * 2;
    rc.m_nHeight += nBorder * 2;
    m_aPanels[0].SetRect(&rc);

    rc = m_aSubFrames[1].m_rect;
    nBorder = m_aPanels[1].m_border.GetBorderSize();
    rc.m_nX -= nBorder;
    rc.m_nY -= nBorder;
    rc.m_nWidth += nBorder * 2;
    rc.m_nHeight += nBorder * 2;
    m_aPanels[1].SetRect(&rc);

    rc = m_aSubFrames[2].m_rect;
    nBorder = m_aPanels[2].m_border.GetBorderSize();
    rc.m_nX -= nBorder;
    rc.m_nY -= nBorder;
    rc.m_nWidth += nBorder * 2;
    rc.m_nHeight += nBorder * 2;
    m_aPanels[2].SetRect(&rc);
}
