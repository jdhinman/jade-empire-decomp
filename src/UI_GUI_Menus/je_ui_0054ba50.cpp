// Function: je_ui_0054ba50
// Address:  0x0054ba50 (336 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:08:00.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054ba50
/*
 * Notes:
 * CPanelCustomStyle::SetDescription (cpanelcustomstyle.cpp / UI_GUI_Menus.cpp, VA 0x0054ba50, 336 bytes, __thiscall, ret 0x4) refreshes the style-description listbox on the custom fighting-style menu panel with a newly instantiated label entry.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> edi): CPanelCustomStyle*, containing embedded CGuiListBox m_DescListBox at +0x2e8 (its CGuiExtent m_Extent is at +0x2ec..+0x2fb with height at +0x2f8, flags byte at +0x2e8+0x515 where bit 7 / 0x80 enables the scrollbar, and m_pProtoItem at +0x2e8+0x524 = +0x80c).
 * - nStrRef (arg0): TLK string reference ID for the style description; 0 falls back to default StrRef 0x1fc35 (130101).
 * 
 * Algorithm & Side Effects:
 * 1. Clears existing items from m_DescListBox via ClearItems (0x00522230).
 * 2. Casts m_DescListBox.m_pProtoItem to CGuiLabel* via virtual AsLabel() (vtable +0x40); if null, logs an assertion failure at line 504 (0x1f8) of .\cpanelcustomstyle.cpp ("Desc listbox proto item is not a label") via g_pAppDebug->m_pAssert->ReportAssert (0x006531f0).
 * 3. Allocates a 0x1f0-byte CGuiLabel (ctor 0x00513d20) under SEH and initializes it from the prototype via vtable +0x6c InitFromProto(&pProtoLabel->m_Extent, pProtoLabel).
 * 4. Sets label text via m_Text (+0x1b8) SetStrRef (0x005292f0), using 0x1fc35 if nStrRef == 0, else nStrRef.
 * 5. Copies pLabel->m_Extent to a 16-byte stack local, computes wrapped text height via m_TextBlock (+0x15c) GetTextHeight(-1) (0x005277c0), updates extent height, and applies it via virtual SetExtent (vtable +0x04).
 * 6. Appends pLabel to m_DescListBox via AddItem(&pLabel, 1, 1, 0, 0, 1) (0x00523dd0), then sets or clears the scrollbar flag bit 0x80 at m_DescListBox+0x515 depending on whether extent.m_nHeight > m_DescListBox.m_Extent.m_nHeight.
 * 
 * Compiler Codegen Notes:
 * Using an inline CGuiListBox::SetShowScrollBar(bool) method keeps the bit-flag access relative to ebx (&m_DescListBox+0x515) rather than folding into this+0x7fd, which simultaneously aligns callee-saved register coloring (edi=this, esi=pProtoLabel, ebx=&m_DescListBox). Writing if (nStrRef == 0) ... else ... reproduces the tail-merged push 0x1fc35 / push eax call to SetStrRef.
 */

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiText {
    void SetStrRef(int nStrRef);
};

struct CGuiTextBlock {
    int GetTextHeight(int nMaxWidth);
};

struct CGuiLabel;

struct CGuiControl {
    CGuiExtent m_Extent;

    virtual void Destruct();
    virtual void SetExtent(const CGuiExtent* pExtent);
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual CGuiLabel* AsLabel();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void InitFromProto(const CGuiExtent* pExtent, CGuiLabel* pProto);
};

struct CGuiLabel : public CGuiControl {
    unsigned char m_pad14[0x148];
    CGuiTextBlock m_TextBlock;
    unsigned char m_pad15d[0x5b];
    CGuiText m_Text;
    unsigned char m_pad1b9[0x37];

    CGuiLabel();
};

struct CGuiListBox {
    unsigned char m_pad00[0x04];
    CGuiExtent m_Extent;
    unsigned char m_pad14[0x501];
    unsigned char m_bFlags515;
    unsigned char m_pad516[0x0e];
    CGuiControl* m_pProtoItem;

    void ClearItems();
    void AddItem(CGuiLabel*& pItem, int nA, int nB, int nC, int nD, int nE);

    void SetShowScrollBar(bool bShow) {
        if (bShow) {
            m_bFlags515 |= 0x80;
        } else {
            m_bFlags515 &= 0x7f;
        }
    }
};

struct CDebugAssert {
    void ReportAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CAppDebugHolder {
    unsigned char m_pad00[0x08];
    CDebugAssert* m_pAssert;
};

extern CAppDebugHolder* g_pAppDebug;

struct CPanelCustomStyle {
    unsigned char m_pad00[0x2e8];
    CGuiListBox m_DescListBox;

    void SetDescription(int nStrRef);
};

void CPanelCustomStyle::SetDescription(int nStrRef) {
    m_DescListBox.ClearItems();

    CGuiLabel* pProtoLabel = m_DescListBox.m_pProtoItem->AsLabel();
    if (pProtoLabel == 0) {
        g_pAppDebug->m_pAssert->ReportAssert(
            0x1f8,
            ".\\cpanelcustomstyle.cpp",
            "Desc listbox proto item is not a label");
    }

    CGuiLabel* pLabel = new CGuiLabel();
    pLabel->InitFromProto(&pProtoLabel->m_Extent, pProtoLabel);

    if (nStrRef == 0) {
        pLabel->m_Text.SetStrRef(0x1fc35);
    } else {
        pLabel->m_Text.SetStrRef(nStrRef);
    }

    CGuiExtent extent = pLabel->m_Extent;
    extent.m_nHeight = pLabel->m_TextBlock.GetTextHeight(-1);
    pLabel->SetExtent(&extent);

    m_DescListBox.AddItem(pLabel, 1, 1, 0, 0, 1);
    m_DescListBox.SetShowScrollBar(extent.m_nHeight > m_DescListBox.m_Extent.m_nHeight);
}
