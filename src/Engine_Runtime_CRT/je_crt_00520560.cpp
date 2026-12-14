// Function: je_crt_00520560
// Address:  0x00520560 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:09:24.009Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520560
/*
 * Notes:
 * CGuiCompositeControl::SetExtent(const CGuiRect& rExtent) is a 50-byte __thiscall GUI layout/extent setter (callee cleans 1 stack argument via ret 0x4) in Engine_Runtime_CRT.cpp.
 * 
 * Parameters & Object Layout (ECX = this):
 * - +0x0: vtable pointer (polymorphic GUI control base).
 * - +0x4..+0x13: m_rcExtent, a 16-byte CGuiRect (left, top, width, height).
 * - +0x98: m_pChildElement, a non-null pointer to a polymorphic child CGuiElement whose vtable slot +0x4 is SetExtent(const CGuiRect&).
 * - rExtent ([esp+0x4] on entry): const reference to the 16-byte bounding rectangle being applied.
 * 
 * Algorithm & Side Effects:
 * Delegates the extent update first to m_pChildElement->SetExtent(rExtent) via virtual dispatch at [vtable+0x4], then copies all four 32-bit fields of rExtent into this->m_rcExtent (+0x4). No null check is performed on m_pChildElement, so the child element must be constructed prior to calling SetExtent.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), rExtent and this are preserved in ESI and EDI across the virtual call. After the call returns, EDI is advanced by 4 (add edi, 0x4) to point to m_rcExtent, and the 16-byte copy is unrolled into four 32-bit mov pairs cycling through ECX, EDX, EAX, ECX before restoring EDI/ESI and returning via ret 0x4.
 */

#include "je_common.h"

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiElement {
public:
    virtual ~CGuiElement();
    virtual void SetExtent(const CGuiRect& rExtent);
};

class CGuiCompositeControl {
public:
    virtual ~CGuiCompositeControl();
    CGuiRect m_rcExtent;
    unsigned char m_pad14[0x84];
    CGuiElement* m_pChildElement;

    void SetExtent(const CGuiRect& rExtent);
};

void CGuiCompositeControl::SetExtent(const CGuiRect& rExtent) {
    m_pChildElement->SetExtent(rExtent);
    m_rcExtent = rExtent;
}
