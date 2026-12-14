// Function: je_ui_00573960
// Address:  0x00573960 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:58:35.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573960
/*
 * Notes:
 * CGuiMenuPanel::OnMenuEvent (UI_GUI_Menus.cpp) is a __thiscall GUI menu callback that filters incoming menu events against two sentinel values (literal 1 or the address of a static/global event descriptor) and, when matched, activates mode 1 on the client application's screen controller before refreshing the menu panel.
 * 
 * Globals and struct layout:
 * - g_ConfirmMenuEvent: global event descriptor object whose address is compared directly against pEventParam.
 * - g_pClientExoApp: global pointer to CClientExoAppInternal.
 * - CClientExoAppInternal +0xB4: CGuiScreenController* m_pScreenController — screen/menu controller receiving SetMenuMode(1).
 * 
 * Parameters and behavior:
 * - Takes two stack arguments (void* pSender at [esp+0x4], void* pEventParam at [esp+0x8], callee-cleaned via ret 0x8); pSender is ignored on this path.
 * - Checks whether pEventParam == (void*)1 or pEventParam == &g_ConfirmMenuEvent.
 * - If neither matches, returns immediately without modifying global or panel state.
 * - If either matches, invokes g_pClientExoApp->m_pScreenController->SetMenuMode(1) and then calls this->RefreshMenuLayout().
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Schedules the initial load and comparison of [esp+0x8] against 1 ahead of push esi; mov esi, ecx to hide latency before preserving this across the first member call.
 * - Uses a short-circuit je into the action block and jne to the shared pop esi; ret 0x8 epilogue.
 */

#include "je_common.h"

struct CGuiEventDescriptor {
    int m_nEventId;
};

extern CGuiEventDescriptor g_ConfirmMenuEvent;

class CGuiScreenController {
public:
    void SetMenuMode(int nMode);
};

class CClientExoAppInternal {
public:
    unsigned char m_pad00[0xB4];
    CGuiScreenController* m_pScreenController;
};

extern CClientExoAppInternal* g_pClientExoApp;

class CGuiMenuPanel {
public:
    void RefreshMenuLayout();
    void OnMenuEvent(void* pSender, void* pEventParam);
};

void CGuiMenuPanel::OnMenuEvent(void* pSender, void* pEventParam)
{
    if (pEventParam == (void*)1 || pEventParam == &g_ConfirmMenuEvent) {
        g_pClientExoApp->m_pScreenController->SetMenuMode(1);
        RefreshMenuLayout();
    }
}
