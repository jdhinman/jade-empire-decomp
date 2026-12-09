// Function: je_anim_00538540
// Address:  0x00538540 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:34:52.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00538540
/*
 * Notes:
 * CGuiSelectionGridScreen::AnimateHighlightTo smoothly animates the selection highlight frame from its current rectangle to surround a target control, padded outward by the highlight border thickness.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiSelectionGridScreen`, containing `SGuiExtent m_HighlightExtent` (`left, top, width, height`) at `+0x31f4`, `CGuiExtentAnimator m_HighlightAnim` at `+0x3244`, `CGuiBorderElement m_HighlightBorder` at `+0x32e0`, and `int m_nSelectedSlot` at `+0x5c04`.
 * - `CGuiBaseControl` embeds its `SGuiExtent m_Extent` at `+0x4`.
 * - Stack arguments (`__thiscall`, `ret 0x8`): `CGuiBaseControl* pTargetControl`, `float fDuration`.
 * 
 * Algorithm & Side Effects:
 * - Queries `nBorder = m_HighlightBorder.GetBorderThickness()`.
 * - Clamps negative `fDuration < 0.0f` to the default transition duration `0.2f` (`0x3e4ccccd`).
 * - Copies `rStart = m_HighlightExtent` and `rEnd = pTargetControl->m_Extent`, then inflates `rEnd` by `nBorder` on each edge (`m_nLeft -= nBorder`, `m_nTop -= nBorder`, `m_nWidth += nBorder * 2`, `m_nHeight += nBorder * 2`).
 * - Starts `m_HighlightAnim.StartAnimation(&rStart, &rEnd, fDuration, 0, 0)` and refreshes the preview via `UpdateSelectionPreview(m_nSelectedSlot, 0)`.
 * 
 * Compiler Codegen:
 * - Two 16-byte local `SGuiExtent` copies allocate `sub esp, 0x20`; `nBorder * 2` lowers to `lea eax, [ecx+ecx*1]` and `fDuration < 0.0f` emits `fcomp 0.0f; test ah, 0x5; jp` (`59/59`).
 */

#include "je_common.h"

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiBaseControl {
public:
    unsigned char m_pad[0x4];
    SGuiExtent m_Extent;
};

class CGuiBorderElement {
public:
    int GetBorderThickness();
};

class CGuiExtentAnimator {
public:
    void StartAnimation(const SGuiExtent* pStart, const SGuiExtent* pEnd, float fDuration, int nEaseMode, int bLoop);
};

class CGuiSelectionGridScreen {
public:
    void UpdateSelectionPreview(int nIndex, int bForce);
    void AnimateHighlightTo(CGuiBaseControl* pTargetControl, float fDuration);

    unsigned char m_padA[0x31f4];
    SGuiExtent m_HighlightExtent;
    unsigned char m_padB[0x40];
    CGuiExtentAnimator m_HighlightAnim;
    unsigned char m_padC[0x9b];
    CGuiBorderElement m_HighlightBorder;
    unsigned char m_padD[0x2923];
    int m_nSelectedSlot;
};

void CGuiSelectionGridScreen::AnimateHighlightTo(CGuiBaseControl* pTargetControl, float fDuration) {
    int nBorder = m_HighlightBorder.GetBorderThickness();
    if (fDuration < 0.0f) {
        fDuration = 0.2f;
    }

    SGuiExtent rStart = m_HighlightExtent;
    SGuiExtent rEnd = pTargetControl->m_Extent;
    rEnd.m_nLeft -= nBorder;
    rEnd.m_nTop -= nBorder;
    rEnd.m_nWidth += nBorder * 2;
    rEnd.m_nHeight += nBorder * 2;

    m_HighlightAnim.StartAnimation(&rStart, &rEnd, fDuration, 0, 0);
    UpdateSelectionPreview(m_nSelectedSlot, 0);
}
