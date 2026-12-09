// Function: je_crt_0054be20
// Address:  0x0054be20 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:24:32.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054be20
/*
 * Notes:
 * CGuiSaveConfirmScreen::OnBackPressed handles backing out of the save-game confirmation dialog, clearing the pending slot selection and returning to the save list panel.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiSaveConfirmScreen` (`CGuiScreenManager* m_pScreenManager` at `+0x28`, `SSaveGameEntry* m_pSelectedEntry` at `+0x1080`).
 * - `SSaveGameEntry` holds `m_nSlotIndex` at `+0xc` and `m_nSubSlotIndex` at `+0x10`.
 * - Stack arguments (`__thiscall`, `ret 0x8`): `void* pControl` (unused), `void* pAction`.
 * - Global `g_sGuiConfirmAction` (`0x75b528`) is a sentinel action token address; `pAction` is matched against `(void*)1` or `&g_sGuiConfirmAction`.
 * 
 * Algorithm & Side Effects:
 * - If `pAction` does not match `(void*)1` or `&g_sGuiConfirmAction`, returns immediately.
 * - If `m_pSelectedEntry != 0`, resets both `m_nSlotIndex` and `m_nSubSlotIndex` to `-1`.
 * - Queries panel `0x5f` via `m_pScreenManager->GetPanelSystem()->GetPanel(0x5f)`; if non-null, detaches `this` via `DetachOwner(this)`.
 * - Closes panel `0x61`, opens panel `0x60` (modal=0), retrieves panel `0x60`, and passes `m_pSelectedEntry` to its `SetSaveEntry`.
 * 
 * Compiler Codegen:
 * - Caching `m_pSelectedEntry` into a local pointer avoids reloading `[esi+0x1080]` between the two `-1` stores; binding `GetPanelSystem()` to a local before `GetPanel` matches the exact push-after-virtual-call ordering.
 */

#include "je_common.h"

struct SGuiActionToken {
    int m_nCode;
};

extern SGuiActionToken g_sGuiConfirmAction;

struct SSaveGameEntry {
    unsigned char m_pad[0xc];
    int m_nSlotIndex;
    int m_nSubSlotIndex;
};

class CGuiSubPanel {
public:
    void DetachOwner(void* pOwner);
    void SetSaveEntry(SSaveGameEntry* pEntry);
};

class CGuiPanelSystem {
public:
    CGuiSubPanel* GetPanel(int nPanelId);
    void ClosePanel(int nPanelId);
    void OpenPanel(int nPanelId, int bModal);
};

class CGuiScreenManager {
public:
    virtual CGuiPanelSystem* GetPanelSystem();
};

class CGuiSaveConfirmScreen {
public:
    void OnBackPressed(void* pControl, void* pAction);

    unsigned char m_padA[0x28];
    CGuiScreenManager* m_pScreenManager;
    unsigned char m_padB[0x1054];
    SSaveGameEntry* m_pSelectedEntry;
};

void CGuiSaveConfirmScreen::OnBackPressed(void* pControl, void* pAction) {
    if (pAction == (void*)1 || pAction == (void*)&g_sGuiConfirmAction) {
        SSaveGameEntry* pEntry = m_pSelectedEntry;
        if (pEntry != 0) {
            pEntry->m_nSlotIndex = -1;
            pEntry->m_nSubSlotIndex = -1;
        }
        CGuiPanelSystem* pSys = m_pScreenManager->GetPanelSystem();
        if (pSys->GetPanel(0x5f) != 0) {
            pSys = m_pScreenManager->GetPanelSystem();
            pSys->GetPanel(0x5f)->DetachOwner(this);
        }
        m_pScreenManager->GetPanelSystem()->ClosePanel(0x61);
        m_pScreenManager->GetPanelSystem()->OpenPanel(0x60, 0);
        pSys = m_pScreenManager->GetPanelSystem();
        CGuiSubPanel* pPanel = pSys->GetPanel(0x60);
        pPanel->SetSaveEntry(m_pSelectedEntry);
    }
}
