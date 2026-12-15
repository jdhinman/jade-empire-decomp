// Function: je_crt_0053c760
// Address:  0x0053c760 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:22:58.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c760
/*
 * Notes:
 * CGuiJournalPanel::OnSelectEntry (VA 0x0053c760, 68 B, Engine_Runtime_CRT.cpp) handles selection of a journal/list entry by opening the detail panel at index `0x61` (97) and forwarding the selected entry pointer to that panel.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, cleans 4 bytes via `ret 0x4`): `CGuiJournalPanel*` instance.
 * - `nControlId` (`[esp+0x4]`): unused integer callback parameter; its stack slot is reused for the tail call to `SetDetailTarget`.
 * - `this+0x28` (`m_pPanelHost`): `CGuiPanelHost*` whose vtable slot 0 (`GetPanelManager()`) returns the `CGuiPanelManager*`.
 * - `this+0x40d0` (`m_pSelectedEntry`): pointer to the currently selected entry data (nullable).
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_pSelectedEntry != NULL`; if null, returns immediately (`ret 0x4`).
 * 2. Calls `m_pPanelHost->GetPanelManager()->OpenPanel(0x61, 0)` (VA `0x5653b0`) to open/show panel 97 non-modally.
 * 3. Re-queries `m_pPanelHost->GetPanelManager()`, retrieves panel 97 via `GetPanelByIndex(0x61)` (VA `0x55d9f0`), and passes `m_pSelectedEntry` to `CGuiDetailPanel::SetDetailTarget` (VA `0x54c420`, which stores the pointer at `[panel+0x1080]` and refreshes the panel) via a sibling tail call (`jmp`).
 * 
 * Codegen Notes:
 * In the first chained call, MSVC 7.1 pushes `0x0` and `0x61` before invoking `call DWORD PTR [eax]` (`GetPanelManager`). Storing the second `GetPanelManager()` result in a local `pPanelManager` before calling `GetPanelByIndex(0x61)` places `push 0x61` after `call DWORD PTR [edx]`, matching all 24 instructions exactly.
 */

#include "je_common.h"

class CGuiDetailPanel {
public:
    void SetDetailTarget(void* pTargetData);
};

class CGuiPanelManager {
public:
    void OpenPanel(int nPanelIndex, int bModal);
    CGuiDetailPanel* GetPanelByIndex(int nPanelIndex);
};

class CGuiPanelHost {
public:
    virtual CGuiPanelManager* GetPanelManager();
};

class CGuiJournalPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiPanelHost* m_pPanelHost;    // 0x28
    unsigned char m_pad2c[0x40a4];
    void* m_pSelectedEntry;         // 0x40d0

    void OnSelectEntry(int nControlId);
};

void CGuiJournalPanel::OnSelectEntry(int nControlId) {
    if (m_pSelectedEntry != 0) {
        m_pPanelHost->GetPanelManager()->OpenPanel(0x61, 0);
        CGuiPanelManager* pPanelManager = m_pPanelHost->GetPanelManager();
        CGuiDetailPanel* pDetail = pPanelManager->GetPanelByIndex(0x61);
        pDetail->SetDetailTarget(m_pSelectedEntry);
    }
}
