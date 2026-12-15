// Function: je_game_00492b30
// Address:  0x00492b30 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:56:27.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492b30
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandAreaSetting(int nCommandId, int nParameters) is an NWScript virtual machine command handler in BioWare_GameLogic.cpp (VA 0x00492b30, 71 B). It pops a single integer parameter from the script VM stack and applies it to the currently active area if one is loaded.
 * 
 * Parameters & Key Offsets:
 * - nCommandId (stack arg +0x4) and nParameters (stack arg +0x8, ret 0x8): standard NWScript command dispatch parameters (unused in this handler).
 * - g_pAppManager (0x0076c924) +0x9C: CVirtualMachine* m_pVirtualMachine, providing StackPopInteger(int*) at 0x006948f0.
 * - g_pAppManager (0x0076c924) +0xA0: CGameModule* m_pModule, providing GetCurrentArea() at 0x004246d0.
 * - CGameArea::ApplyScriptSetting(int) at 0x004ae5a0.
 * 
 * Behavior & Edge Cases:
 * 1. Pops an integer into local nValue via m_pVirtualMachine->StackPopInteger(&nValue). If the pop fails, returns -100 (0xFFFFFF9C, VM stack underflow error).
 * 2. Retrieves the active area via m_pModule->GetCurrentArea(). If non-NULL, calls pArea->ApplyScriptSetting(nValue).
 * 3. Returns 0 (success).
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /Oy) allocates nValue with `push ecx` (popped via `pop ecx; ret 0x8`). Binding local pointers `pVM` and `pMod` aligns the scratch register phase so `g_pAppManager` loads into EAX (5-byte `A1` encoding) and `&nValue` into EDX.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CGameArea {
public:
    void ApplyScriptSetting(int nValue);
};

class CGameModule {
public:
    CGameArea* GetCurrentArea();
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CGameModule* m_pModule;             // +0xA0
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandAreaSetting(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandAreaSetting(int nCommandId, int nParameters) {
    int nValue;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    CGameModule* pMod = g_pAppManager->m_pModule;
    CGameArea* pArea = pMod->GetCurrentArea();
    if (pArea != 0) {
        pArea->ApplyScriptSetting(nValue);
    }
    return 0;
}
