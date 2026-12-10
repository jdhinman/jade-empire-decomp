// Function: je_game_00493810
// Address:  0x00493810 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:19:11.542Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493810
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's NWScript command implementer (`CVirtualMachineCmdImplementer::ExecuteCommandSetSecondaryTimer` in `BioWare_GameLogic.cpp`). Pops a total-seconds integer from the VM stack, converts it into minutes and remainder seconds, and stores them into the secondary timer fields of HUD timer panel `0x27`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: unused (`ret 0x8`, `(int nCommandId, int nParameters)`).
 * - `g_pAppManager` (`0x76c924`): `+0x9c` = `m_pVirtualMachine` (`StackPopInteger` at `0x6948f0`), `+0xb4` = `m_pGuiManager` (`FindPanelById` at `0x55d9f0`).
 * - `g_nSecondsPerMinute` (`0x6ec898` = `60` / `0x3c`): unsigned divisor for minute/second conversion.
 * - `CGuiTimerPanel` (panel ID `0x27`): `+0x1918` (`m_nSecondaryMinutes`, `unsigned int`), `+0x1920` (`m_dSecondarySeconds`, `double`, 8-byte aligned after 4 bytes padding).
 * 
 * Algorithm & Side Effects:
 * 1. Pops `nTotalSeconds` via `StackPopInteger(&nTotalSeconds)`; returns `-100` (`0xffffff9c`) on failure.
 * 2. Checks `g_pAppManager->m_pGuiManager->FindPanelById(0x27) != 0`.
 * 3. Computes unsigned quotient `nMinutes = (unsigned int)nTotalSeconds / g_nSecondsPerMinute` and remainder `nRemSeconds = (unsigned int)nTotalSeconds % g_nSecondsPerMinute`.
 * 4. Re-fetches panel `0x27`, writes `m_nSecondaryMinutes = nMinutes`, converts `nRemSeconds` via `fild` -> `fstp qword` to `m_dSecondarySeconds`, and returns `0`.
 * 
 * Modding & Codegen Notes:
 * Direct twin of `ExecuteCommandSetPrimaryTimer` (`0x493790`, offsets `+0x190c`/`+0x1910`). Shrink-wrapping `push esi` inside the panel-found branch matches MSVC 7.1's exact 34-instruction emission.
 */

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
};

class CGuiTimerPanel {
public:
    unsigned char m_pad00[0x1918];
    unsigned int m_nSecondaryMinutes;
    double m_dSecondarySeconds;
};

class CGuiManager {
public:
    CGuiTimerPanel* FindPanelById(int nPanelId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x14];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;
extern unsigned int g_nSecondsPerMinute;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandSetSecondaryTimer(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandSetSecondaryTimer(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nTotalSeconds;
    if (!pVM->StackPopInteger(&nTotalSeconds)) {
        return -100;
    }
    if (g_pAppManager->m_pGuiManager->FindPanelById(0x27) != 0) {
        unsigned int nMinutes = (unsigned int)nTotalSeconds / g_nSecondsPerMinute;
        int nRemSeconds = (unsigned int)nTotalSeconds % g_nSecondsPerMinute;
        CGuiTimerPanel* pPanel = g_pAppManager->m_pGuiManager->FindPanelById(0x27);
        pPanel->m_nSecondaryMinutes = nMinutes;
        pPanel->m_dSecondarySeconds = (double)nRemSeconds;
    }
    return 0;
}
