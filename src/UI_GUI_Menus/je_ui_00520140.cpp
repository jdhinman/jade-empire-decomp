// Function: je_ui_00520140
// Address:  0x00520140 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:19:15.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00520140
/*
 * Notes:
 * CGuiControl::ApplyControlStyle is a forwarding helper in UI_GUI_Menus.cpp that applies a bundled style/template object to a GUI control by delegating to virtual slot 28 (vtable offset 0x70, ApplyStyleComponents).
 * 
 * Parameters and layout: uses __thiscall with the target CGuiControl pointer in ECX, an int32_t mode/parameter at [esp+0x4], and a pointer to a CGuiControlStyle structure at [esp+0x8]. The style object contains three embedded sub-components referenced by address: a border/frame block at +0x10C (0xD8 bytes), a 0x98-byte CGuiElementData block for normal text/visuals at +0x1E4, and a second adjacent 0x98-byte CGuiElementData block for highlight visuals at +0x27C (matching the 0x98-byte sub-element stride seen in adjacent GUI methods).
 * 
 * Algorithm and invariants: unconditionally dereferences pStyle (no null check is performed) and invokes this->ApplyStyleComponents(nMode, &pStyle->m_borderData, &pStyle->m_highlightText, &pStyle->m_normalText). Any state mutations or validation are handled entirely by the overridden virtual method.
 * 
 * Codegen: compiled as a 39-byte __thiscall wrapper (ret 0x8) that saves only ESI. MSVC 7.1 loads pStyle into EAX and the vtable pointer into EDX before pushing ESI, computes the +0x1E4 and +0x27C addresses via LEA into ESI, adjusts EAX in-place with ADD EAX, 0x10C for the third address, reloads nMode from [esp+0x14], and dispatches via CALL DWORD PTR [edx+0x70].
 */

#include "je_common.h"

struct CGuiElementData {
    uint8_t m_pad00[0x98];
};

struct CGuiControlStyle {
    uint8_t m_pad00[0x10C];
    uint8_t m_borderData[0xD8];
    CGuiElementData m_normalText;
    CGuiElementData m_highlightText;
};

class CGuiControl {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void ApplyStyleComponents(int32_t nMode, void* pBorder, CGuiElementData* pHighlightText, CGuiElementData* pNormalText) {}

    void ApplyControlStyle(int32_t nMode, CGuiControlStyle* pStyle);
};

void CGuiControl::ApplyControlStyle(int32_t nMode, CGuiControlStyle* pStyle) {
    ApplyStyleComponents(nMode, pStyle->m_borderData, &pStyle->m_highlightText, &pStyle->m_normalText);
}
