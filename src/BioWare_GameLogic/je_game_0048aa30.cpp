// Function: je_game_0048aa30
// Address:  0x0048aa30 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:15:15.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048aa30
/*
 * Notes:
 * CServerVirtualMachineCommands::ExecuteCommandApplyValue is an NWScript virtual machine command handler in BioWare_GameLogic.cpp that pops a single integer argument from the script stack and forwards it to a global engine subsystem.
 * 
 * Signature & Layout:
 * - Calling convention: __thiscall (`this` in ECX, 2 unused stack parameters `int nCommandId, int nParameters`, returns `int` VM status code in EAX, callee cleans 8 bytes via `ret 0x8`).
 * - `CExoApp`: global application singleton (`g_pExoApp`) holding the script VM pointer `m_pVirtualMachine` at offset `+0x9C`, accessed through the inline getter `GetVirtualMachine()`.
 * - `g_pScriptTargetSystem`: global engine subsystem singleton receiving the popped integer along with two zero default arguments.
 * 
 * Algorithm & Side Effects:
 * 1. Reserves a 4-byte stack slot (`push ecx`) for the local `int nValue`.
 * 2. Calls `g_pExoApp->GetVirtualMachine()->StackPopInteger(&nValue)`. If the pop fails (`eax == 0`), immediately returns `-100` (`0xFFFFFF9C`, the standard Aurora VM stack-underflow error code).
 * 3. On success, loads `nValue` from `[esp]`, calls `g_pScriptTargetSystem->ApplyScriptValue(nValue, 0, 0)`, and returns `0` (VM execution success).
 * 
 * Edge Cases & Codegen:
 * - Assumes `g_pExoApp`, `m_pVirtualMachine`, and `g_pScriptTargetSystem` are initialized.
 * - Routing `m_pVirtualMachine` through the inline `GetVirtualMachine()` accessor shifts MSVC 7.1 `/O2` scratch-register coloring so `g_pExoApp` loads into `eax`, `lea edx, [esp]` supplies the out-pointer, and `nValue` reloads into `eax` before the subsystem call.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopInteger(int* pOutValue);
};

struct CExoApp {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() {
        return m_pVirtualMachine;
    }
};

struct CScriptTargetSystem {
    void ApplyScriptValue(int nValue, int nParam1, int nParam2);
};

extern CExoApp* g_pExoApp;
extern CScriptTargetSystem* g_pScriptTargetSystem;

struct CServerVirtualMachineCommands {
    int ExecuteCommandApplyValue(int nCommandId, int nParameters);
};

int CServerVirtualMachineCommands::ExecuteCommandApplyValue(int nCommandId, int nParameters) {
    int nValue;
    if (!g_pExoApp->GetVirtualMachine()->StackPopInteger(&nValue)) {
        return -100;
    }
    g_pScriptTargetSystem->ApplyScriptValue(nValue, 0, 0);
    return 0;
}
