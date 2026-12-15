// Function: je_game_00496940
// Address:  0x00496940 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:05:01.885Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00496940
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGiveExperience (BioWare_GameLogic.cpp, VA 0x00496940, 72 bytes) implements the NWScript experience award command handler, popping an integer amount from the VM stack and forwarding non-negative amounts to the GUI experience display subsystem.
 * 
 * Parameters and key globals/offsets:
 * - Standard VM command handler signature (this in ECX unused, nCommandId and nParameters on stack, ret 0x8).
 * - g_pAppManager (0x0076c924): +0x9c holds CVirtualMachine* m_pVirtualMachine, +0xa0 holds CGuiManager* m_pGuiManager.
 * 
 * Algorithm and side effects:
 * Pops a 32-bit integer into local nAmount via CVirtualMachine::StackPopInteger (0x006948f0). If the stack pop fails, returns -100 (0xffffff9c, VM stack underflow error). Otherwise, if nAmount >= 0, queries CGuiManager::GetExperienceDisplay (0x00424700) and invokes CExperienceDisplay::ShowExperienceGain(nAmount) (0x004f0cf0). Returns 0 (VM success) in all non-underflow cases.
 * 
 * Edge cases and codegen notes:
 * Negative experience amounts are silently ignored and still return 0. Under MSVC 7.1 /O2, caching m_pVirtualMachine and m_pGuiManager in local pointers produces the exact scratch register assignment (eax for g_pAppManager on the VM pop, ecx for g_pAppManager on the GUI lookup), and evaluating ShowExperienceGain(nAmount) pushes nAmount before calling GetExperienceDisplay().
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CExperienceDisplay {
public:
    void ShowExperienceGain(int nAmount);
};

class CGuiManager {
public:
    CExperienceDisplay* GetExperienceDisplay();
};

class CAppManager {
public:
    unsigned char m_pad0000[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGiveExperience(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGiveExperience(int nCommandId, int nParameters) {
    int nAmount;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nAmount)) {
        return -100;
    }
    if (nAmount >= 0) {
        CGuiManager* pGui = g_pAppManager->m_pGuiManager;
        pGui->GetExperienceDisplay()->ShowExperienceGain(nAmount);
    }
    return 0;
}
