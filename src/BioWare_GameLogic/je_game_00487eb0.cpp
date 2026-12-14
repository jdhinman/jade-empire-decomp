// Function: je_game_00487eb0
// Address:  0x00487eb0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:47:45.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487eb0
/*
 * Notes:
 * Role & Subsystem:
 * `CNWVirtualMachineCommands::ExecuteCommandPushGlobalFlag` (VA 0x00487eb0, 36 bytes) in `BioWare_GameLogic.cpp`. NWScript virtual machine command handler (sibling to `0x00481430`) that pushes a global 32-bit integer/flag (`0x0076c8f4`) onto the BioWare Aurora `CVirtualMachine` execution stack and returns the standard VM status code (`0` on success, `-99` on stack overflow).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CNWVirtualMachineCommands*`): Command dispatcher instance.
 * - `nCommandId` (`[esp+0x4]`, `int32_t`), `nNumParams` (`[esp+0x8]`, `int32_t`): Standard NWScript command handler arguments, cleaned on return (`ret 0x8`).
 * - `g_pAppManager` (`0x0076c924`): Global engine application manager pointer; offset `+0x9c` holds `CVirtualMachine* m_pVirtualMachine`.
 * - `g_nScriptGlobalFlag` (`0x0076c8f4`): Global 32-bit integer/flag pushed onto the VM stack via `CVirtualMachine::StackPushInteger` (`0x00694940`).
 * 
 * Algorithm & Side Effects:
 * - Reads `CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine` and invokes `pVM->StackPushInteger(g_nScriptGlobalFlag)`.
 * - Returns `0` (`VM_ERROR_NONE`) if `StackPushInteger` succeeds, or `-99` (`0xFFFFFF9D`, `VM_ERROR_STACK_OVERFLOW`) if it fails.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 8 bytes).
 * - Binding `pVM` prior to reading `g_nScriptGlobalFlag` guarantees `g_pAppManager` loads into `eax` before `g_nScriptGlobalFlag` loads into `edx`, and the ternary `? 0 : -99` emits the exact branchless `neg/sbb/and/add` sequence.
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
extern int32_t g_nScriptGlobalFlag;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandPushGlobalFlag(int32_t nCommandId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandPushGlobalFlag(int32_t nCommandId, int32_t nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    return pVM->StackPushInteger(g_nScriptGlobalFlag) ? 0 : -99;
}
