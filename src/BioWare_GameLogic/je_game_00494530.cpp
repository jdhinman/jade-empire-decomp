// Function: je_game_00494530
// Address:  0x00494530 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:11:15.613Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494530
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetPlayerStat(int nCommandId, int nNumParameters) is an NWScript virtual machine command handler that pops an integer argument from the VM stack and stores it into the active player creature's stats structure.
 * 
 * Parameters and object layout (this in ECX, __thiscall, 2 stack arguments, ret 0x8):
 * - nCommandId (int, [esp + 0x4]): NWScript engine command index (unused by this handler).
 * - nNumParameters (int, [esp + 0x8]): parameter count passed by the VM dispatcher (unused).
 * - Global g_pAppManager (CAppManager*): singleton holding m_pVirtualMachine at +0x9c and m_pServerExoApp at +0xa0.
 * - CSWSCreature: player creature object whose m_pStats pointer is at +0x117c; the target integer stat field resides at [m_pStats + 0x58].
 * 
 * Algorithm and side effects:
 * 1. Retrieves g_pAppManager->m_pVirtualMachine and initializes local int nValue = 0.
 * 2. Calls pVM->StackPopInteger(&nValue). If the pop fails (returns 0), returns -100 (0xffffff9c, VM stack underflow error).
 * 3. Queries g_pAppManager->m_pServerExoApp->GetActivePlayerCreature().
 * 4. If the returned creature pointer is non-null, writes nValue into pCreature->m_pStats->m_nStatValue ([m_pStats + 0x58]).
 * 5. Returns 0 (VM_ERROR_NONE).
 * 
 * Edge cases and codegen notes:
 * - Safely handles a NULL player creature pointer by skipping the stat write while still returning 0.
 * - Under MSVC 7.1 (/O2 /Oy), caching CVirtualMachine* pVM before initializing int nValue = 0 aligns the scratch register allocation phase (EAX/ECX/EDX) and schedules the zero-initialization of [esp + 0x4] after pushing the address of nValue for StackPopInteger.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
};

struct CCreatureStats {
    uint8_t m_pad00[0x58];
    int m_nStatValue;
};

struct CSWSCreature {
    uint8_t m_pad00[0x117c];
    CCreatureStats* m_pStats;
};

class CServerExoApp {
public:
    CSWSCreature* GetActivePlayerCreature();
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetPlayerStat(int nCommandId, int nNumParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetPlayerStat(int nCommandId, int nNumParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nValue = 0;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    CSWSCreature* pCreature = g_pAppManager->m_pServerExoApp->GetActivePlayerCreature();
    if (pCreature) {
        pCreature->m_pStats->m_nStatValue = nValue;
    }
    return 0;
}
