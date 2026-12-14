// Function: je_game_00483bb0
// Address:  0x00483bb0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:36:11.420Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483bb0
/*
 * Notes:
 * Role & Subsystem:
 * NWScript virtual machine command handler (`CNWSVirtualMachineCommands::ExecuteCommandGetActiveState`) in the BioWare Aurora game logic layer (`BioWare_GameLogic.cpp`). Queries a boolean application-level state flag from the global application manager and pushes the normalized integer result onto the script VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): `CNWSVirtualMachineCommands` instance (unused by this handler).
 * - nCommandId (int, [esp+4]) and nParameters (int, [esp+8]): standard BioWare NWScript command dispatcher arguments (unused here; cleaned via `ret 8`).
 * - Global `g_pAppManager` (0x0076C924): `CClientExoApp*` singleton; offset `+0x9C` holds `CVirtualMachine* m_pVirtualMachine`.
 * 
 * Algorithm & Side Effects:
 * Loads `g_pAppManager`, caches `m_pVirtualMachine` in `esi`, and calls `CClientExoApp::IsActiveStateEnabled()` (0x004092A0). Converts the return value to a canonical 0 or 1 integer, then pushes it onto the NWScript VM stack via `CVirtualMachine::StackPushInteger(int)` (0x00694940). Returns `0` (command success) if the push succeeded, or `-99` (NWScript VM stack-push error code) if it failed.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) compiles both boolean-to-integer conversions branchlessly: `neg eax; sbb eax, eax; neg eax` normalizes the query result to 0/1, and `neg eax; sbb eax, eax; and eax, 0x63; add eax, -99` maps non-zero to 0 and zero to -99 without branches.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;

    int IsActiveStateEnabled();
};

extern CClientExoApp* g_pAppManager;

class CNWSVirtualMachineCommands {
public:
    int ExecuteCommandGetActiveState(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetActiveState(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;
    CClientExoApp* pApp = g_pAppManager;
    CVirtualMachine* pVM = pApp->m_pVirtualMachine;
    int bEnabled = pApp->IsActiveStateEnabled() ? 1 : 0;
    return pVM->StackPushInteger(bEnabled) ? 0 : -99;
}
