// Function: je_game_0047f2b0
// Address:  0x0047f2b0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:45:32.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f2b0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetScriptStateValue (55 bytes, __thiscall, 2 stack parameters, ret 0x8, 4-byte local frame via push ecx) is an NWScript virtual machine command handler in the BioWare game logic subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `CNWVirtualMachineCommands*` (unused in body).
 * - `nCommandId` ([esp+0x4]), `nParameters` ([esp+0x8]): standard NWScript command dispatch arguments (unused in body).
 * - `g_pAppManager`: global pointer to `CAppManager` with `CVirtualMachine* m_pVirtualMachine` at offset +0x9C (accessed via inline `GetVirtualMachine()`).
 * - `g_pServerExoApp`: global pointer to `CServerExoApp` with `int32_t m_nScriptStateValue` at offset +0x30C (updated via inline `SetScriptStateValue(int32_t)`).
 * 
 * Algorithm and side effects:
 * 1. Pops one 32-bit integer argument from the script VM stack via `g_pAppManager->GetVirtualMachine()->StackPopInteger(&nValue)`.
 * 2. If the stack pop fails (returns 0), immediately returns `-100` (`0xFFFFFF9C`, the Aurora VM stack-underflow error code).
 * 3. Otherwise stores `nValue` into `g_pServerExoApp->m_nScriptStateValue` (+0x30C) and returns `0` (success).
 * 
 * Edge cases and codegen notes:
 * - Assumes `g_pAppManager`, `m_pVirtualMachine`, and `g_pServerExoApp` are non-null during script execution.
 * - Under MSVC 7.1 `/O2`, using the inline `GetVirtualMachine()` getter and `SetScriptStateValue()` setter reproduces the exact scratch register phase (`mov eax, g_pAppManager; mov ecx, [eax+0x9c]; lea edx, [esp]; push edx` and `mov eax, [esp]; mov ecx, g_pServerExoApp; mov [ecx+0x30c], eax`).
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pOutValue);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() {
        return m_pVirtualMachine;
    }
};

class CServerExoApp {
public:
    uint8_t m_pad000[0x30C];
    int32_t m_nScriptStateValue;

    void SetScriptStateValue(int32_t nValue) {
        m_nScriptStateValue = nValue;
    }
};

extern CAppManager* g_pAppManager;
extern CServerExoApp* g_pServerExoApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetScriptStateValue(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSetScriptStateValue(int32_t nCommandId, int32_t nParameters) {
    int32_t nValue;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nValue)) {
        return -100;
    }
    g_pServerExoApp->SetScriptStateValue(nValue);
    return 0;
}
