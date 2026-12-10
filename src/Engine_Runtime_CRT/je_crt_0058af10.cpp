// Function: je_crt_0058af10
// Address:  0x0058af10 (362 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:25:21.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058af10
/*
 * Notes:
 * CGuiDialogBox::RecalculateExtents recomputes the bounding rectangle of a dialogue box panel and vertically repositions its visible child controls and scrollable list control relative to screen height and background border margins.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CGuiDialogBox*`, in `ecx`/`esi`): holds `SGuiExtent m_Extent` (`{left, top, width, height}`) at `+0x04`, `CGuiHost* m_pGuiHost` at `+0x28`, `CGuiBackground* m_pBackground` at `+0x60` (with embedded `CGuiBorder m_Border` at `+0x58`), and three embedded 496-byte `CGuiControl` children: `m_SubControl1` (`+0xd4`), `m_SubControl2` (`+0x2c4`), and `m_ListControl` (`+0x4b4`), each storing `m_Extent` at `+0x04` and visibility flag bit 1 (`& 2`) at `+0x38`.
 * - `CGuiManager`: exposes `SScreenMetrics* m_pScreenMetrics` at `+0x64` (`m_nHeight` at `+0x08`) and `m_bAltMetrics` at `+0x6c`.
 * 
 * Algorithm & Side Effects:
 * Computes the required total height via `ComputeTotalHeight()`, determines the anchor bottom from `m_pScreenMetrics->m_nHeight` clamped to `480` when `m_pScreenMetrics` or `m_bAltMetrics` is non-null (or `rcPanel.height + rcPanel.top` otherwise), sets `rcPanel.top = nBottom - nHeight` and `rcPanel.height = nHeight`, and applies `SetExtent(&rcPanel)`. Starts `nCurY` at `GetBackground()->m_Border.GetTopMargin()`, stacks visible `m_SubControl1` and `m_SubControl2` vertically, and resizes `m_ListControl.height` to `rcPanel.height - 2 * GetTopMargin()`.
 * 
 * Codegen Notes:
 * Using inline `Clamp480` in the `if / else if` chain and inline `GetBackground()` reproduces the shared tail clamp at L34, `mov eax; lea ecx, [eax+0x58]`, and all 113 instructions at 100%.
 */

struct SGuiExtent {
    int left;
    int top;
    int width;
    int height;
};

struct SScreenMetrics {
    int m_nPad0[2];
    int m_nHeight;
};

class CGuiManager {
public:
    int m_nPad0[25];
    SScreenMetrics* m_pScreenMetrics;
    int m_nPad68;
    int m_bAltMetrics;
};

class CGuiHost {
public:
    virtual CGuiManager* GetGuiManager();
};

class CGuiBorder {
public:
    int GetTopMargin();
};

class CGuiBackground {
public:
    int m_nPad0[22];
    CGuiBorder m_Border;
};

class CGuiControl {
public:
    virtual void VSlot0();
    virtual void SetExtent(const SGuiExtent* pExtent);

    SGuiExtent m_Extent;
    int m_nPad14[9];
    unsigned int m_nFlags;
    int m_nPad3C[109];
};

class CGuiDialogBox {
public:
    virtual void VSlot0();
    virtual void SetExtent(const SGuiExtent* pExtent);

    SGuiExtent m_Extent;
    int m_nPad14[5];
    CGuiHost* m_pGuiHost;
    int m_nPad2C[13];
    CGuiBackground* m_pBackground;
    CGuiBackground* GetBackground() { return m_pBackground; }
    int m_nPad64[28];
    CGuiControl m_SubControl1;
    CGuiControl m_SubControl2;
    CGuiControl m_ListControl;

    int Clamp480(int v) { return v > 480 ? 480 : v; }
    int ComputeTotalHeight();
    void RecalculateExtents();
};

void CGuiDialogBox::RecalculateExtents() {
    int nHeight = ComputeTotalHeight();
    SGuiExtent rcPanel = m_Extent;

    int nBottom;
    if (m_pGuiHost->GetGuiManager()->m_pScreenMetrics != 0) {
        nBottom = Clamp480(m_pGuiHost->GetGuiManager()->m_pScreenMetrics->m_nHeight);
    } else if (m_pGuiHost->GetGuiManager()->m_bAltMetrics != 0) {
        nBottom = Clamp480(m_pGuiHost->GetGuiManager()->m_pScreenMetrics->m_nHeight);
    } else {
        nBottom = rcPanel.height + rcPanel.top;
    }

    rcPanel.top = nBottom - nHeight;
    rcPanel.height = nHeight;
    SetExtent(&rcPanel);

    int nCurY = GetBackground()->m_Border.GetTopMargin();
    if (m_SubControl1.m_nFlags & 2) {
        SGuiExtent rcSub = m_SubControl1.m_Extent;
        rcSub.top = nCurY;
        m_SubControl1.SetExtent(&rcSub);
        nCurY += rcSub.height;
    }

    if (m_SubControl2.m_nFlags & 2) {
        SGuiExtent rcSub = m_SubControl2.m_Extent;
        rcSub.top = nCurY;
        m_SubControl2.SetExtent(&rcSub);
    }

    SGuiExtent rcList = m_ListControl.m_Extent;
    rcList.height = rcPanel.height - GetBackground()->m_Border.GetTopMargin() * 2;
    m_ListControl.SetExtent(&rcList);
}
