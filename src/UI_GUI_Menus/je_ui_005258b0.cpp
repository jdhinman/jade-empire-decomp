// Function: je_ui_005258b0
// Address:  0x005258b0 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:05:54.415Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005258b0
/*
 * Notes:
 * Subsystem & Role:
 * UI panel rendering/update dispatcher CUIPanel::RenderChildren in UI_GUI_Menus.cpp. Invokes virtual slot 3 (vtable offset +0x0C, Render/Update) across a set of embedded child CUIWidget sub-objects in a specific z-order depending on whether the panel's alternate-mode flag bit (bit 0 at offset +0x38) is set.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIPanel* containing:
 *   - +0x38: uint32_t m_nFlags (bit 0x01 selects between alternate and default child widget layout).
 *   - +0xA8: CUIWidget m_widgetDefault (rendered only when flag bit 0 is clear).
 *   - +0x16C: CUIWidget m_widgetAlternate (rendered only when flag bit 0 is set).
 *   - +0x230: CUIWidget m_widgetFooter (rendered last in both modes).
 *   - +0x2C4: CUIWidget m_widgetBody (rendered second in both modes).
 *   - +0x388: CUIWidget m_widgetExtra (rendered fourth only in alternate mode).
 *   - +0x44C: CUIWidget m_widgetHeader (rendered third in both modes).
 * - pContext ([esp+0x0C] after saves): void* rendering/update context argument forwarded to every child widget's vtable+0x0C method.
 * 
 * Algorithm & Side Effects:
 * 1. Tests bit 0 of m_nFlags at +0x38.
 * 2. In alternate mode (bit 0 set), calls vtable+0x0C on +0x16C, +0x2C4, +0x44C, +0x388, and finally +0x230.
 * 3. In default mode (bit 0 clear), calls vtable+0x0C on +0xA8, +0x2C4, +0x44C, and finally +0x230.
 * 
 * Compiler Codegen Notes:
 * Placing the common +0x230 footer call after the if/else block causes MSVC 7.1 /O2 to tail-duplicate it into both branches while preserving the exact EDX register reuse after the +0x388 call and hoisting push edi before the branch.
 */

class CUIWidget {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void Render(void* pContext);
};

class CUIPanel {
public:
    unsigned char m_pad00[0x38];
    uint32_t m_nFlags;
    unsigned char m_pad3c[0x6c];
    CUIWidget m_widgetDefault;
    unsigned char m_padac[0xc0];
    CUIWidget m_widgetAlternate;
    unsigned char m_pad170[0xc0];
    CUIWidget m_widgetFooter;
    unsigned char m_pad234[0x90];
    CUIWidget m_widgetBody;
    unsigned char m_pad2c8[0xc0];
    CUIWidget m_widgetExtra;
    unsigned char m_pad38c[0xc0];
    CUIWidget m_widgetHeader;

    void RenderChildren(void* pContext);
};

void CUIPanel::RenderChildren(void* pContext) {
    if (m_nFlags & 1) {
        ((CUIWidget*)&m_widgetAlternate)->Render(pContext);
        ((CUIWidget*)&m_widgetBody)->Render(pContext);
        ((CUIWidget*)&m_widgetHeader)->Render(pContext);
        ((CUIWidget*)&m_widgetExtra)->Render(pContext);
    } else {
        ((CUIWidget*)&m_widgetDefault)->Render(pContext);
        ((CUIWidget*)&m_widgetBody)->Render(pContext);
        ((CUIWidget*)&m_widgetHeader)->Render(pContext);
    }
    ((CUIWidget*)&m_widgetFooter)->Render(pContext);
}
