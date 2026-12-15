// Function: je_game_00484800
// Address:  0x00484800 (218 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:26:19.402Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484800
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetPostProcess (0x00484800, 218 bytes, BioWare_GameLogic.cpp) is an NWScript VM command handler (__thiscall, ret 0x8) that pops two integer parameters from the script VM stack to toggle screen post-processing and its secondary filter state.
 * 
 * Key globals & struct offsets:
 * - g_pAppManager (0x76c924): global application manager singleton.
 * - CAppManager+0x9c (CVirtualMachine* m_pVirtualMachine): active script VM instance.
 * - CAppManager+0xec30 (int32_t m_bPostProcessEnabled): master post-process flag read by UpdatePostProcessState (0x00409300).
 * 
 * Algorithm & side effects:
 * Pops nEnable and nEnableFilter via CVirtualMachine::StackPopInteger (0x006948f0); returns VM error -100 (0xffffff9c) if either pop fails. When nEnable is non-zero, calls AurEnablePostProcessFilter (0x005d4b20) if nEnableFilter != 0 or AurDisablePostProcessFilter (0x005d4b30) otherwise, and sets m_bPostProcessEnabled = 1. When nEnable == 0, disables the filter and clears m_bPostProcessEnabled = 0. Finally invokes CAppManager::UpdatePostProcessState() and returns 0.
 * 
 * Compiler codegen:
 * Keeping a single m_bPostProcessEnabled = 1 store after the inner if/else and a shared UpdatePostProcessState()/return 0 tail lets MSVC 7.1 (/O2) assign eax to the = 1 store and ecx to the = 0 store before tail-duplicating the epilogue into all three branches.
 */

#include "je_common.h"

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pOut);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    uint8_t m_padA0[0xec30 - 0xa0];
    int32_t m_bPostProcessEnabled;

    void UpdatePostProcessState();
};

extern CAppManager* g_pAppManager;

extern "C" {
    void AurEnablePostProcessFilter();
    void AurDisablePostProcessFilter();
}

struct CVirtualMachineCommands {
    int32_t ExecuteCommandSetPostProcess(int32_t nCommandId, int32_t nNumParams);
};

int32_t CVirtualMachineCommands::ExecuteCommandSetPostProcess(int32_t nCommandId, int32_t nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nEnable = 0;
    int32_t nEnableFilter = 0;
    if (pVM->StackPopInteger(&nEnable)) {
        if (pVM->StackPopInteger(&nEnableFilter)) {
            if (nEnable) {
                if (nEnableFilter) {
                    AurEnablePostProcessFilter();
                } else {
                    AurDisablePostProcessFilter();
                }
                g_pAppManager->m_bPostProcessEnabled = 1;
            } else {
                AurDisablePostProcessFilter();
                g_pAppManager->m_bPostProcessEnabled = 0;
            }
            g_pAppManager->UpdatePostProcessState();
            return 0;
        }
    }
    return -100;
}
