// Function: je_ui_005726c0
// Address:  0x005726c0 (548 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:03:30.025Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005726c0
/*
 * Notes:
 * Purpose: Menu focus-change handler in UI_GUI_Menus.cpp (GuiMenu::sub_005726c0) that synchronizes a paired dual-list menu layout, updates contextual item descriptions and footer help prompts, and repositions/toggles left and right selection indicator arrows around the active row. Struct Offsets (GuiMenu / this): +0x00 vtable (slot 2 at +0x08 is UpdateFocus(GuiControl*, int32_t)); +0x28 HelpProvider* m_pHelp (vtable slot 0 resolves a HelpTarget* by string reference); +0x0d4, +0x398, +0x65c three GuiButton members (size 0x2c4 each); +0x920 m_leftArrow and +0xb10 m_rightArrow (GuiArrow, size 0x1f0 each, visibility bit 0x2 in m_flags at +0x38, yielding +0x958 and +0xb48); +0xef0 m_listLeft and +0x143c m_listRight (GuiListBox, size 0x54c each, with m_rect at +0x04, m_itemCount at +0x4f0, and int16_t m_selectedIndex at +0x51e); +0x1b40 m_descLabel (GuiLabel with SetText(int32_t)); +0x1d68 m_extraButton (GuiControl). GuiControl holds m_rect at +0x04, m_pParent at +0x28, m_flags at +0x38, m_itemId at +0x1c4, SetRect at vtable +0x04, and GetFocusedChild at vtable +0x44. ABI & Codegen Rationale: Standard MSVC .NET 2003 __thiscall member function taking (GuiControl* pControl, int32_t unused) with ret 0x8 and a 0x24-byte local frame (showArrows at -0x24, arrowRect at -0x20, itemRect at -0x10). Default-constructing GuiRect zeroes x/y/w while dead-store-eliminating unused h, and using an inline GuiControl::SetVisible(bool) helper alongside SetRect preserves exact CSE of &m_leftArrow in edi and &m_rightArrow in esi across virtual dispatch, matching register allocation (itemRect.x in ebx, itemRect.y in edi) and all 168 instructions identically. Edge Cases & Modding Notes: If pControl or its parent is m_listRight, special item IDs 0xab, 0x12342, and 0xa81e dispatch to HandleSpecialItem(0) or set m_descLabel text to 0x12343 / 0xa81f before syncing m_listLeft. When m_listRight.m_selectedIndex >= m_listLeft.m_itemCount, m_listLeft is deselected (-1) and arrow positioning falls back to m_extraButton.m_rect. Focus on m_btnD4, m_btn65c, m_btn398, or any other control selects help string references 0x1fc42, 0x1fc45, 0x1fc24, or 0x1fc46 respectively.
 */

#include "je_common.h"

struct GuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    GuiRect() : x(0), y(0), w(0), h(0) {}
};

struct HelpTarget {
    void Apply();
};

struct HelpProvider {
    virtual HelpTarget* GetHelpTarget(int32_t strRef);
};

struct GuiControl {
    virtual void VFunc00();
    virtual void SetRect(const GuiRect& rect);
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual GuiControl* GetFocusedChild();

    void SetVisible(bool b) {
        if (b) m_flags |= 2u;
        else m_flags &= ~2u;
    }

    GuiRect m_rect;          // 0x04
    uint8_t m_pad14[0x14];   // 0x14
    GuiControl* m_pParent;   // 0x28
    uint8_t m_pad2c[0x0c];   // 0x2c
    uint32_t m_flags;        // 0x38
    uint8_t m_pad3c[0x188];  // 0x3c
    int32_t m_itemId;        // 0x1c4
};

struct GuiArrow : public GuiControl {
    uint8_t m_padArrow[0x1f0 - sizeof(GuiControl)];
};

struct GuiButton : public GuiControl {
    uint8_t m_padBtn[0x2c4 - sizeof(GuiControl)];
};

struct GuiListBox : public GuiControl {
    uint8_t m_padList[0x4f0 - sizeof(GuiControl)];
    int32_t m_itemCount;     // 0x4f0
    uint8_t m_pad4f4[0x2a];  // 0x4f4
    int16_t m_selectedIndex; // 0x51e
    uint8_t m_pad520[0x2c];  // 0x520 (total 0x54c)

    void SelectItem(int32_t index, int32_t flag);
    GuiControl* GetSelectedItem();
};

struct GuiLabel : public GuiControl {
    uint8_t m_padLabel[0x228 - sizeof(GuiControl)];
    void SetText(int32_t strRef);
};

struct GuiMenu {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void UpdateFocus(GuiControl* ctrl, int32_t flag);

    uint8_t m_pad04[0x24];       // 0x004
    HelpProvider* m_pHelp;       // 0x028
    uint8_t m_pad2c[0xa8];       // 0x02c
    GuiButton m_btnD4;           // 0x0d4
    GuiButton m_btn398;          // 0x398
    GuiButton m_btn65c;          // 0x65c
    GuiArrow m_leftArrow;        // 0x920
    GuiArrow m_rightArrow;       // 0xb10
    uint8_t m_padD00[0x1f0];     // 0xd00
    GuiListBox m_listLeft;       // 0xef0
    GuiListBox m_listRight;      // 0x143c
    uint8_t m_pad1988[0x1b8];    // 0x1988
    GuiLabel m_descLabel;        // 0x1b40
    GuiControl m_extraButton;    // 0x1d68

    void HandleSpecialItem(int32_t param);
    void sub_005726c0(GuiControl* pControl, int32_t unused);
};

void GuiMenu::sub_005726c0(GuiControl* pControl, int32_t unused)
{
    (void)unused;
    GuiRect arrowRect = m_leftArrow.m_rect;
    GuiRect itemRect;
    int32_t showArrows = 0;

    if (pControl == &m_listRight || pControl->m_pParent == &m_listRight) {
        int32_t idx = m_listRight.m_selectedIndex;
        GuiControl* focused = pControl->GetFocusedChild();
        if (focused != 0) {
            int32_t itemId = focused->m_itemId;
            if (itemId == 0xab) {
                HandleSpecialItem(0);
            } else if (itemId == 0x12342) {
                m_descLabel.SetText(0x12343);
            } else if (itemId == 0xa81e) {
                m_descLabel.SetText(0xa81f);
            }
        }
        if (idx < m_listLeft.m_itemCount) {
            m_listLeft.SelectItem(idx, 0);
            GuiControl* sel = m_listLeft.GetSelectedItem();
            itemRect = sel->m_rect;
            itemRect.x += m_listLeft.m_rect.x;
            itemRect.y += m_listLeft.m_rect.y;
        } else {
            m_listLeft.SelectItem(-1, 0);
            itemRect = m_extraButton.m_rect;
        }
        UpdateFocus(&m_listRight, 0);
        showArrows = 1;
    } else if (pControl == &m_listLeft || pControl->m_pParent == &m_listLeft) {
        m_listRight.SelectItem(m_listLeft.m_selectedIndex, 0);
        UpdateFocus(&m_listRight, 0);
    } else if (pControl == &m_extraButton) {
        m_listRight.SelectItem(m_listRight.m_itemCount - 1, 0);
        UpdateFocus(&m_listRight, 0);
    } else {
        m_leftArrow.SetVisible(false);
        m_rightArrow.SetVisible(false);
        m_listLeft.SelectItem(-1, 0);
    }

    if (pControl == &m_btnD4) {
        m_pHelp->GetHelpTarget(0x1fc42)->Apply();
    } else if (pControl == &m_btn65c) {
        m_pHelp->GetHelpTarget(0x1fc45)->Apply();
    } else if (pControl == &m_btn398) {
        m_pHelp->GetHelpTarget(0x1fc24)->Apply();
    } else {
        m_pHelp->GetHelpTarget(0x1fc46)->Apply();
    }

    if (showArrows) {
        arrowRect.y = itemRect.y;
        arrowRect.x = itemRect.x - arrowRect.w;
        m_leftArrow.SetRect(arrowRect);
        m_leftArrow.SetVisible(true);
        arrowRect.x = itemRect.x + itemRect.w;
        m_rightArrow.SetRect(arrowRect);
        m_rightArrow.SetVisible(true);
    }
}
