// Function: je_ui_0051f920
// Address:  0x0051f920 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:29:04.293Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f920
/*
 * Notes:
 * CGuiScrollBar::SetValue (UI_GUI_Menus.cpp) updates the current integer position of an Aurora/Odyssey GUI scroll bar or slider control, clamping the requested value into the valid `[0, m_nMaxValue]` range and triggering a virtual layout/extent refresh only when the value actually changes. It is called from multiple menu and list-box controllers when scrolling or resetting list positions.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the CGuiScrollBar (derived from CGuiControl, with vtable pointer at +0x00).
 * - `nValue` (stack +0x4, int32_t): requested scroll/slider value.
 * - `bUpdateChildren` (stack +0x8, int32_t): boolean flag forwarded to the virtual extent/layout update call.
 * - `m_rcExtent` (+0x04, CGuiExtent): control bounding rectangle struct passed by address to `SetExtent`.
 * - `m_nMaxValue` (+0x98, int32_t): inclusive upper clamp bound for the scroll value.
 * - `m_nCurrentValue` (+0x9c, int32_t): current clamped scroll value.
 * - `vtable[27]` (+0x6c): `virtual void SetExtent(CGuiExtent* pExtent, int32_t bUpdateChildren)` used to reposition the thumb/track visuals.
 * 
 * Algorithm & Edge Cases:
 * - Clamps `nValue` to `0` if `< 0`, else clamps to `m_nMaxValue` if `> m_nMaxValue`.
 * - If the clamped value equals `m_nCurrentValue`, returns immediately without invoking the virtual layout refresh (preventing redundant redraws).
 * - Otherwise stores the new value into `m_nCurrentValue` and tail-calls `SetExtent(&m_rcExtent, bUpdateChildren)`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy) emits an `if / else if` clamp without spilling registers, leaves the second stack parameter (`[esp+0x8]`) untouched, overwrites `[esp+0x4]` with `lea edx, [ecx+0x4]`, and dispatches the virtual call as an indirect tail jump `jmp DWORD PTR [eax+0x6c]`.
 */

#include "je_common.h"

struct CGuiExtent {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CGuiScrollBar {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void SetExtent(CGuiExtent* pExtent, int32_t bUpdateChildren);

    CGuiExtent m_rcExtent;
    unsigned char m_pad014[0x84];
    int32_t m_nMaxValue;
    int32_t m_nCurrentValue;

    void SetValue(int32_t nValue, int32_t bUpdateChildren);
};

void CGuiScrollBar::SetValue(int32_t nValue, int32_t bUpdateChildren) {
    if (nValue < 0) {
        nValue = 0;
    } else if (nValue > m_nMaxValue) {
        nValue = m_nMaxValue;
    }

    if (m_nCurrentValue != nValue) {
        m_nCurrentValue = nValue;
        SetExtent(&m_rcExtent, bUpdateChildren);
    }
}
