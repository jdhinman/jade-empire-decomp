// Function: je_crt_0051f1e0
// Address:  0x0051f1e0 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:26:57.097Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051f1e0
/*
 * Notes:
 * CUICompositeFrame::SetupFrameLayout lays out a five-part composite UI frame widget from an outer 16-byte `CUIRect` (`rcBounds`) and five integer layout parameters (`nCenterParam`, `nParamA`..`nParamD`, `ret 0x18`).
 * 
 * First, it copies `rcBounds` (4 dwords) into `m_rcBounds` at offset `+0x04`. It then lays out the four surrounding `CUIScrollSubControl` subwidgets (each 0xc4 bytes, embedded at offsets `+0xa8`, `+0x16c`, `+0x2cc`, and `+0x390`) by calling `LayoutFromRect(m_rcBounds, nParamX)` (0x00528750) with `nParamA` through `nParamD`. Next, it queries each subwidget's computed 16-byte bounding rectangle via `GetExtentRect()` (0x00526d20) into four stack locals (`rcA`, `rcB`, `rcC`, `rcD`).
 * 
 * The four rectangles are merged via nested `__cdecl` `CombineUIRects` calls (0x0051b6b0): `CUIRect rcCombined = CombineUIRects(CombineUIRects(rcA, rcB), CombineUIRects(rcC, rcD));`. Finally, it passes `rcCombined` and `nCenterParam` to the embedded center control `m_ctrlCenter` (at offset `+0x230`) via `LayoutFromCombined` (0x00529b70).
 * 
 * Under MSVC 7.1 `/O2`, giving `CUIRect` a user-defined default constructor (`CUIRect() {}`) marks it non-POD so `CombineUIRects` writes directly into its hidden sret buffer without redundant 16-byte temporary copies (shrinking the stack frame from 0xa0 to the exact 0x70 bytes for 7 `CUIRect` slots), and binding `rcCombined` to a local preserves the exact `nCenterParam` load at L76 for an 89/89 byte match.
 */

#include "je_common.h"

struct CUIRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nRight;
    int32_t m_nBottom;

    CUIRect() {}
};

extern CUIRect __cdecl CombineUIRects(const CUIRect& a, const CUIRect& b);

struct CUIScrollSubControl {
    uint8_t m_pad00[0xC4];
    void LayoutFromRect(const CUIRect& rcBounds, int32_t nParam);
    CUIRect GetExtentRect();
};

struct CUICenterSubControl {
    uint8_t m_pad00[0x9C];
    void LayoutFromCombined(const CUIRect& rcCombined, int32_t nParam);
};

class CUICompositeFrame {
public:
    uint32_t m_nField00;
    CUIRect m_rcBounds;
    uint8_t m_pad14[0x94];
    CUIScrollSubControl m_ctrlA;
    CUIScrollSubControl m_ctrlB;
    CUICenterSubControl m_ctrlCenter;
    CUIScrollSubControl m_ctrlC;
    CUIScrollSubControl m_ctrlD;

    void SetupFrameLayout(const CUIRect& rcBounds, int32_t nCenterParam,
                          int32_t nParamA, int32_t nParamB,
                          int32_t nParamC, int32_t nParamD);
};

void CUICompositeFrame::SetupFrameLayout(const CUIRect& rcBounds, int32_t nCenterParam,
                                         int32_t nParamA, int32_t nParamB,
                                         int32_t nParamC, int32_t nParamD) {
    m_rcBounds = rcBounds;
    m_ctrlA.LayoutFromRect(m_rcBounds, nParamA);
    m_ctrlB.LayoutFromRect(m_rcBounds, nParamB);
    m_ctrlC.LayoutFromRect(m_rcBounds, nParamC);
    m_ctrlD.LayoutFromRect(m_rcBounds, nParamD);

    CUIRect rcA = m_ctrlA.GetExtentRect();
    CUIRect rcB = m_ctrlB.GetExtentRect();
    CUIRect rcC = m_ctrlC.GetExtentRect();
    CUIRect rcD = m_ctrlD.GetExtentRect();

    CUIRect rcCombined = CombineUIRects(CombineUIRects(rcA, rcB), CombineUIRects(rcC, rcD));
    m_ctrlCenter.LayoutFromCombined(rcCombined, nCenterParam);
}
