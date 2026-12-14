// Function: je_ui_0054e860
// Address:  0x0054e860 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:57:09.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054e860
/*
 * Notes:
 * GUI options panel event handler (CGuiOptionsPanel::OnControlEvent) in the BioWare Aurora Engine UI subsystem (UI_GUI_Menus). Filters incoming control/event sources and triggers a GUI manager state update followed by settings synchronization when a matching confirmation event occurs.
 * 
 * Parameters & Layout:
 * Uses __thiscall (this in ECX, 2 stack arguments cleaned via ret 0x8, void return):
 * - [esp+0x04]: int nEventType - unused event type parameter.
 * - [esp+0x08]: void* pEventSource - event source pointer or sentinel value.
 * Globals & Callees:
 * - 0x0075b528: static global event/control sentinel address (&g_nConfirmEventTag).
 * - 0x0076c924: g_pClientExoApp global pointer; dereferences m_pGuiManager at offset +0xb4.
 * - 0x0051bf00: CGuiManager::SetMenuFlag(int bEnable) invoked with 1.
 * - 0x0054e710: CGuiOptionsPanel::SyncSettings() which compares cached panel settings at +0x1d78 against global configuration state (0x0076ea50) and applies changes.
 * 
 * Algorithm & Codegen:
 * Loads pEventSource into EAX before saving ESI, compares against sentinel (void*)1 (jumping directly to the action block on match), and otherwise compares against &g_nConfirmEventTag (0x0075b528). Under MSVC 7.1 /O2 /Oy, the compiler interleaves the first cmp eax, 0x1 with push esi / mov esi, ecx to hide latency before the conditional branch.
 */

class CGuiManager {
public:
    void SetMenuFlag(int bEnable);
};

struct CClientExoApp {
    uint8_t      m_pad00[0xb4];
    CGuiManager* m_pGuiManager; // 0xb4
};

extern CClientExoApp* g_pClientExoApp;
extern int g_nConfirmEventTag;

class CGuiOptionsPanel {
public:
    void SyncSettings();
    void OnControlEvent(int nEventType, void* pEventSource);
};

void CGuiOptionsPanel::OnControlEvent(int nEventType, void* pEventSource) {
    (void)nEventType;
    if (pEventSource == (void*)1 || pEventSource == &g_nConfirmEventTag) {
        g_pClientExoApp->m_pGuiManager->SetMenuFlag(1);
        SyncSettings();
    }
}
