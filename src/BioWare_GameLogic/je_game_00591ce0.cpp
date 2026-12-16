// Function: je_game_00591ce0
// Address:  0x00591ce0 (381 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:32:26.767Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00591ce0
/*
 * Notes:
 * CPanelMGSpecialSelect::OnAdd(CGuiControl* pControl, int nEventType) (VA 0x00591ce0, 381 bytes, BioWare_GameLogic.cpp / mgspecialselect.cpp) handles equipping a selected mini-game special weapon from the available weapons listbox into the next free equipped-weapon slot on the Flyer mini-game loadout screen. Calling convention: __thiscall (`this` in ECX -> ESI; `pControl` at [esp+0x04] -> EDI; unused `nEventType` at [esp+0x08]; callee pops 8 bytes via `ret 0x8`; zero local frame beyond 4 saved registers). Key CPanelMGSpecialSelect offsets: vtable+0x08 SetFocusedControl; +0xd00 CGuiListBox m_lbWeapons (item count at +0x11f0); +0x1b78 m_aEquippedSlots[3] (slot 0 label CExoString at +0x1e04); +0x2ac0 int m_nNextEquippedSlot (-1 when all 3 slots are occupied); +0x2ac4 CExoArrayList<CGuiWeaponItem*> m_arrItems. CGuiWeaponItem offsets: +0x4c int m_nWeaponId, +0x298 unsigned long m_nNameStrRef, +0x35c CResRef m_resIcon. Caller: je_game_00592a20 (OnControlEvent). Callees: CExoArrayList::IndexOf (0x006793e0), CResRef::GetResRefStr (0x00654ea0, 0 args), CExoString::CExoString(const char*) (0x006534b0), CPanelMGSpecialSelect::EnableSelected (0x005917c0, 4 args / ret 0x18), CGuiListBox::ClearItems (0x00522230), RemoveAt (0x0057ebe0), SetItems (0x00523c40), CGuiManager::ShowPanel/GetPanel (0x005653b0/0x0055d9f0), CGuiMessageBox::SetDialogType/SetMessageStrRef (0x00533c00/0x00533b10). Invariants/edge cases: returns early on null selected node, null item control, or index -1; clamps post-removal selection to m_nWeaponCount-1 or shifts focus to m_aEquippedSlots[0] when the list empties and slot 0 is non-empty; when m_nNextEquippedSlot == -1, displays modal panel 7 with dialog type 1 and StrRef 0x1cb2b. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: passing the 4th argument `pItem->GetWeaponId()` to EnableSelected pushes `eax` before the 0-arg `GetResRefStr()` call and `sub esp, 0xc`, shifting `esp` by -0x10 so the dead EH argument-cleanup pointer store (`mov DWORD PTR [esp+0x24], esp`) reuses dead arg0 (`pControl`), matching 100% byte-for-byte.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocId;
    CExoString(const char* pText);
    CExoString(const CExoString& sOther);
    ~CExoString();
    int operator!=(const char* pOther);
};

struct CResRef {
    char m_resRef[16];
    const char* GetResRefStr();
};

struct CGuiWeaponItem {
    inline unsigned long GetNameStrRef() { return m_nNameStrRef; }
    inline int GetWeaponId() { return m_nWeaponId; }
    virtual ~CGuiWeaponItem();
    unsigned int m_pad04[18];
    int m_nWeaponId;
    unsigned int m_pad50[146];
    unsigned long m_nNameStrRef;
    unsigned int m_pad29C[48];
    CResRef m_resIcon;
};

struct CExoArrayListWeaponItem {
    int m_nNum;
    int m_nArraySize;
    CGuiWeaponItem** m_pElement;

    int IndexOf(void* const& pEntry);
    CGuiWeaponItem*& GetAt(int nIndex);
    void RemoveAt(int nIndex);
};

struct CGuiListNode {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual CGuiWeaponItem* GetItemControl() = 0;
};

struct CGuiScrollList {
    CGuiListNode* GetSelectedNode();
};

struct CGuiControl {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual CGuiScrollList* GetScrollList() = 0;
};

struct CGuiListBox {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetSelectedItem(CGuiWeaponItem* pItem, int bScroll);

    void ClearItems();
    void SetItems(CExoArrayListWeaponItem* pList, int a, int b, int c, int d);
};

struct CGuiMessageBox {
    void SetDialogType(int nType);
    void SetMessageStrRef(unsigned int nStrRef);
};

struct CGuiManager {
    void ShowPanel(int nPanelId, int nFlags);
    CGuiMessageBox* GetPanel(int nPanelId);
};

struct CAppManager {
    unsigned int m_pad00[45];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

struct CPanelMGSpecialSelect {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void SetFocusedControl(void* pControl, int bFlag) = 0;

    unsigned int m_pad04[831];
    CGuiListBox m_lbWeapons;
    unsigned int m_padD04[315];
    int m_nWeaponCount;
    unsigned int m_pad11F4[609];
    int m_aEquippedSlot0;
    unsigned int m_pad1B7C[162];
    CExoString m_sEquippedSlot0Text;
    unsigned int m_pad1E10[812];
    int m_nNextEquippedSlot;
    CExoArrayListWeaponItem m_arrItems;

    void EnableSelected(int nSlot, unsigned long nStrRef, CExoString sIcon, int nWeaponId);
    void OnAdd(CGuiControl* pControl, int nEventType);
};

void CPanelMGSpecialSelect::OnAdd(CGuiControl* pControl, int nEventType) {
    if (m_nNextEquippedSlot != -1) {
        if (pControl->GetScrollList()->GetSelectedNode() == 0) {
            return;
        }
        CGuiWeaponItem* pItem = pControl->GetScrollList()->GetSelectedNode()->GetItemControl();
        if (pItem == 0) {
            return;
        }
        int nIndex = m_arrItems.IndexOf(pItem);
        if (nIndex == -1) {
            return;
        }
        EnableSelected(
            m_nNextEquippedSlot,
            pItem->GetNameStrRef(),
            CExoString(pItem->m_resIcon.GetResRefStr()),
            pItem->GetWeaponId()
        );
        m_lbWeapons.ClearItems();
        delete m_arrItems.GetAt(nIndex);
        m_arrItems.RemoveAt(nIndex);
        m_lbWeapons.SetItems(&m_arrItems, 0, 0, 0, 1);
        if (m_nWeaponCount > 0) {
            if (nIndex < m_nWeaponCount) {
                m_lbWeapons.SetSelectedItem(m_arrItems.GetAt(nIndex), 0);
            } else {
                m_lbWeapons.SetSelectedItem(m_arrItems.GetAt(m_nWeaponCount - 1), 0);
            }
        } else if (m_sEquippedSlot0Text != "") {
            SetFocusedControl(&m_aEquippedSlot0, 0);
        }
    } else {
        g_pAppManager->m_pGuiManager->ShowPanel(7, 0);
        CGuiMessageBox* pDialog = g_pAppManager->m_pGuiManager->GetPanel(7);
        if (pDialog != 0) {
            pDialog->SetDialogType(1);
            pDialog->SetMessageStrRef(0x1cb2b);
        }
    }
}
