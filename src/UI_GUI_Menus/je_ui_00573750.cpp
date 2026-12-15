// Function: je_ui_00573750
// Address:  0x00573750 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:02:26.394Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573750
/*
 * Notes:
 * UI cancel/back event callback for the brightness options menu (`lti_opt_bright`, `UI_GUI_Menus.cpp`). Registered as a member-function callback on the cancel button control (events 0x05 and 0x29) and on the menu panel itself (events 0x06 and 0x25) to handle controller/keyboard back and button click actions.
 * 
 * Signature & Parameters:
 * - `__thiscall void CGuiOptionsBrightnessMenu::HandleCancelEvent(void* pSender, void* pEventData)` (`ret 0x8`).
 * - `this` (`ECX`, saved in `ESI`): pointer to the brightness options menu instance.
 * - `pSender` (`[esp+0x4]`): unused event sender/control pointer.
 * - `pEventData` (`[esp+0x8]`): event payload/source pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Guards execution by checking whether `pEventData` equals either the sentinel value `(void*)1` or the address of the global GUI input sentinel (`0x0075b528`). Any other event payload is ignored and returns immediately.
 * 2. Reads the global client application pointer `g_pClientExoApp` (`0x0076c924`), dereferences `m_pGuiManager` at offset `+0xB4`, and invokes `CGuiManager::PlayGuiSound(1)` (`0x0051bf00`) to play the standard menu cancel/back sound effect.
 * 3. Calls `CGuiOptionsBrightnessMenu::PromptOrCloseMenu()` (`0x005713b0`) on `this`, which compares the current brightness setting against the saved value and either opens a confirmation dialog or dismisses the menu.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` emits `cmp eax, 1; je` followed by `cmp eax, OFFSET g_GuiInputSentinel; jne` directly from the pointer short-circuit OR, preserving `this` in `ESI` across the two `__thiscall` calls and cleaning 8 bytes of stack arguments.
 */

#include "je_common.h"

struct CGuiManager {
    void PlayGuiSound(signed char nSoundIndex);
};

struct CClientExoApp {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CClientExoApp* g_pClientExoApp;
extern int g_GuiInputSentinel;

class CGuiOptionsBrightnessMenu {
public:
    void HandleCancelEvent(void* pSender, void* pEventData);
    void PromptOrCloseMenu();
};

void CGuiOptionsBrightnessMenu::HandleCancelEvent(void* pSender, void* pEventData) {
    if (pEventData == reinterpret_cast<void*>(1) || pEventData == &g_GuiInputSentinel) {
        g_pClientExoApp->m_pGuiManager->PlayGuiSound(1);
        PromptOrCloseMenu();
    }
}
