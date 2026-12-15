// Function: je_game_004977c0
// Address:  0x004977c0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:59:56.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004977c0
/*
 * Notes:
 * NWScript virtual machine command handler that deducts silver (currency) from the active player creature (`CNWVirtualMachineCommands::ExecuteCommandTakeSilverFromPlayer`, VA `0x004977c0`, 77 bytes).
 * 
 * Parameters & Layout:
 * - `__thiscall` (`this` = `CNWVirtualMachineCommands*` in `ECX`, unused; 2 stack arguments `int nCommandId` and `int nParameters`, `ret 0x8`).
 * - Global `g_pAppManager` (`0x76c924`): `CAppManager*` singleton.
 *   - Offset `+0x9c`: `CVirtualMachine* m_pVirtualMachine` (accessed via inline getter `GetVirtualMachine()`).
 *   - Offset `+0xa0`: `CServerExoApp* m_pServerExoApp` (accessed via inline getter `GetServerExoApp()`).
 * 
 * Algorithm & Side Effects:
 * 1. Pops one integer argument `nAmount` from the NWScript VM stack via `CVirtualMachine::StackPopInteger(&nAmount)` (`0x6948f0`).
 * 2. If the stack pop fails, returns `-100` (`0xffffff9c`, `VM_ERROR_STACK_UNDERFLOW`).
 * 3. If `nAmount > 0`:
 *    - Queries `CServerExoApp::GetPlayerCreature()` (`0x424700`) to obtain the current player `CNWSCreature*`.
 *    - If non-null, calls `CNWSCreature::RemoveSilver(nAmount)` (`0x4e68c0`), which subtracts `nAmount` from the creature's silver count at `+0x960` and updates it via `0x4e6650`.
 * 4. Returns `0` (`VM_ERROR_NONE`).
 * 
 * Edge Cases & Codegen:
 * - Non-positive amounts (`nAmount <= 0`) and missing player objects are ignored silently, returning `0`.
 * - Accessing `m_pVirtualMachine` and `m_pServerExoApp` through inline `CAppManager` getters causes MSVC 7.1 `/O2` to load `g_pAppManager` into `EAX` (`mov eax, ds:<addr>`) before dereferencing into `ECX`, matching the binary's exact scratch-register phase (`EAX` -> `ECX`, `EDX` for `&nAmount`).
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CNWSCreature {
public:
    void RemoveSilver(int nAmount);
};

class CServerExoApp {
public:
    CNWSCreature* GetPlayerCreature();
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandTakeSilverFromPlayer(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandTakeSilverFromPlayer(int nCommandId, int nParameters) {
    int nAmount;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nAmount)) {
        return -100;
    }

    if (nAmount > 0) {
        CNWSCreature* pPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreature();
        if (pPlayer) {
            pPlayer->RemoveSilver(nAmount);
        }
    }

    return 0;
}
