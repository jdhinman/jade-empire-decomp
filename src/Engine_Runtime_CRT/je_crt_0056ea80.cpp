// Function: je_crt_0056ea80
// Address:  0x0056ea80 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:38:02.597Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056ea80
/*
 * Notes:
 * CGuiBorderedBox::SetDimensions updates the outer bounding rectangle of a bordered GUI box and adjusts both its inner border frame and content pane to maintain a 2-pixel border inset.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiBorderedBox`, with virtual `SetExtent(const SGuiExtent*)` at vtable `+0x4`, its 16-byte `SGuiExtent m_Extent` (`left, top, width, height`) at `+0x4`, `CGuiFramedChild m_InnerBorder` at `+0xd8`, and `CGuiFramedChild m_ContentPane` at `+0x2c8` (stride `0x1f0`).
 * - Stack arguments (`__thiscall`, `ret 0x10`): `int nLeft`, `int nTop`, `int nWidth`, `int nHeight`.
 * 
 * Algorithm & Side Effects:
 * - Copies `rExt = m_Extent`, assigns `rExt.m_nLeft = nLeft` and `rExt.m_nTop = nTop`, and updates `rExt.m_nWidth = nWidth + 2` if `nWidth >= 0` and `rExt.m_nHeight = nHeight + 2` if `nHeight >= 0`.
 * - Applies `SetExtent(&rExt)` to `this`.
 * - Reduces `rExt.m_nHeight -= 2` and `rExt.m_nWidth -= 2`, resets `rExt.m_nLeft = 0` and `rExt.m_nTop = 0`, and applies `m_InnerBorder.SetExtent(&rExt)`.
 * - Offsets `rExt.m_nLeft += 2` and `rExt.m_nTop += 2` and applies `m_ContentPane.SetExtent(&rExt)`.
 * 
 * Compiler Codegen:
 * - Ordering `m_nHeight -= 2; m_nWidth -= 2; m_nLeft = 0; m_nTop = 0;` lets MSVC 7.1 `/G7` hoist `2` into `ebx` and emit direct zero stores (`53/53`, `sub esp, 0x10`).
 */

#include "je_common.h"

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiFramedChild {
public:
    virtual ~CGuiFramedChild();
    virtual void SetExtent(const SGuiExtent* pExtent);

    unsigned char m_pad[0x1ec];
};

class CGuiBorderedBox {
public:
    virtual ~CGuiBorderedBox();
    virtual void SetExtent(const SGuiExtent* pExtent);

    void SetDimensions(int nLeft, int nTop, int nWidth, int nHeight);

    SGuiExtent m_Extent;
    unsigned char m_padA[0xc4];
    CGuiFramedChild m_InnerBorder;
    CGuiFramedChild m_ContentPane;
};

void CGuiBorderedBox::SetDimensions(int nLeft, int nTop, int nWidth, int nHeight) {
    SGuiExtent rExt = m_Extent;
    rExt.m_nLeft = nLeft;
    rExt.m_nTop = nTop;
    if (nWidth >= 0) {
        rExt.m_nWidth = nWidth + 2;
    }
    if (nHeight >= 0) {
        rExt.m_nHeight = nHeight + 2;
    }

    SetExtent(&rExt);

    rExt.m_nHeight -= 2;
    rExt.m_nWidth -= 2;
    rExt.m_nLeft = 0;
    rExt.m_nTop = 0;
    m_InnerBorder.SetExtent(&rExt);

    rExt.m_nLeft += 2;
    rExt.m_nTop += 2;
    m_ContentPane.SetExtent(&rExt);
}
