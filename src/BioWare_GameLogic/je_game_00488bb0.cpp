// Function: je_game_00488bb0
// Address:  0x00488bb0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:32:11.949Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488bb0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetTimeMinutes (in BioWare_GameLogic.cpp, VA 0x00488BB0) is an NWScript virtual machine command handler that queries the engine's world timer in microseconds, converts it to elapsed minutes, and pushes the resulting 32-bit integer onto the VM stack.
 * 
 * Globals & struct layout:
 * - g_pAppManager (ds:0x0076C924): pointer to CAppManager singleton:
 *   - +0x9C (m_pVirtualMachine): CVirtualMachine* exposing StackPushInteger(int) (0x00694940, __thiscall).
 *   - +0xA0 (m_pWorldTimer): CWorldTimer* exposing GetWorldTime() (0x00424A80, __thiscall, returns uint64_t microseconds in EDX:EAX).
 * - g_nSecondsPerMinute (ds:0x006EC898): unsigned 32-bit global constant (0x3C = 60).
 * 
 * Parameters & ABI:
 * - __thiscall (ECX = this, callee cleans 8 bytes via ret 0x8); nCommandId and nParameters are unused by this zero-argument script query.
 * 
 * Algorithm & return value:
 * 1. Fetches the 64-bit unsigned world time from g_pAppManager->m_pWorldTimer->GetWorldTime().
 * 2. Divides by 1,000,000 (0x000F4240) via unsigned 64-bit division (__aulldiv, 0x006B28E0) to obtain total seconds.
 * 3. Divides by g_nSecondsPerMinute via a second __aulldiv call to obtain elapsed minutes.
 * 4. Truncates to 32-bit int and pushes via CVirtualMachine::StackPushInteger. Returns 0 on success or -99 (0xFFFFFF9D, VM stack-push error code) on failure.
 * 
 * Compiler codegen: MSVC 7.1 (/O2 /Oy) caches m_pVirtualMachine in esi prior to GetWorldTime(), omits any stack frame by passing the truncated quotient directly, and lowers the conditional return into branchless neg/sbb/and 0x63/add -0x63.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CWorldTimer {
public:
    uint64_t GetWorldTime();
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CWorldTimer* m_pWorldTimer;
};

extern CAppManager* g_pAppManager;
extern uint32_t g_nSecondsPerMinute;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetTimeMinutes(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetTimeMinutes(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint64_t nSeconds = g_pAppManager->m_pWorldTimer->GetWorldTime() / 1000000ULL;
    if (!pVM->StackPushInteger(static_cast<int>(nSeconds / g_nSecondsPerMinute))) {
        return -99;
    }
    return 0;
}
