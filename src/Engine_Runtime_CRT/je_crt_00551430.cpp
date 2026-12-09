// Function: je_crt_00551430
// Address:  0x00551430 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:25:12.923Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00551430
/*
 * Notes:
 * CGuiTooltipScreen::UpdateLayout performs per-frame panel update and deferred right-alignment of an embedded sub-control once asynchronous text loading completes.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiTooltipScreen` (derived from `CGuiBasePanel`), containing:
 *   - `SGuiExtent m_BoundsExtent` (`left, top, width, height`) at `+0x434`
 *   - `CGuiAsyncText m_AsyncText` at `+0x444`
 *   - `CGuiSubControl m_AlignControl` at `+0x4f4` (virtual `SetExtent(const SGuiExtent*)` at vtable `+0x4`, embedded `SGuiExtent m_Extent` at `+0x4f8`)
 *   - `CGuiTextLabel m_MeasureLabel` at `+0x650`
 *   - `int m_bPendingAlign` at `+0x1490`.
 * - Stack argument (`__thiscall`, `ret 0x4`): `int nDeltaMs`.
 * 
 * Algorithm & Side Effects:
 * - Calls base `CGuiBasePanel::OnUpdate(nDeltaMs)`.
 * - If `m_bPendingAlign != 0` and `m_AsyncText.IsLoading() == 0`, copies both `m_AlignControl.m_Extent` and `m_BoundsExtent` to the stack (`sub esp, 0x20`), measures `nContentWidth = m_MeasureLabel.GetContentWidth(1)`, sets `rControl.m_nWidth = nContentWidth` and `rControl.m_nLeft = max(rBounds.m_nLeft, rBounds.m_nLeft + rBounds.m_nWidth - nContentWidth)`, applies the updated extent via `m_AlignControl.SetExtent(&rControl)`, and clears `m_bPendingAlign = 0`.
 * 
 * Compiler Codegen:
 * - Copying the two 16-byte extents onto the stack reproduces the exact `sub esp, 0x20` frame and interleaved field loads/stores around `GetContentWidth(1)`.
 */

#include "je_common.h"

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiAsyncText {
public:
    int IsLoading();
};

class CGuiTextLabel {
public:
    int GetContentWidth(int bIncludeMargin);
};

class CGuiSubControl {
public:
    virtual ~CGuiSubControl();
    virtual void SetExtent(const SGuiExtent* pExtent);

    SGuiExtent m_Extent;
};

class CGuiBasePanel {
public:
    void OnUpdate(int nDeltaMs);
};

class CGuiTooltipScreen : public CGuiBasePanel {
public:
    void UpdateLayout(int nDeltaMs);

    unsigned char m_padA[0x434];
    SGuiExtent m_BoundsExtent;
    CGuiAsyncText m_AsyncText;
    unsigned char m_padB[0xaf];
    CGuiSubControl m_AlignControl;
    unsigned char m_padC[0x148];
    CGuiTextLabel m_MeasureLabel;
    unsigned char m_padD[0xe3f];
    int m_bPendingAlign;
};

void CGuiTooltipScreen::UpdateLayout(int nDeltaMs) {
    CGuiBasePanel::OnUpdate(nDeltaMs);
    if (m_bPendingAlign != 0 && m_AsyncText.IsLoading() == 0) {
        SGuiExtent rControl = m_AlignControl.m_Extent;
        SGuiExtent rBounds = m_BoundsExtent;
        int nContentWidth = m_MeasureLabel.GetContentWidth(1);
        rControl.m_nWidth = nContentWidth;
        rControl.m_nLeft = rBounds.m_nLeft + (rBounds.m_nWidth - nContentWidth);
        if (rControl.m_nLeft < rBounds.m_nLeft) {
            rControl.m_nLeft = rBounds.m_nLeft;
        }
        m_AlignControl.SetExtent(&rControl);
        m_bPendingAlign = 0;
    }
}
