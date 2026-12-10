// Function: je_crt_00563100
// Address:  0x00563100 (771 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:31:29.995Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563100
/*
 * Notes:
 * Function: CGuiCharacterPanel::~CGuiCharacterPanel() (UI panel destructor with active sub-panel teardown and 37 embedded widget destructors).
 * 
 * Role & Subsystem:
 * Tears down a derived Aurora GUI menu panel (inheriting from CGuiPanelBase, size 0xd4). Unregisters the panel from any active modal/overlay sub-panel held on the GUI manager's screen data, closes and clears that sub-panel pointer if still live, and then destroys all 37 embedded UI controls and the base class in strict reverse declaration order.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CGuiCharacterPanel*, __thiscall, 0 stack args):
 *   +0x00 vtable pointer (reset to CGuiCharacterPanel vtable at entry)
 *   +0x28 CGuiHost* m_pHost (vtable +0x00 GetManager() -> CGuiManager*)
 *   CGuiManager +0x8c CGuiScreenData* m_pScreenData; CGuiScreenData +0x17c CGuiSubPanel* m_pSubPanel (vtable +0x44 Close(0))
 *   Embedded members (in forward layout order, destroyed in reverse):
 *   +0x00d4..+0x21c3: 17 CGuiLabel controls (size 0x1f0 each)
 *   +0x21c4..+0x23ef: CGuiListBox m_listBox (size 0x22c)
 *   +0x23f0..+0x2f8f: 6 CGuiLabel controls (size 0x1f0 each)
 *   +0x2f90..+0x3d63: 5 CGuiButton controls (size 0x2c4 each)
 *   +0x3d64..+0x3f53: CGuiLabel m_lbl23 (size 0x1f0)
 *   +0x3f54..+0x422f: CGuiScrollBar m_scrollBar (size 0x2dc)
 *   +0x4230..+0x49ef: 4 CGuiLabel controls (size 0x1f0 each)
 *   +0x49f4..+0x4be3: CGuiLabel m_lbl28 (size 0x1f0, preceded by 4-byte field at +0x49f0)
 *   +0x4be8: CPanelItemList m_itemList (preceded by 4-byte field at +0x4be4)
 * 
 * Algorithm & Side Effects:
 * 1. Installs the class vtable and enters C++ EH unwind state 0x25 (covering all 37 embedded controls + base class).
 * 2. Checks m_pHost->GetManager()->GetSubPanel(). If non-null, calls UnregisterChild(this) on the sub-panel, re-queries the manager, and if m_pScreenData->m_pSubPanel is still non-null, invokes virtual Close(0) (+0x44) and clears m_pScreenData->m_pSubPanel to NULL.
 * 3. Steps EH state down from 0x24 to 0x00 while destroying each embedded widget, then resets EH state to -1 and invokes CGuiPanelBase::~CGuiPanelBase().
 * 
 * Compiler Codegen Details:
 * - 4-byte local frame (saving this at [esp+0x4] for EH unwind funclets) + 12-byte C++ EH record (add esp, 0x10 on exit).
 * - Using inline CGuiManager::GetSubPanel() on the initial guard and a local CGuiSubPanel* before UnregisterChild(this) reproduces the exact push esi scheduling and cmp DWORD PTR [eax+0x17c], 0x0 check.
 */

struct CGuiCharacterPanel;

struct CGuiSubPanel {
    virtual void VFunc00();
    virtual void VFunc04();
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
    virtual void VFunc40();
    virtual void Close(int nFlag);

    void UnregisterChild(CGuiCharacterPanel* pPanel);
};

struct CGuiScreenData {
    unsigned char m_pad00[0x17c];
    CGuiSubPanel* m_pSubPanel;
};

struct CGuiManager {
    unsigned char m_pad00[0x8c];
    CGuiScreenData* m_pScreenData;
    CGuiSubPanel* GetSubPanel() { return m_pScreenData->m_pSubPanel; }
};

struct CGuiHost {
    virtual CGuiManager* GetManager();
};

struct CGuiPanelBase {
    unsigned char m_pad04[0x24];
    CGuiHost* m_pHost;
    unsigned char m_pad2C[0xa8];

    virtual ~CGuiPanelBase();
};

struct CGuiLabel {
    unsigned char m_data[0x1f0];
    ~CGuiLabel();
};

struct CGuiButton {
    unsigned char m_data[0x2c4];
    ~CGuiButton();
};

struct CGuiListBox {
    unsigned char m_data[0x22c];
    ~CGuiListBox();
};

struct CGuiScrollBar {
    unsigned char m_data[0x2dc];
    ~CGuiScrollBar();
};

struct CPanelItemList {
    unsigned char m_data[0x0c];
    ~CPanelItemList();
};

struct CGuiCharacterPanel : public CGuiPanelBase {
    CGuiLabel m_lbl00;
    CGuiLabel m_lbl01;
    CGuiLabel m_lbl02;
    CGuiLabel m_lbl03;
    CGuiLabel m_lbl04;
    CGuiLabel m_lbl05;
    CGuiLabel m_lbl06;
    CGuiLabel m_lbl07;
    CGuiLabel m_lbl08;
    CGuiLabel m_lbl09;
    CGuiLabel m_lbl10;
    CGuiLabel m_lbl11;
    CGuiLabel m_lbl12;
    CGuiLabel m_lbl13;
    CGuiLabel m_lbl14;
    CGuiLabel m_lbl15;
    CGuiLabel m_lbl16;
    CGuiListBox m_listBox;
    CGuiLabel m_lbl17;
    CGuiLabel m_lbl18;
    CGuiLabel m_lbl19;
    CGuiLabel m_lbl20;
    CGuiLabel m_lbl21;
    CGuiLabel m_lbl22;
    CGuiButton m_btn00;
    CGuiButton m_btn01;
    CGuiButton m_btn02;
    CGuiButton m_btn03;
    CGuiButton m_btn04;
    CGuiLabel m_lbl23;
    CGuiScrollBar m_scrollBar;
    CGuiLabel m_lbl24;
    CGuiLabel m_lbl25;
    CGuiLabel m_lbl26;
    CGuiLabel m_lbl27;
    int m_nField49F0;
    CGuiLabel m_lbl28;
    int m_nField4BE4;
    CPanelItemList m_itemList;

    virtual ~CGuiCharacterPanel();
};

CGuiCharacterPanel::~CGuiCharacterPanel() {
    if (m_pHost->GetManager()->GetSubPanel()) {
        CGuiSubPanel* pSub = m_pHost->GetManager()->m_pScreenData->m_pSubPanel;
        pSub->UnregisterChild(this);
        CGuiManager* pMgr = m_pHost->GetManager();
        if (pMgr->m_pScreenData->m_pSubPanel != 0) {
            pMgr->m_pScreenData->m_pSubPanel->Close(0);
            pMgr->m_pScreenData->m_pSubPanel = 0;
        }
    }
}
