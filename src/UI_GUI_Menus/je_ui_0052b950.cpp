// Function: je_ui_0052b950
// Address:  0x0052b950 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:17:40.175Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052b950
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiMenuScreen::OnMenuEvent` (`UI_GUI_Menus.cpp`, VA `0x0052b950`, 51 bytes) is a `__thiscall` UI event callback on a menu screen class that responds to confirmation/activation events by transitioning the GUI manager to screen ID `0x2C` (44) and playing UI feedback sound index `1`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CGuiMenuScreen*` instance.
 *   - `+0x28`: `CUiSoundSet* m_pUiSoundSet` — UI sound-bank helper providing `PlayUiSound(int8_t nSoundIndex)` (`0x0051bf00`, which validates the signed byte index against `[ecx+0x4C]` and triggers playback via the audio manager at `0x0076c92c`).
 * - `void* pSender` (`[esp+0x4]`, unused): originating control/widget pointer.
 * - `void* pEvent` (`[esp+0x8]`): event identifier or sentinel token compared against `(void*)1` and `&g_uiConfirmEventToken` (`0x0075b528`).
 * - Global `g_pAppManager` (`0x0076c924`): `CAppManager*` holding `CGuiManager* m_pGuiManager` at `+0xB4`, whose `OpenScreen(int nScreenId)` is at `0x005613a0`.
 * 
 * Algorithm & Side Effects:
 * 1. Tests whether `pEvent == (void*)1 || pEvent == &g_uiConfirmEventToken`. If neither matches, returns immediately (`ret 0x8`).
 * 2. Otherwise invokes `g_pAppManager->m_pGuiManager->OpenScreen(0x2C)` and then `m_pUiSoundSet->PlayUiSound(1)`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (`/O2`) loads `pEvent` into `eax`, saves `this` in `esi`, and emits the short-circuit `||` as `cmp eax, 1; je` followed by `cmp eax, <addr>; jne` directly to the `pop esi; ret 0x8` epilogue.
 */

#include "je_common.h"

class CGuiManager {
public:
    void OpenScreen(int nScreenId);
};

class CAppManager {
public:
    uint8_t m_pad00[0xB4];
    CGuiManager* m_pGuiManager; // +0xB4
};

extern CAppManager* g_pAppManager;

class CUiSoundSet {
public:
    void PlayUiSound(int8_t nSoundIndex);
};

struct CGuiEventToken {
    int m_nReserved;
};

extern CGuiEventToken g_uiConfirmEventToken;

class CGuiMenuScreen {
public:
    uint8_t m_pad00[0x28];
    CUiSoundSet* m_pUiSoundSet; // +0x28

    void OnMenuEvent(void* pSender, void* pEvent);
};

void CGuiMenuScreen::OnMenuEvent(void* pSender, void* pEvent) {
    if (pEvent == (void*)1 || pEvent == &g_uiConfirmEventToken) {
        g_pAppManager->m_pGuiManager->OpenScreen(0x2C);
        m_pUiSoundSet->PlayUiSound(1);
    }
}
