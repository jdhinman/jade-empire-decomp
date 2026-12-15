// Function: je_game_0047f160
// Address:  0x0047f160 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:30:20.902Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f160
/*
 * Notes:
 * NWScript virtual machine command handler that pops a single 32-bit integer argument from the script stack and forwards it to a runtime subsystem manager (`CVirtualMachineCmdImplementer::ExecuteCommandDispatchInt`, `BioWare_GameLogic.cpp`, VA 0x0047f160, 69 bytes, __thiscall returning VM status code).
 * 
 * Parameters & layout:
 * - `this` (ECX): Command implementer instance (unused in body).
 * - `nCommandId` ([esp+4]), `nParameters` ([esp+8]): Standard NWScript command handler arguments (unused, cleaned via `ret 8`).
 * - `g_pAppManager` (global at 0x0076c924): Application manager storing `CVirtualMachine* m_pVirtualMachine` at +0x9c and `CSubsystemManager* m_pSubsystemManager` at +0xac.
 * 
 * Algorithm & edge cases:
 * - Fetches `pVM = g_pAppManager->m_pVirtualMachine` and zero-initializes local `int nValue = 0`.
 * - Calls `pVM->StackPopInteger(&nValue)` (VA 0x006948f0). On stack underflow or type mismatch (returns 0), returns `-100` (`0xffffff9c`, `VM_ERROR_STACK_UNDERFLOW`).
 * - On success, forwards `nValue` to `g_pAppManager->m_pSubsystemManager->HandleIntCommand(nValue)` (VA 0x00435260) and returns `0` (success).
 * 
 * Codegen details:
 * - Caching `CVirtualMachine* pVM` before declaring `int nValue = 0` aligns MSVC 7.1 `/O2` scratch register allocation (`eax` for `g_pAppManager`, `edx` for `&nValue`, `eax`/`ecx` on the second call) and places `mov DWORD PTR [esp+4], 0` immediately after `push edx`.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CSubsystemManager {
public:
    void HandleIntCommand(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0xc];
    CSubsystemManager* m_pSubsystemManager;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandDispatchInt(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandDispatchInt(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nValue = 0;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    g_pAppManager->m_pSubsystemManager->HandleIntCommand(nValue);
    return 0;
}
