// Function: je_game_00481430
// Address:  0x00481430 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:47:28.787Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481430
/*
 * Notes:
 * Role & Subsystem:
 * `CNWVirtualMachineCommands::ExecuteCommandPushGlobalInt` (VA 0x00481430, 36 bytes) in `BioWare_GameLogic.cpp`. NWScript virtual machine command handler that pushes a global 32-bit integer value (`0x0076c58c`) onto the BioWare Aurora `CVirtualMachine` execution stack and translates the push success boolean into a standard VM command status code (`0` for success, `-99` for stack overflow).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CNWVirtualMachineCommands*`): Command dispatcher instance (unused directly; VM accessed via global singleton).
 * - `nCommandId` (`[esp+0x4]`, `int32_t`), `nNumParams` (`[esp+0x8]`, `int32_t`): Standard NWScript command handler arguments, cleaned on return (`ret 0x8`).
 * - `g_pAppManager` (`0x0076c924`): Global engine application manager pointer; offset `+0x9c` holds `CVirtualMachine* m_pVirtualMachine`.
 * - `g_nScriptGlobalValue` (`0x0076c58c`): Global 32-bit integer pushed onto the VM stack via `CVirtualMachine::StackPushInteger` (`0x00694940`).
 * 
 * Algorithm & Side Effects:
 * - Fetches `CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine` and calls `pVM->StackPushInteger(g_nScriptGlobalValue)`.
 * - Returns `0` (`VM_ERROR_NONE`) if the push succeeds (non-zero return), or `-99` (`0xFFFFFF9D`, `VM_ERROR_STACK_OVERFLOW`) if the push fails.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 8 bytes).
 * - Binding `pVM` before reading `g_nScriptGlobalValue` schedules `mov eax, g_pAppManager` before `mov edx, g_nScriptGlobalValue`, while the ternary `? 0 : -99` compiles branchlessly via `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPushInteger(int32_t nValue);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;
extern int32_t g_nScriptGlobalValue;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandPushGlobalInt(int32_t nCommandId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandPushGlobalInt(int32_t nCommandId, int32_t nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    return pVM->StackPushInteger(g_nScriptGlobalValue) ? 0 : -99;
}
