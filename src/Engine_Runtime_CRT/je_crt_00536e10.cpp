// Function: je_crt_00536e10
// Address:  0x00536e10 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:27:11.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00536e10
/*
 * Notes:
 * CGuiListPanel::OnNotification handles GUI panel notification events, resetting the active screen focus, refreshing the panel list, and triggering a UI feedback sound when the notification originates from a recognized confirmation or default source.
 * 
 * Parameters & Struct Layout:
 * - `this` (`CGuiListPanel*`, passed in `ECX` and preserved in `ESI`): Target GUI list panel whose `RefreshList` member is invoked on matching events.
 * - `nEventId` (`int`, `[esp+0x4]` on entry): Unused event identifier parameter; preserved in the two-argument `__thiscall` signature (`ret 8`).
 * - `pSender` (`void*`, `[esp+0x8]` on entry): Sender/source token compared against sentinel `(void*)1` and the address of a global notification source object (`&g_nDefaultNotificationSource`).
 * - `g_pClientExoApp` (`CClientExoApp*`, global pointer):
 *   - `+0xa0` (`CGuiManager* m_pGuiManager`): GUI manager queried for the active screen.
 *   - `+0xb4` (`CGuiSoundManager* m_pSoundManager`): Audio/UI sound subsystem used to play interface sound cues.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether `pSender` equals sentinel `(void*)1` or `&g_nDefaultNotificationSource`. If neither matches, exits immediately with no side effects.
 * 2. Fetches the active `CGuiScreen*` via `g_pClientExoApp->m_pGuiManager->GetActiveScreen()` and invokes `ResetFocus()` on it.
 * 3. Calls `this->RefreshList(0)` to rebuild/update the panel list without resetting selection state.
 * 4. Reloads `g_pClientExoApp` and calls `m_pSoundManager->PlayGuiSound(7)` to play UI feedback sound ID `7`.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), `g_pClientExoApp` is reloaded from global memory after `RefreshList(0)` because the non-inlined member calls may alias global state, producing `mov eax, ds:<addr>` before the first chain and `mov ecx, DWORD PTR ds:<addr>` before the second.
 */

#include "je_common.h"

class CGuiScreen {
public:
    void ResetFocus();
};

class CGuiManager {
public:
    CGuiScreen* GetActiveScreen();
};

class CGuiSoundManager {
public:
    void PlayGuiSound(int nSoundId);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xa0];
    CGuiManager* m_pGuiManager;
    unsigned char m_padA4[0x10];
    CGuiSoundManager* m_pSoundManager;
};

extern CClientExoApp* g_pClientExoApp;
extern int g_nDefaultNotificationSource;

class CGuiListPanel {
public:
    void RefreshList(int bResetSelection);
    void OnNotification(int nEventId, void* pSender);
};

void CGuiListPanel::OnNotification(int nEventId, void* pSender) {
    (void)nEventId;
    if (pSender == (void*)1 || pSender == (void*)&g_nDefaultNotificationSource) {
        g_pClientExoApp->m_pGuiManager->GetActiveScreen()->ResetFocus();
        RefreshList(0);
        g_pClientExoApp->m_pSoundManager->PlayGuiSound(7);
    }
}
