// Function: je_crt_0057f570
// Address:  0x0057f570 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:40:20.472Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057f570
/*
 * Notes:
 * CGuiStatusIconBar::UpdateSpecialGlow positions and shows or hides the two layered highlight glow widgets (`m_GlowBack` and `m_GlowFront`) around status icon type `7` on the HUD status icon bar.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiStatusIconBar`, embedding two `0x1f0`-byte `CGuiGlowElement` controls at `+0xd4` (`m_GlowBack`) and `+0x2c4` (`m_GlowFront`).
 * - Each `CGuiGlowElement` exposes virtual `SetExtent(const SGuiExtent*)` at vtable `+0x4`, its 16-byte `SGuiExtent m_Extent` (`left, top, width, height`) at `+0x4`, and `unsigned int m_nFlags` at `+0x38` (bit `0x2` controls visibility).
 * 
 * Algorithm & Side Effects:
 * - Initializes `rIconExt.m_nHeight = 0` and `rIconExt.m_nTop = 0`, then queries `GetIconExtent(7, &rIconExt)`.
 * - If icon type `7` is not present, hides both `m_GlowBack` and `m_GlowFront` by clearing bit `0x2` (`SetVisible(0)`) and returns.
 * - Otherwise enables visibility (`SetVisible(1)`) on both elements, copies `rGlow = m_GlowBack.m_Extent`, vertically centers it on `rIconExt` via `rGlow.m_nTop = (rIconExt.m_nHeight >> 1) - (rGlow.m_nHeight >> 1) + rIconExt.m_nTop`, assigns `rIconExt = rGlow`, applies `m_GlowBack.SetExtent(&rIconExt)`, then offsets `rIconExt.m_nLeft += 2` and `rIconExt.m_nTop += 2` for `m_GlowFront.SetExtent(&rIconExt)`.
 * 
 * Compiler Codegen:
 * - Inline `CGuiGlowElement::SetVisible(int)` preserves `lea ecx, [edi+0xd4]` / `lea esi, [edi+0x2c4]` addressing and `or [reg+0x38], eax`, and copying `rGlow` into `rIconExt` reproduces the exact 32-byte frame and 61-instruction schedule.
 */

#include "je_common.h"

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiGlowElement {
public:
    virtual ~CGuiGlowElement();
    virtual void SetExtent(const SGuiExtent* pExtent);

    void SetVisible(int bVis) {
        if (bVis) {
            m_nFlags |= 2u;
        } else {
            m_nFlags &= ~2u;
        }
    }

    SGuiExtent m_Extent;
    unsigned char m_padA[0x24];
    unsigned int m_nFlags;
    unsigned char m_padB[0x1b4];
};

class CGuiStatusIconBar {
public:
    int GetIconExtent(int nIconType, SGuiExtent* pOutExtent);
    void UpdateSpecialGlow();

    unsigned char m_padA[0xd4];
    CGuiGlowElement m_GlowBack;
    CGuiGlowElement m_GlowFront;
};

void CGuiStatusIconBar::UpdateSpecialGlow() {
    SGuiExtent rIconExt;
    rIconExt.m_nHeight = 0;
    rIconExt.m_nTop = 0;

    if (!GetIconExtent(7, &rIconExt)) {
        m_GlowBack.SetVisible(0);
        m_GlowFront.SetVisible(0);
        return;
    }

    m_GlowBack.SetVisible(1);
    m_GlowFront.SetVisible(1);

    SGuiExtent rGlow = m_GlowBack.m_Extent;
    rGlow.m_nTop = (rIconExt.m_nHeight >> 1) - (rGlow.m_nHeight >> 1) + rIconExt.m_nTop;
    rIconExt = rGlow;
    m_GlowBack.SetExtent(&rIconExt);

    rIconExt.m_nLeft += 2;
    rIconExt.m_nTop += 2;
    m_GlowFront.SetExtent(&rIconExt);
}
