// Function: je_game_0048a3e0
// Address:  0x0048a3e0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:14:30.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a3e0
/*
 * Notes:
 * Subsystem & Role:
 * `CNWVirtualMachineCommands::ExecuteCommandGetPlayerAttribute` (`BioWare_GameLogic.cpp`, VA `0x0048a3e0`, 51 bytes) is an NWScript virtual machine command handler that reads an integer attribute field from the active player creature and pushes it onto the script VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, unused): `CNWVirtualMachineCommands*` dispatcher instance.
 * - `int nCommandId` (`[esp+0x4]`, unused) and `int nParameters` (`[esp+0x8]`, unused): standard Aurora script command handler arguments (`ret 0x8`).
 * - Global `g_pAppManager` (`0x0076c924`): `CAppManager*` containing:
 *   - `+0x9C`: `CVirtualMachine* m_pVirtualMachine` — script VM providing `StackPushInteger(int)` (`0x00694940`).
 *   - `+0xA0`: `CServerExoApp* m_pServerExoApp` — server app providing `GetPlayerCreature()` (`0x00424700`).
 * - `CNWSCreature` returned by `GetPlayerCreature()`:
 *   - `+0x808`: `int m_nPlayerAttribute` — 32-bit integer value pushed onto the VM stack.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `g_pAppManager->m_pVirtualMachine` in a local pointer, then queries `g_pAppManager->m_pServerExoApp->GetPlayerCreature()`.
 * 2. Pushes `pPlayer->m_nPlayerAttribute` onto the VM stack via `StackPushInteger`.
 * 3. Returns `0` (`VM_NO_ERROR`) if the push succeeds, or `-99` (`0xFFFFFF9D`, stack-push failure) if it returns `0`.
 * 
 * Compiler Codegen:
 * Loading `pVM` before calling `GetPlayerCreature()` forces MSVC 7.1 (`/O2`) to preserve `pVM` in `esi` across the call, while `if (!...) return -99; return 0;` lowers branchlessly to `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

#include "je_common.h"

class CNWSCreature {
public:
    uint8_t m_pad00[0x808];
    int m_nPlayerAttribute; // +0x808
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CServerExoApp {
public:
    CNWSCreature* GetPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CServerExoApp* m_pServerExoApp;     // +0xA0
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetPlayerAttribute(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetPlayerAttribute(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CNWSCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayerCreature();
    if (!pVM->StackPushInteger(pPlayer->m_nPlayerAttribute)) {
        return -99;
    }
    return 0;
}
