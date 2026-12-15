// Function: je_game_0049ba20
// Address:  0x0049ba20 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:10:30.631Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049ba20
/*
 * Notes:
 * NWScript virtual machine command handler (`CVirtualMachineCommands::ExecuteCommandSetScriptStateValue`) that pops a single 32-bit integer parameter from the script VM stack and writes it to a state field on the internal server application object.
 * 
 * Signature & ABI (`__thiscall`, callee cleans 8 bytes via `ret 0x8`):
 * - `nCommandId` (`[esp+0x8]`): NWScript command opcode (unused).
 * - `nParameters` (`[esp+0xc]`): argument count passed by the VM dispatcher (unused).
 * - Returns `int32_t`: `0` on success, or `-100` (`0xffffff9c`, VM stack underflow error) if popping the integer fails.
 * 
 * Struct offsets & algorithm:
 * - Loads global application manager pointer `g_pAppManager` (`0x0076c924`).
 * - Fetches `m_pVirtualMachine` at `+0x9c` and invokes `CVirtualMachine::StackPopInteger(&nValue)` (`0x006948f0`) with a zero-initialized local `int32_t nValue`.
 * - If `StackPopInteger` returns `0`, immediately returns `-100` without modifying game state.
 * - Otherwise reloads `g_pAppManager`, fetches `m_pServerExoApp` at `+0xa0`, and stores `nValue` into `+0x318` (`m_nScriptStateValue`), then returns `0`.
 * 
 * Codegen note: binding `pVM` and `pApp` to local pointers before dereferencing aligns MSVC 7.1's scratch register round-robin (`eax` for `g_pAppManager`, `edx` for `&nValue`/`nValue`, `ecx` for the target object pointer) across both halves of the function.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pValue);
};

class CServerExoAppInternal {
public:
    uint8_t m_pad000[0x318];
    int32_t m_nScriptStateValue;
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoAppInternal* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetScriptStateValue(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandSetScriptStateValue(int32_t nCommandId, int32_t nParameters) {
    int32_t nValue = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    CServerExoAppInternal* pApp = g_pAppManager->m_pServerExoApp;
    pApp->m_nScriptStateValue = nValue;
    return 0;
}
