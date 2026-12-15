// Function: je_game_004826c0
// Address:  0x004826c0 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:34:30.710Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004826c0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetPanelState (BioWare_GameLogic.cpp, VA 0x004826C0, 89 bytes, __thiscall ret 8) is an NWScript VM command handler that queries GUI panel 0x27 and pushes a boolean integer result onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CNWVirtualMachineCommands instance (unused).
 * - `nCommandId`, `nParameters` ([esp+8], [esp+0xC]): standard NWScript VM handler parameters (unused).
 * - Global `g_pAppManager` (0x0076C924): CVirtualMachine pointer at +0x9C, CGuiManager pointer at +0xB4.
 * - `CGuiPanel::m_nState` at +0x1908.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `pVM` (+0x9C) and `pGui` (+0xB4) from `g_pAppManager` and checks `pGui->GetPanel(0x27)` (0x0055D9F0).
 * 2. If panel 0x27 exists, re-fetches it via `g_pAppManager->m_pGuiManager->GetPanel(0x27)` and evaluates `nResult = (m_nState != 1)`; otherwise sets `nResult = 0`.
 * 3. Pushes `nResult` via `CVirtualMachine::StackPushInteger` (0x00694940) and returns `0` on success or `-99` (0xFFFFFF9D, VM stack overflow error) on failure.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2: caching `pGui` produces `mov eax, [eax+0xb4]; push 0x27; mov ecx, eax`, an `if/else` assignment to `nResult` keeps only `esi` saved and emits `xor eax, eax; push eax` on the null path, and `StackPushInteger(...) ? 0 : -99` compiles to branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

#include "je_common.h"

struct CGuiPanel {
    uint8_t m_pad[0x1908];
    int32_t m_nState;
};

struct CGuiManager {
    CGuiPanel* GetPanel(int32_t nPanelId);
};

struct CVirtualMachine {
    int32_t StackPushInteger(int32_t nValue);
};

struct CAppManager {
    uint8_t m_pad0[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    uint8_t m_pad1[0x14];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int32_t ExecuteCommandGetPanelState(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetPanelState(int32_t nCommandId, int32_t nParameters) {
    CAppManager* pApp = g_pAppManager;
    CVirtualMachine* pVM = pApp->m_pVirtualMachine;
    CGuiManager* pGui = pApp->m_pGuiManager;
    int32_t nResult;
    if (pGui->GetPanel(0x27) != 0) {
        nResult = (g_pAppManager->m_pGuiManager->GetPanel(0x27)->m_nState != 1);
    } else {
        nResult = 0;
    }
    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
