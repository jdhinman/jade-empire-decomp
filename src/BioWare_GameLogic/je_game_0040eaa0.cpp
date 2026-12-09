// Function: je_game_0040eaa0
// Address:  0x0040eaa0 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:56:36.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0040eaa0
/*
 * Notes:
 * CGameApp::ShutdownActiveSession (0x0040eaa0, 172 bytes, __thiscall, 0 stack args) tears down an active gameplay session, flushing UI overlays, renderer caches, active area state, audio, and combat state, handling kiosk-mode reboot logging, and tail-calling CGameApp::ExecuteShutdown.
 * 
 * Object layout & globals:
 * - CGameApp: CGameServer* m_pServer (+0xA0), CGuiManager* m_pGuiManager (+0xB4), CSessionState* m_pSession (+0xEB94).
 * - CSessionState: int m_nState (+0x00; value 7 indicates kiosk mode).
 * - Globals: int g_nSystemState (0x0076c654), uint8_t g_bKioskRebootFlag (0x0076c921), CCombatManager* g_pCombatManager (0x0076c92c), CGameApp* g_pGameApp (0x0076c924).
 * 
 * Algorithm & side effects:
 * 1. Returns immediately if m_pSession == NULL.
 * 2. Evaluates bDefaultState = (g_nSystemState == 0) and calls ResetPendingEvents() (0x0040c5c0).
 * 3. If GUI panel 0x41 is active (m_pGuiManager->GetPanel(0x41) != NULL), calls SetTransitionOverlay(0, bDefaultState) (0x004a34d0).
 * 4. Calls FlushRenderCache() (0x005dbec0) and ReleaseRenderTargets() (0x005d9e50).
 * 5. If m_pServer != NULL and m_pServer->GetActiveArea() != NULL, calls CleanupArea() (0x004ad450).
 * 6. Calls ShutdownAudioMixer() (0x005e5400) and g_pCombatManager->Reset() (0x00439080).
 * 7. If m_pSession->m_nState == 7, logs "Leave Kiosk on Potential Reboot - Shutdown\n" (0x00596ce0) and sets g_bKioskRebootFlag = 1.
 * 8. Tail-calls g_pGameApp->ExecuteShutdown() (0x0040d9b0).
 * 
 * Compiler codegen:
 * - MSVC 7.1 computes bDefaultState via `xor eax, eax; cmp [g_nSystemState], eax; sete al; mov edi, eax` and converts the final ExecuteShutdown() call into a sibcall (`pop esi; jmp`).
 */

#include "je_common.h"

struct CGuiPanel;

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelID);
};

struct CArea {
    void CleanupArea();
};

struct CGameServer {
    CArea* GetActiveArea();
};

struct CCombatManager {
    void Reset();
};

struct CSessionState {
    int m_nState; // +0x00
};

extern int g_nSystemState;
extern uint8_t g_bKioskRebootFlag;
extern CCombatManager* g_pCombatManager;

extern void ResetPendingEvents();
extern void SetTransitionOverlay(int nMode, int bActive);
extern void FlushRenderCache();
extern void ReleaseRenderTargets();
extern void ShutdownAudioMixer();
extern void DebugLogMessage(const char* szFormat, ...);

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CGameServer* m_pServer;       // +0xA0
    uint8_t m_padA4[0x10];
    CGuiManager* m_pGuiManager;   // +0xB4
    uint8_t m_padB8[0xEADC];
    CSessionState* m_pSession;    // +0xEB94

    void ExecuteShutdown();
    void ShutdownActiveSession();
};

extern CGameApp* g_pGameApp;

void CGameApp::ShutdownActiveSession() {
    if (m_pSession != 0) {
        int bDefaultState = (g_nSystemState == 0);
        ResetPendingEvents();
        if (m_pGuiManager->GetPanel(0x41) != 0) {
            SetTransitionOverlay(0, bDefaultState);
        }
        FlushRenderCache();
        ReleaseRenderTargets();
        if (m_pServer != 0 && m_pServer->GetActiveArea() != 0) {
            m_pServer->GetActiveArea()->CleanupArea();
        }
        ShutdownAudioMixer();
        g_pCombatManager->Reset();
        if (m_pSession->m_nState == 7) {
            DebugLogMessage("Leave Kiosk on Potential Reboot - Shutdown\n");
            g_bKioskRebootFlag = 1;
        }
        g_pGameApp->ExecuteShutdown();
    }
}
