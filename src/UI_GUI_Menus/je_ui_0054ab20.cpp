// Function: je_ui_0054ab20
// Address:  0x0054ab20 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:41.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054ab20
/*
 * Notes:
 * CGuiDialogScreen::OnConfirmButtonEvent (0x0054ab20, UI_GUI_Menus.cpp) is a GUI button/action callback that closes the active dialog screen without saving changes when triggered by the primary confirm sentinel or global confirm action tag.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CGuiDialogScreen* (ECX); takes two stack parameters (ret 0x8): nEventType (unused int) and pControlTag (void* at [esp+0x8]).
 * 
 * Algorithm and Side Effects:
 * 1. Compares pControlTag against sentinel (void*)1 or the static address of g_ConfirmActionTag (0x0075b528).
 * 2. When either matches, invokes CloseMenu(0) (0x0054a570) on the same this pointer.
 * 3. Otherwise returns immediately with no side effects.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits a frameless 8-instruction handler (26 bytes): loads [esp+0x8] into EAX, tests against 1 (je) and <addr> (jne to ret), pushes 0, calls 0x0054a570, and returns via ret 0x8.
 */

#include "je_common.h"

extern uint32_t g_ConfirmActionTag;

class CGuiDialogScreen {
public:
    void CloseMenu(int bSaveChanges);
    void OnConfirmButtonEvent(int nEventType, void* pControlTag);
};

void CGuiDialogScreen::OnConfirmButtonEvent(int nEventType, void* pControlTag) {
    if (pControlTag == (void*)1 || pControlTag == &g_ConfirmActionTag) {
        CloseMenu(0);
    }
}
