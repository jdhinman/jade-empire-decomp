// Function: je_game_00481ba0
// Address:  0x00481ba0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:17:39.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481ba0
/*
 * Notes:
 * CSWVirtualMachineCommands::ExecuteCommandGetServerState (VA 0x00481ba0, 32 bytes, BioWare_GameLogic.cpp) is a __thiscall scripting VM command handler registered in BioWare's NWScript command dispatch table. It queries the integer state field at offset +0x00 of the global server application instance (`g_pServerExoApp` at `0x0076c924`) and pushes it onto the virtual machine's value stack.
 * 
 * Parameters & Layout:
 * - Implicit `this` pointer in ECX (`CSWVirtualMachineCommands*`, unused in body).
 * - `int nCommandId` (`[esp+0x4]`): NWScript command ID.
 * - `int nParameters` (`[esp+0x8]`): parameter count passed by the script VM.
 * - `g_pServerExoApp` (`ds:0x0076c924`): global pointer with `int m_nServerState` at `+0x00` and `CVirtualMachine* m_pVirtualMachine` at `+0x9C`.
 * - Returns `0` (`VM_ERROR_NONE`) if `CVirtualMachine::StackPushInteger` (VA `0x00694940`) succeeds, or `-99` (`VM_ERROR_STACK_OVERFLOW`) if it fails.
 * 
 * Codegen Notes:
 * Caching `CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine` before calling `pVM->StackPushInteger(g_pServerExoApp->m_nServerState)` causes MSVC 7.1 to load `ecx = [eax+0x9c]` prior to `eax = [eax]; push eax`. The return expression compiles branchlessly via `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d; ret 0x8`.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CServerExoApp {
public:
    int m_nServerState;
    unsigned char m_pad04[0x98];
    CVirtualMachine* m_pVirtualMachine;
};

extern CServerExoApp* g_pServerExoApp;

class CSWVirtualMachineCommands {
public:
    int ExecuteCommandGetServerState(int nCommandId, int nParameters);
};

int CSWVirtualMachineCommands::ExecuteCommandGetServerState(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;
    if (!pVM->StackPushInteger(g_pServerExoApp->m_nServerState)) {
        return -99;
    }
    return 0;
}
