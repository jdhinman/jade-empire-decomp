// Function: je_crt_0056f720
// Address:  0x0056f720 (225 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:21:09.266Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f720
/*
 * Notes:
 * Updates the contextual help-text label and list-box highlight selection when focus moves between controls in an options menu panel (Engine_Runtime_CRT.cpp / UI_GUI_Menus).
 * 
 * Parameters and Struct Layout (COptionsMenuPanel::OnWidgetFocus, __thiscall, ret 0x8):
 * - this (COptionsMenuPanel*): vtable slot +0x08 OnListSelectionChanged(CGuiListBox*, int); +0x810 CGuiListBox m_listOptions (with short m_nSelectedIndex at +0x51e -> panel +0xd2e); +0x11f0 CGuiLabel m_lblHelpText; +0x1228 m_btnOption1; +0x14ec m_btnOption2; +0x17b0 m_btnOption3; +0x1c70 m_btnBack; +0x1e60 m_btnDefaults.
 * - pWidget (CGuiWidget*, [esp+0x4]): newly focused widget; vtable +0x44 IsListItem(), +0x50 IsScrollbar().
 * - pUnused (void*, [esp+0x8]): unused event parameter.
 * - Global g_anOptionHelpStrRefs[] (0x006ff194): lookup table mapping selected list index to help string ref.
 * 
 * Algorithm and Side Effects:
 * - If pWidget->IsListItem() is non-zero, displays g_anOptionHelpStrRefs[m_listOptions.m_nSelectedIndex] on m_lblHelpText (0x005292f0) and notifies OnListSelectionChanged(&m_listOptions, 0).
 * - Else if pWidget matches m_btnOption1, m_btnOption2, or m_btnOption3, displays strref 0x1fc42, 0x1fc2f, or 0x1fc43 respectively and clears list selection via m_listOptions.SetSelectedIndex(-1, 0) (0x00523a40).
 * - Else if pWidget->IsScrollbar() is non-zero or pWidget matches m_btnBack or m_btnDefaults, displays default strref 0xa7, resets selection via m_listOptions.SetSelectedIndex(0, 0), and calls OnListSelectionChanged(&m_listOptions, 0).
 * 
 * Compiler Codegen Notes:
 * - Writing the three button branches as sequential else-if arms with identical SetStrRef + SetSelectedIndex(-1, 0) calls lets MSVC 7.1 (/O2) tail-merge the m_btnOption2 and m_btnOption3 arms directly into the m_btnOption1 call sequence after pushing each strref immediate.
 */

struct CGuiWidget {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual int IsListItem();
    virtual void Slot48();
    virtual void Slot4C();
    virtual int IsScrollbar();
};

struct CGuiListBox {
    unsigned char m_pad00[0x51e];
    short m_nSelectedIndex; // +0x51e (+0xd2e in panel)
    unsigned char m_pad520[0x4c0];

    void SetSelectedIndex(int nIndex, int bNotify);
};

struct CGuiLabel {
    unsigned char m_pad00[0x38];

    void SetStrRef(int nStrRef);
};

extern int g_anOptionHelpStrRefs[];

struct COptionsMenuPanel {
    virtual void Slot00();
    virtual void Slot04();
    virtual void OnListSelectionChanged(CGuiListBox* pList, int nUnused);

    unsigned char m_pad04[0x80c];
    CGuiListBox m_listOptions;     // +0x810 (size 0x9e0 -> +0x11f0)
    CGuiLabel m_lblHelpText;       // +0x11f0 (size 0x38 -> +0x1228)
    CGuiWidget m_btnOption1;       // +0x1228
    unsigned char m_pad122C[0x2c0];
    CGuiWidget m_btnOption2;       // +0x14ec
    unsigned char m_pad14F0[0x2c0];
    CGuiWidget m_btnOption3;       // +0x17b0
    unsigned char m_pad17B4[0x4bc];
    CGuiWidget m_btnBack;          // +0x1c70
    unsigned char m_pad1C74[0x1ec];
    CGuiWidget m_btnDefaults;      // +0x1e60

    void OnWidgetFocus(CGuiWidget* pWidget, void* pUnused);
};

void COptionsMenuPanel::OnWidgetFocus(CGuiWidget* pWidget, void* pUnused)
{
    if (pWidget->IsListItem() != 0) {
        m_lblHelpText.SetStrRef(g_anOptionHelpStrRefs[m_listOptions.m_nSelectedIndex]);
        OnListSelectionChanged(&m_listOptions, 0);
    } else if (pWidget == &m_btnOption1) {
        m_lblHelpText.SetStrRef(0x1fc42);
        m_listOptions.SetSelectedIndex(-1, 0);
    } else if (pWidget == &m_btnOption2) {
        m_lblHelpText.SetStrRef(0x1fc2f);
        m_listOptions.SetSelectedIndex(-1, 0);
    } else if (pWidget == &m_btnOption3) {
        m_lblHelpText.SetStrRef(0x1fc43);
        m_listOptions.SetSelectedIndex(-1, 0);
    } else if (pWidget->IsScrollbar() != 0 || pWidget == &m_btnBack || pWidget == &m_btnDefaults) {
        m_lblHelpText.SetStrRef(0xa7);
        m_listOptions.SetSelectedIndex(0, 0);
        OnListSelectionChanged(&m_listOptions, 0);
    }
}
