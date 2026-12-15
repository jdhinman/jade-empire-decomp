// Function: je_crt_0054fe60
// Address:  0x0054fe60 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:01:29.401Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054fe60
/*
 * Notes:
 * GUI button event callback handler that opens menu panel `0x4a`, enables the flag on panel `2`, marks the application menu active, and triggers a confirmation UI sound (`CGuiButtonCallback::OnButtonEvent`, VA `0x0054fe60`, 77 bytes).
 * 
 * Parameters & Layout:
 * - `__thiscall` (`this` = `CGuiButtonCallback*` in `ECX`, 2 stack arguments `void* pControl` and `int nEventType`, `ret 0x8`).
 * - `this+0x28`: `CGuiPanel* m_pOwnerPanel` — owning GUI panel whose `vtable[0]` (`GetGuiManager()`) returns the `CGuiManager*` singleton.
 * - Global `g_pAppManager` (`0x76c924`): `CAppManager*` singleton with `int m_bMenuActive` at offset `+0x34`.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `nEventType == 1` (`[esp+0x8]`); if not equal, returns immediately without modifying state.
 * 2. Calls `m_pOwnerPanel->GetGuiManager()->OpenPanel(0x4a)` (`0x5613a0`) to open panel ID `0x4a`.
 * 3. Queries `CGuiManager* pGuiMgr = m_pOwnerPanel->GetGuiManager()`, looks up panel ID `2` via `CGuiManager::GetPanel(2)` (`0x55d9f0`), and sets bit 1 of its state bitfield (`+0x10c`) via `CGuiPanel::SetActive(1)` (`0x569ac0`).
 * 4. Sets `g_pAppManager->m_bMenuActive = 1` (`g_pAppManager+0x34`).
 * 5. Plays UI sound index `1` on `m_pOwnerPanel` via `CGuiPanel::PlaySoundEffect(1)` (`0x51bf00`).
 * 
 * Codegen Notes:
 * - Chaining `m_pOwnerPanel->GetGuiManager()->OpenPanel(0x4a)` causes MSVC 7.1 `/O2` to emit `push 0x4a` before `call DWORD PTR [eax]`, whereas binding `pGuiMgr` in a local before `pGuiMgr->GetPanel(2)->SetActive(1)` places `push 0x1` and `push 0x2` immediately after `call DWORD PTR [edx]`, matching all 26 instructions identically.
 */

#include "je_common.h"

class CGuiPanel;

class CGuiManager {
public:
    void OpenPanel(int nPanelId);
    CGuiPanel* GetPanel(int nPanelId);
};

class CGuiPanel {
public:
    virtual CGuiManager* GetGuiManager();

    void SetActive(int bActive);
    void PlaySoundEffect(signed char nSoundIndex);
};

class CAppManager {
public:
    unsigned char m_pad00[0x34];
    int m_bMenuActive;
};

extern CAppManager* g_pAppManager;

class CGuiButtonCallback {
public:
    unsigned char m_pad00[0x28];
    CGuiPanel* m_pOwnerPanel;

    void OnButtonEvent(void* pControl, int nEventType);
};

void CGuiButtonCallback::OnButtonEvent(void* pControl, int nEventType) {
    if (nEventType == 1) {
        m_pOwnerPanel->GetGuiManager()->OpenPanel(0x4a);
        CGuiManager* pGuiMgr = m_pOwnerPanel->GetGuiManager();
        pGuiMgr->GetPanel(2)->SetActive(1);
        g_pAppManager->m_bMenuActive = 1;
        m_pOwnerPanel->PlaySoundEffect(1);
    }
}
