// Function: je_game_004993c0
// Address:  0x004993c0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:36:22.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004993c0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetActiveEntityState (BioWare_GameLogic.cpp, 0x004993c0) is an NWScript virtual machine command handler that queries a 32-bit state field from the currently active game entity (if any) and pushes it onto the script stack.
 * 
 * Parameters & Key Fields (this in ECX, 2 unused stack args, ret 0x8):
 * - nCommandId (int, [esp+0x4]): NWScript command identifier from the VM dispatcher.
 * - nParameters (int, [esp+0x8]): parameter count from the VM dispatcher.
 * - g_pAppManager (0x0076c924): global CGameAppManager* singleton.
 *   - +0x9C (CVirtualMachine* m_pVirtualMachine): active NWScript virtual machine.
 *   - +0xA0 (CGameWorld* m_pGameWorld): game world/entity manager (+0x1EC uint32_t m_nActiveCount).
 * - CGameEntity (+0x210 int m_nStateValue): integer state returned by GetActiveEntity (0x004248e0).
 * 
 * Algorithm & Side Effects:
 * Defaults nValue to 0. If m_pGameWorld->m_nActiveCount > 0 (unsigned), calls GetActiveEntity() and reads field +0x210. Calls StackPushInteger (0x00694940) with nValue and returns 0 on success or -99 (0xFFFFFF9D, VM stack overflow) on failure.
 * 
 * Codegen Notes:
 * Caching CVirtualMachine* pVM in a local while accessing m_pGameWorld directly makes MSVC 7.1 (/O2) load g_pAppManager into ECX, save +0x9C in ESI, and fold the return ternary into branchless neg/sbb/and 0x63/add -99.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CGameEntity {
public:
    unsigned char m_pad00[0x210];
    int m_nStateValue;
};

class CGameWorld {
public:
    unsigned char m_pad00[0x1EC];
    uint32_t m_nActiveCount;

    CGameEntity* GetActiveEntity();
};

class CGameAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorld* m_pGameWorld;
};

extern CGameAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetActiveEntityState(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetActiveEntityState(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nValue = 0;
    if (g_pAppManager->m_pGameWorld->m_nActiveCount > 0) {
        nValue = g_pAppManager->m_pGameWorld->GetActiveEntity()->m_nStateValue;
    }
    if (!pVM->StackPushInteger(nValue)) {
        return -99;
    }
    return 0;
}
