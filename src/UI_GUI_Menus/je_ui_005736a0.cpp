// Function: je_ui_005736a0
// Address:  0x005736a0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:38:39.893Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005736a0
/*
 * Notes:
 * Role & Subsystem:
 * GUI menu panel input/activation callback (`CGuiPanelOptions::OnOptionButtonActivated`) in the Jade Empire UI menu subsystem (`UI_GUI_Menus.cpp`). Plays the standard menu confirmation sound effect and refreshes the panel's item list when triggered by a button activation or confirm event.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): `CGuiPanelOptions` menu panel instance:
 *   - `+0x28` (`CGuiManager* m_pGuiManager`): pointer to the active GUI manager interface whose vtable slot 0 (`[eax+0]`) returns the `CGuiSoundSet*` object.
 * - nControlId (int, `[esp+4]`): unused control ID forwarded by the GUI event dispatcher.
 * - pEventTag (`CGuiEventTag*`, `[esp+8]`): event/action identifier; compared against sentinel value `1` or the global UI activation event tag at `0x0075B528`.
 * 
 * Algorithm & Side Effects:
 * Checks whether `pEventTag` matches `1` or `&g_GuiActivateEvent` (`0x0075B528`). If neither matches, returns immediately without side effects (`ret 8`). Otherwise, retrieves the UI sound set via `m_pGuiManager->GetSoundSet()`, calls `CGuiSoundSet::PlayGuiSound(1)` (0x0051BF00) to play sound index 1, and invokes `RefreshOptionsList()` (0x00571020) to rebuild/update the menu panel's displayed entries.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) pushes the constant argument `1` for `PlayGuiSound(char)` before evaluating the zero-argument virtual call `GetSoundSet()` (`push 1; call [eax]; mov ecx, eax; call 0x51bf00`), preserving `this` in `esi` across both calls.
 */

#include "je_common.h"

class CGuiSoundSet {
public:
    void PlayGuiSound(char nSoundIndex);
};

class CGuiManager {
public:
    virtual CGuiSoundSet* GetSoundSet() = 0;
};

struct CGuiEventTag {
    int m_nReserved;
};

extern CGuiEventTag g_GuiActivateEvent;

class CGuiPanelOptions {
public:
    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager;

    void RefreshOptionsList();
    void OnOptionButtonActivated(int nControlId, CGuiEventTag* pEventTag);
};

void CGuiPanelOptions::OnOptionButtonActivated(int nControlId, CGuiEventTag* pEventTag) {
    (void)nControlId;
    if (pEventTag == (CGuiEventTag*)1 || pEventTag == &g_GuiActivateEvent) {
        m_pGuiManager->GetSoundSet()->PlayGuiSound(1);
        RefreshOptionsList();
    }
}
