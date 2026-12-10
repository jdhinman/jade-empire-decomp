// Function: je_crt_0056f2c0
// Address:  0x0056f2c0 (373 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:45:23.942Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f2c0
/*
 * Notes:
 * CGuiOptionsPanel::OnControlFocus handles focus-change events on the dual-column options menu panel in the Jade Empire UI layer, updating the description label, synchronizing selection between the left and right option listboxes, and repositioning left/right selection arrow icons around the focused row.
 * 
 * Parameters: CGuiControl* pControl (newly focused control) and int nEventParam (unused event parameter).
 * 
 * If pControl matches any of the three footer buttons (m_btnReset at +0x113C, m_btnAccept at +0x1400, or m_btnCancel at +0x16C4), it sets m_lblDesc (offset +0xF14) to the corresponding TLK StrRef (0x1FC42, 0x1FC2F, or 0x1FC43), hides both m_iconLeft (+0x1988, bit 1 at +0x38) and m_iconRight (+0x1B78, bit 1 at +0x38), and clears selection on m_listRight (+0x810) via SetSelection(-1, 0).
 * 
 * Otherwise, it resolves the owning CGuiListBox via pControl->GetOwnerList() (vtable +0x5C) or falls back to pControl->m_pParent->GetParentList() (offset +0x28, vtable +0x10), mirrors pList->m_nSelectedIndex (short at +0x51E) onto the opposite listbox (m_listRight vs m_listLeft at +0x2C4), and invokes virtual OnListSelectionChanged(&m_listLeft, 0) (vtable +0x08). When pControl->IsFocused() (vtable +0x44) is non-zero, it loads the row description StrRef from g_anOptionDescriptionStrRefs[nIdx], computes screen coordinates by adding m_listRight's extent origin to the selected item's extent from m_listRight.GetItem(nIdx), places m_iconLeft at x = itemExt.x - ext.w and m_iconRight at x = itemExt.x + itemExt.w via SetExtent, and shows both icons. Under MSVC 7.1 /O2, selecting pOther before reading pList->m_nSelectedIndex and using inline CGuiControl::SetVisible(1) reproduces all 116 instructions with zero stack delta.
 */

struct SGuiExtent {
    int x;
    int y;
    int w;
    int h;
};

class CGuiListBox;

class CGuiParent {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual CGuiListBox* GetParentList();
};

class CGuiControl {
public:
    virtual void V00();
    virtual void SetExtent(SGuiExtent* pExtent);
    virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40();
    virtual int IsFocused();
    virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58();
    virtual CGuiListBox* GetOwnerList();

    SGuiExtent m_Extent;
    int m_nPad14[5];
    CGuiParent* m_pParent;
    int m_nPad2C[3];
    unsigned int m_bFlag0 : 1;
    unsigned int m_bVisible : 1;

    void SetVisible(int bVis) { m_bVisible = bVis; }
};

class CGuiListBox : public CGuiControl {
public:
    int m_nPad3C[312];
    short m_nPad51C;
    short m_nSelectedIndex;
    int m_nPad520[11];

    void SetSelection(int nIndex, int bNotify);
    CGuiControl* GetItem(int nIndex);
};

class CGuiLabel {
public:
    int m_nPad0[138];
    void SetTextStrRef(int nStrRef);
};

class CGuiButton : public CGuiControl {
public:
    int m_nPad3C[162];
};

class CGuiIcon : public CGuiControl {
public:
    int m_nPad3C[109];
};

extern int g_anOptionDescriptionStrRefs[];

class CGuiOptionsPanel {
public:
    virtual void V00();
    virtual void V04();
    virtual void OnListSelectionChanged(CGuiControl* pControl, int nParam);

    int m_nPad4[176];
    CGuiListBox m_listLeft;
    CGuiListBox m_listRight;
    int m_nPadD5C[110];
    CGuiLabel m_lblDesc;
    CGuiButton m_btnReset;
    CGuiButton m_btnAccept;
    CGuiButton m_btnCancel;
    CGuiIcon m_iconLeft;
    CGuiIcon m_iconRight;

    void OnControlFocus(CGuiControl* pControl, int nEventParam);
};

void CGuiOptionsPanel::OnControlFocus(CGuiControl* pControl, int nEventParam) {
    if (pControl == &m_btnReset) {
        m_lblDesc.SetTextStrRef(0x1fc42);
        m_iconLeft.m_bVisible = 0;
        m_iconRight.m_bVisible = 0;
        m_listRight.SetSelection(-1, 0);
    } else if (pControl == &m_btnAccept) {
        m_lblDesc.SetTextStrRef(0x1fc2f);
        m_iconLeft.m_bVisible = 0;
        m_iconRight.m_bVisible = 0;
        m_listRight.SetSelection(-1, 0);
    } else if (pControl == &m_btnCancel) {
        m_lblDesc.SetTextStrRef(0x1fc43);
        m_iconLeft.m_bVisible = 0;
        m_iconRight.m_bVisible = 0;
        m_listRight.SetSelection(-1, 0);
    } else {
        CGuiListBox* pList = (pControl->GetOwnerList() != 0) ? pControl->GetOwnerList() : pControl->m_pParent->GetParentList();
        CGuiListBox* pOther = (pList == &m_listLeft) ? &m_listRight : &m_listLeft;
        int nIdx = pList->m_nSelectedIndex;
        pOther->SetSelection(nIdx, 0);
        OnListSelectionChanged(&m_listLeft, 0);
        if (pControl->IsFocused() != 0) {
            m_lblDesc.SetTextStrRef(g_anOptionDescriptionStrRefs[nIdx]);
            SGuiExtent ext = m_iconLeft.m_Extent;
            SGuiExtent itemExt = m_listRight.GetItem(nIdx)->m_Extent;
            itemExt.x += m_listRight.m_Extent.x;
            itemExt.y += m_listRight.m_Extent.y;
            ext.x = itemExt.x - ext.w;
            ext.y = itemExt.y;
            m_iconLeft.SetExtent(&ext);
            m_iconLeft.SetVisible(1);
            ext.x = itemExt.x + itemExt.w;
            m_iconRight.SetExtent(&ext);
            m_iconRight.SetVisible(1);
        }
    }
}
