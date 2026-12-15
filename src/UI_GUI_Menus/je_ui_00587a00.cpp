// Function: je_ui_00587a00
// Address:  0x00587a00 (326 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:21:18.783Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00587a00
/*
 * Notes:
 * CPanelStyleLevelUp::PopulateStyleDescription (0x00587a00, 326 bytes) in UI_GUI_Menus.cpp (original source: .\cpanelstylelevelup.cpp, line 1429).
 * 
 * Role & Subsystem:
 * Rebuilds the scrollable fighting-style description list box on the style level-up GUI panel (stylelevel.gui) whenever the selected style changes. Creates a new CGuiLabel from the prototype control, assigns the selected style's description TLK StrRef, resizes the label height to fit its wrapped text, inserts it into the list box, and toggles scrollbar visibility if the text overflows the list box height.
 * 
 * Layout & Key Offsets:
 * - CPanelStyleLevelUp+0x1248: m_listBox (CGuiListBox, m_rect.h at +0x1258, m_nScrollFlags at m_listBox+0x515 bit 7)
 * - CPanelStyleLevelUp+0x176c: m_pProtoHolder (CGuiControl*, vtable+0x40 returns prototype control)
 * - CPanelStyleLevelUp+0x305c: m_pSelectedStyle (CStyleEntry*, m_nDescStrRef at +0x7c)
 * - CGuiLabel (size 0x1f0): m_rect at +0x04, m_textLayout at +0x15c, m_textField at +0x1b8, SetExtent at vtable+0x04, Initialize at vtable+0x6c
 * 
 * Algorithm & Codegen:
 * Clears m_listBox, retrieves pProto (asserting "Bad stylelevel.gui" if NULL), allocates CGuiLabel via operator new(0x1f0) under SEH state 0, initializes and sets description text, computes wrapped height via ComputeHeight(-1), updates extent, adds pLabel by const reference to m_listBox, and calls inline SetScrollBarVisible(rect.h > m_listBox.m_rect.h) so MSVC 7.1 addresses [ebx+0x515] with duplicated epilogues.
 */

#include "je_common.h"

struct CGuiRect {
    int x;
    int y;
    int w;
    int h;
};

struct CExoDebug {
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CGuiControl {
    virtual void VFunc00();
    virtual void SetExtent(const CGuiRect* pRect);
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
    virtual CGuiControl* GetProtoControl();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void Initialize(const CGuiRect* pRect, CGuiControl* pProto);

    CGuiRect m_rect;
};

struct CGuiTextLayout {
    int m_nDummy;
    int ComputeHeight(int nMaxWidth);
};

struct CGuiTextField {
    int m_nDummy;
    void SetTextByStrRef(int nStrRef);
};

struct CGuiLabel : public CGuiControl {
    unsigned char m_pad14[0x148];
    CGuiTextLayout m_textLayout;   // +0x15c
    unsigned char m_pad160[0x58];
    CGuiTextField m_textField;     // +0x1b8
    unsigned char m_pad1bc[0x34];  // total size = 0x1f0

    CGuiLabel();
};

struct CGuiListBox {
    unsigned char m_pad00[0x04];
    CGuiRect m_rect;               // +0x04..+0x13 (m_rect.h at +0x10)
    unsigned char m_pad14[0x501];
    unsigned char m_nScrollFlags;  // +0x515

    void RemoveAllItems();
    void AddItem(CGuiLabel* const& pItem, int bArg1, int bArg2, int bArg3, int bArg4, int bArg5);
    void SetScrollBarVisible(bool bVisible) {
        if (bVisible) {
            m_nScrollFlags |= 0x80;
        } else {
            m_nScrollFlags &= ~0x80;
        }
    }
};

struct CStyleEntry {
    unsigned char m_pad00[0x7c];
    int m_nDescStrRef;
};

class CPanelStyleLevelUp {
public:
    unsigned char m_pad00[0x1248];
    CGuiListBox m_listBox;         // +0x1248 (size 0x518, m_rect.h at +0x1258)
    unsigned char m_pad1760[0x0c];
    CGuiControl* m_pProtoHolder;   // +0x176c
    unsigned char m_pad1770[0x18ec];
    CStyleEntry* m_pSelectedStyle; // +0x305c

    void PopulateStyleDescription();
};

void CPanelStyleLevelUp::PopulateStyleDescription() {
    m_listBox.RemoveAllItems();
    CGuiControl* pProto = m_pProtoHolder->GetProtoControl();
    if (!pProto) {
        g_pExoBase->m_pDebug->Assert(0x595, ".\\cpanelstylelevelup.cpp", "Bad stylelevel.gui");
    }

    CGuiLabel* pLabel = new CGuiLabel();
    pLabel->Initialize(&pProto->m_rect, pProto);
    pLabel->m_textField.SetTextByStrRef(m_pSelectedStyle->m_nDescStrRef);

    CGuiRect rect = pLabel->m_rect;
    rect.h = pLabel->m_textLayout.ComputeHeight(-1);
    pLabel->SetExtent(&rect);

    m_listBox.AddItem(pLabel, 1, 1, 0, 0, 1);
    m_listBox.SetScrollBarVisible(rect.h > m_listBox.m_rect.h);
}
