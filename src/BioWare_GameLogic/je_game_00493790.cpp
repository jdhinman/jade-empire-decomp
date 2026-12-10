// Function: je_game_00493790
// Address:  0x00493790 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:18:54.408Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493790
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's NWScript command implementer (`CVirtualMachineCmdImplementer::ExecuteCommandSetPrimaryTimer` in `BioWare_GameLogic.cpp`). Pops a total-seconds integer from the VM stack, splits it into minutes and remaining seconds, and updates the primary countdown fields of HUD timer panel `0x27`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: unused (`ret 0x8`, `(int nCommandId, int nParameters)`).
 * - `g_pAppManager` (`0x76c924`): `+0x9c` = `m_pVirtualMachine` (`StackPopInteger` at `0x6948f0`), `+0xb4` = `m_pGuiManager` (`FindPanelById` at `0x55d9f0`).
 * - `g_nSecondsPerMinute` (`0x6ec898` = `60` / `0x3c`): unsigned divisor for minute/second conversion.
 * - `CGuiTimerPanel` (panel ID `0x27`): `+0x190c` (`m_nMinutes`, `unsigned int`), `+0x1910` (`m_dSeconds`, `double`).
 * 
 * Algorithm & Side Effects:
 * 1. Pops `nTotalSeconds` via `StackPopInteger(&nTotalSeconds)`; returns `-100` (`0xffffff9c`) on stack underflow.
 * 2. Checks `g_pAppManager->m_pGuiManager->FindPanelById(0x27) != 0`.
 * 3. Computes unsigned quotient `nMinutes = (unsigned int)nTotalSeconds / g_nSecondsPerMinute` and remainder `nRemSeconds = (unsigned int)nTotalSeconds % g_nSecondsPerMinute`.
 * 4. Re-fetches panel `0x27`, stores `m_nMinutes = nMinutes`, converts `nRemSeconds` via `fild` -> `fstp qword` into `m_dSeconds`, and returns `0`.
 * 
 * Modding & Codegen Notes:
 * Direct twin of `ExecuteCommandSetSecondaryTimer` (`0x493810`, which targets `+0x1918`/`+0x1920`). Unsigned division (`div`) paired with signed `fild` conversion of `nRemSeconds` matches MSVC 7.1's exact 8-byte stack layout (`sub esp, 8`).
 */

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
};

class CGuiTimerPanel {
public:
    unsigned char m_pad00[0x190C];
    unsigned int m_nMinutes;
    double m_dSeconds;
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
    int ExecuteCommandSetPrimaryTimer(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandSetPrimaryTimer(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nTotalSeconds;
    if (!pVM->StackPopInteger(&nTotalSeconds)) {
        return -100;
    }
    if (g_pAppManager->m_pGuiManager->FindPanelById(0x27) != 0) {
        unsigned int nMinutes = (unsigned int)nTotalSeconds / g_nSecondsPerMinute;
        int nRemSeconds = (unsigned int)nTotalSeconds % g_nSecondsPerMinute;
        CGuiTimerPanel* pPanel = g_pAppManager->m_pGuiManager->FindPanelById(0x27);
        pPanel->m_nMinutes = nMinutes;
        pPanel->m_dSeconds = (double)nRemSeconds;
    }
    return 0;
}
