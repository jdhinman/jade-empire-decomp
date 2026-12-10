// Function: je_crt_0054ff60
// Address:  0x0054ff60 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:01:19.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054ff60
/*
 * Notes:
 * CGuiPanelHandler::OnPanelConfirm (0x0054FF60, 95 bytes, Engine_Runtime_CRT.cpp) handles confirmation input on a GUI panel when the game is in input modes 2 or 3, resetting sub-panel 3 state and dispatching menu transition events.
 * 
 * Parameters & Layout:
 * - this (CGuiPanelHandler*): GUI panel event listener storing CGuiMenuHost* m_pMenuHost at offset +0x28.
 * - nParamA (int), nParamB (int): standard UI callback parameters (unused; cleaned via ret 0x8).
 * - Global g_nGameInputMode (0x0076C58C): current UI/input mode enum checked against values 2 and 3.
 * - CGuiMenuHost: vtable slot +0x00 (GetMenuManager) returns CGuiMenuManager* supporting SetPanelState (0x005653B0), GetSubPanel (0x0055D9F0, returning CGuiSubPanel* with byte m_bDirtyFlag at +0x2AD0), and DispatchMenuEvent (0x005613A0).
 * 
 * Algorithm & Side Effects:
 * Checks whether g_nGameInputMode equals 2 or 3; if neither, returns immediately. Otherwise fetches the active menu manager via m_pMenuHost->GetMenuManager() for each operation: calls SetPanelState(3, 0), clears m_bDirtyFlag (+0x2AD0) to 0 on GetSubPanel(3), and dispatches menu events 0x4A and 2 in sequence.
 * 
 * Modding & Codegen Notes:
 * Coordinates panel close/confirm transitions for specific input/platform modes (2 and 3). Re-querying m_pMenuHost->GetMenuManager() before each call matches the four back-to-back vtable[0] invocations in the binary.
 */

#include "je_common.h"

struct CGuiSubPanel {
    unsigned char m_pad00[0x2AD0];
    unsigned char m_bDirtyFlag;
};

class CGuiMenuManager {
public:
    void SetPanelState(int nPanelId, int nState);
    CGuiSubPanel* GetSubPanel(int nPanelId);
    void DispatchMenuEvent(int nEventId);
};

class CGuiMenuHost {
public:
    virtual CGuiMenuManager* GetMenuManager() = 0;
};

extern int g_nGameInputMode;

class CGuiPanelHandler {
public:
    unsigned char m_pad00[0x28];
    CGuiMenuHost* m_pMenuHost;

    void OnPanelConfirm(int nParamA, int nParamB);
};

void CGuiPanelHandler::OnPanelConfirm(int nParamA, int nParamB) {
    if (g_nGameInputMode == 2 || g_nGameInputMode == 3) {
        m_pMenuHost->GetMenuManager()->SetPanelState(3, 0);
        CGuiMenuManager* pMgr = m_pMenuHost->GetMenuManager();
        pMgr->GetSubPanel(3)->m_bDirtyFlag = 0;
        m_pMenuHost->GetMenuManager()->DispatchMenuEvent(0x4A);
        m_pMenuHost->GetMenuManager()->DispatchMenuEvent(2);
    }
}
