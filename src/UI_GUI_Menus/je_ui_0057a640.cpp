// Function: je_ui_0057a640
// Address:  0x0057a640 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:09:30.431Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0057a640
/*
 * Notes:
 * CGuiSelectionPanel::OnBackPressed (0x0057a640, 200 bytes) handles back/cancel input on a multi-list selection panel in Jade Empire's UI subsystem, either closing the panel and restoring the previous UI view when no entry is selected, or clearing the current selection across all five embedded list controls.
 * 
 * Parameters & Key Offsets:
 * - Takes void* pControl (unused) and void* pEvent; returns immediately unless pEvent equals (void*)1 or &g_kConfirmEventMarker (0x0075b528).
 * - CGuiSelectionPanel layout: CGuiOwner* m_pOwner (+0x28, vtable slot 0 returns CGuiManager*), five embedded 0x54C-byte CGuiListBox instances at +0x6a8, +0xbf4, +0x1140, +0x168c, and +0x1bd8, int m_nPrimarySelection (+0x23e8), and int m_nSecondarySelection (+0x23ec).
 * - CGuiManager::m_pActiveOverlay (+0x6c) points to a CGuiOverlay interface with SetVisible(int) at vtable slot 26 (+0x68).
 * 
 * Algorithm & Side Effects:
 * 1. If both m_nPrimarySelection < 0 and m_nSecondarySelection < 0:
 *    - Closes panel 0x2B via CGuiManager::ClosePanel (0x005613a0).
 *    - Fetches panel 0x1B via CGuiManager::GetPanel (0x0055d9f0) and refreshes it (0x0057cc40).
 *    - If CGuiManager::GetActiveOverlay() is non-null, calls SetVisible(1).
 * 2. Otherwise calls ResetSelectionState() (0x0057a480) and clears selection (-1, 0) via CGuiListBox::SetSelection (0x00523a40) on lists 0, 1, 4, 2, and 3 in that order.
 * 
 * Codegen Notes:
 * Staging `CGuiManager* pMgr = m_pOwner->GetGuiManager(); pMgr->GetPanel(0x1B)->Refresh();` places `push 0x1b` after the virtual `GetGuiManager()` call, while accessing `m_pActiveOverlay` through inline `GetActiveOverlay()` loads `ecx` directly from `[eax+0x6c]` without a redundant `mov ecx, eax`.
 */

#include "je_common.h"

struct CGuiEventMarker {
    int m_nUnused;
};

extern CGuiEventMarker g_kConfirmEventMarker;

struct CGuiOverlay {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25();
    virtual void SetVisible(int bVisible); // +0x68 (slot 26)
};

struct CGuiPanel {
    void Refresh();
};

struct CGuiManager {
    uint8_t m_pad00[0x6C];
    CGuiOverlay* m_pActiveOverlay; // +0x6C
    CGuiOverlay* GetActiveOverlay() { return m_pActiveOverlay; }

    void ClosePanel(int nPanelId);
    CGuiPanel* GetPanel(int nPanelId);
};

struct CGuiOwner {
    virtual CGuiManager* GetGuiManager(); // +0x00 (slot 0)
};

struct CGuiListBox {
    uint8_t m_pad00[0x54C];
    void SetSelection(int nIndex, int bNotify);
};

class CGuiSelectionPanel {
public:
    uint8_t m_pad00[0x28];
    CGuiOwner* m_pOwner;       // +0x28
    uint8_t m_pad2C[0x67C];
    CGuiListBox m_aLists[5];   // +0x6A8 (0x6A8, 0xBF4, 0x1140, 0x168C, 0x1BD8)
    uint8_t m_pad2124[0x2C4];
    int m_nPrimarySelection;   // +0x23E8
    int m_nSecondarySelection; // +0x23EC

    void ResetSelectionState();
    void OnBackPressed(void* pControl, void* pEvent);
};

void CGuiSelectionPanel::OnBackPressed(void* pControl, void* pEvent) {
    (void)pControl;
    if (pEvent != (void*)1 && pEvent != (void*)&g_kConfirmEventMarker) {
        return;
    }

    if (m_nPrimarySelection < 0 && m_nSecondarySelection < 0) {
        m_pOwner->GetGuiManager()->ClosePanel(0x2B);
        CGuiManager* pMgr = m_pOwner->GetGuiManager();
        pMgr->GetPanel(0x1B)->Refresh();
        if (m_pOwner->GetGuiManager()->GetActiveOverlay() != 0) {
            m_pOwner->GetGuiManager()->GetActiveOverlay()->SetVisible(1);
        }
    } else {
        ResetSelectionState();
        m_aLists[0].SetSelection(-1, 0);
        m_aLists[1].SetSelection(-1, 0);
        m_aLists[4].SetSelection(-1, 0);
        m_aLists[2].SetSelection(-1, 0);
        m_aLists[3].SetSelection(-1, 0);
    }
}
