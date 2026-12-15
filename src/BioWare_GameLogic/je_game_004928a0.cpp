// Function: je_game_004928a0
// Address:  0x004928a0 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:22:16.420Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004928a0
/*
 * Notes:
 * Subsystem: NWScript Virtual Machine command handlers / BioWare Game Logic (BioWare_GameLogic.cpp, CNWVirtualMachineCommands).
 * 
 * Role: CNWVirtualMachineCommands::ExecuteCommandSetClientConfigValue implements a script VM command that pops a single integer parameter from the NWScript stack and writes it into the client application's internal configuration/state field at CClientExoAppInternal+0x2f8.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands* command implementer instance.
 * - nCommandId (int, [esp+4]) & nParameters (int, [esp+8]): Standard VM command dispatch arguments (unused; callee cleans 8 bytes via ret 0x8).
 * - g_pClientExoApp: Global client application pointer; +0x9c holds CVirtualMachine* m_pVirtualMachine, and +0xa0 holds CClientExoAppInternal* m_pInternal.
 * - CClientExoAppInternal+0x2f8: int m_nScriptConfigValue updated by this script command.
 * 
 * Algorithm & Side Effects:
 * 1. Calls g_pClientExoApp->GetVirtualMachine()->StackPopInteger(&nValue) (0x006948f0) to pop an integer from the VM operand stack.
 * 2. If StackPopInteger returns 0 (stack underflow / type error), returns -100 (0xffffff9c, standard NWScript VM stack underflow error code) without modifying client state.
 * 3. Otherwise stores nValue into g_pClientExoApp->GetInternal()->m_nScriptConfigValue (+0x2f8) and returns 0 (VM_SUCCESS).
 * 
 * Edge Cases & Codegen:
 * Assumes g_pClientExoApp, m_pVirtualMachine, and m_pInternal are non-null. Using inline getters GetVirtualMachine() and GetInternal() (or local pointer temporaries) aligns MSVC 7.1 (/O2 /Oy) scratch-register allocation to eax/ecx/edx across both blocks, matching all 18 instructions with a 4-byte stack slot (push ecx / pop ecx) for nValue.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopInteger(int* pnValue);
};

struct CClientExoAppInternal {
    unsigned char m_pad0[0x2f8];
    int m_nScriptConfigValue;
    void SetScriptConfigValue(int nVal) { m_nScriptConfigValue = nVal; }
};

struct CClientExoApp {
    unsigned char m_pad0[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoAppInternal* m_pInternal;
    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CClientExoAppInternal* GetInternal() { return m_pInternal; }
};

extern CClientExoApp* g_pClientExoApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandSetClientConfigValue(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetClientConfigValue(int nCommandId, int nParameters) {
    int nValue;
    if (!g_pClientExoApp->GetVirtualMachine()->StackPopInteger(&nValue)) {
        return -100;
    }
    g_pClientExoApp->GetInternal()->SetScriptConfigValue(nValue);
    return 0;
}
