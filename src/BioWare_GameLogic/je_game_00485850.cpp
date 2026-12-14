// Function: je_game_00485850
// Address:  0x00485850 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:50:36.527Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485850
/*
 * Notes:
 * Role & Subsystem:
 * CNWVirtualMachineCommands::ExecuteCommandGetActiveValue (BioWare_GameLogic.cpp) is a BioWare NWScript virtual-machine command handler that reads an integer state field from the active game-logic context and pushes it onto the script VM stack.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with two unused 32-bit stack arguments (nCommandId, nParameters; callee-cleaned via ret 0x8) matching the standard VM command dispatcher signature. Key globals and offsets:
 * - g_pAppManager (0x0076C924): global application manager singleton.
 * - +0x9C (CVirtualMachine* m_pVirtualMachine): active NWScript virtual machine instance.
 * - +0xA0 (CGameLogicContext* m_pGameContext): active game-logic state container.
 * - +0x1C0 (int32_t m_nActiveValue): 32-bit integer value pushed to the VM stack.
 * 
 * Algorithm & Side Effects:
 * Fetches m_pVirtualMachine and m_pGameContext->m_nActiveValue from g_pAppManager, then invokes CVirtualMachine::StackPushInteger (0x00694940). Mutates the VM stack on success and returns 0; if the push fails (returns 0), returns VM error code -99 (0xFFFFFF9D, stack overflow).
 * 
 * Edge Cases & Invariants:
 * Assumes g_pAppManager, m_pVirtualMachine, and m_pGameContext are non-null during script execution.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, caching pVM and nValue in locals reproduces the exact load sequence (+0x9C into ECX, then +0xA0 and +0x1C0 into EAX) and branchless return idiom (neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xFFFFFF9D) mapping non-zero to 0 and zero to -99 in 42 bytes.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPushInteger(int32_t nValue);
};

class CGameLogicContext {
public:
    unsigned char m_pad00[0x1C0];
    int32_t m_nActiveValue;
};

class CAuroraAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameLogicContext* m_pGameContext;
};

extern CAuroraAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetActiveValue(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetActiveValue(int32_t nCommandId, int32_t nParameters) {
    (void)nCommandId;
    (void)nParameters;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nValue = g_pAppManager->m_pGameContext->m_nActiveValue;
    if (!pVM->StackPushInteger(nValue)) {
        return -99;
    }
    return 0;
}
