// Function: je_game_00485c70
// Address:  0x00485c70 (313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:22:06.222Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485c70
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetMGStat implements the NWScript VM command `GetMGStat`, popping a minigame statistic index from the script stack, reading the corresponding statistic from `g_pAppManager`, and pushing the integer result back onto the VM stack.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CVirtualMachineCommands*`, `ecx`): standard VM command handler signature (`ret 0x8`, unused `nCommandId` and `nNumArgs`).
 * - `g_pAppManager` (`0x76c924`):
 *   - `+0x9c`: `CVirtualMachine* m_pVM` (`StackPopInteger` at `0x6948f0`, `StackPushInteger` at `0x694940`).
 *   - `+0xebbc`: `int32_t m_nMGStat0` (case `0`).
 *   - `+0xebc0`: `int32_t m_nMGStat1` (case `1`).
 *   - `+0xebc4`: `int32_t m_nMGStat2` (case `2`).
 *   - `+0xebc8`: `int32_t m_nMGStat3` (case `3`).
 * - `g_pExoBase` (`0x76c588`): `CExoDebug* m_pDebug` at `+0x08` (`LogError` at `0x5a3290`, invoked on invalid stat index with line `0x2f1b`, `".\\vmachinecommands.cpp"`, and `"CVirtualMachineCommands::ExecuteCommandGetMGStat"`).
 * 
 * Algorithm and codegen notes:
 * - Pops `nStatType` from `m_pVM`; if the pop fails, branches to the tail returning `-100` (`0xffffff9c`, VM stack underflow).
 * - Uses a 4-entry dense jump-table `switch (nStatType)` (`cmp eax, 3; ja default; jmp [eax*4 + table]`) to read one of the four minigame stat counters, or logs an error and sets `nValue = -1` in `default`.
 * - Pushes `nValue` via `StackPushInteger(nValue)` and returns `0` on success or `-99` (`0xffffff9d`, VM stack overflow) via branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void LogError(int32_t nLine, const char* szFile, const char* szFunc);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pOutVal);
    int32_t StackPushInteger(int32_t nVal);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    uint8_t m_padA0[0xeb1c];
    int32_t m_nMGStat0;
    int32_t m_nMGStat1;
    int32_t m_nMGStat2;
    int32_t m_nMGStat3;
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetMGStat(int32_t nCommandId, int32_t nNumArgs);
};

int32_t CVirtualMachineCommands::ExecuteCommandGetMGStat(int32_t nCommandId, int32_t nNumArgs) {
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    int32_t nStatType;
    if (pVM->StackPopInteger(&nStatType)) {
        int32_t nValue;
        switch (nStatType) {
        case 0:
            nValue = g_pAppManager->m_nMGStat0;
            break;
        case 1:
            nValue = g_pAppManager->m_nMGStat1;
            break;
        case 2:
            nValue = g_pAppManager->m_nMGStat2;
            break;
        case 3:
            nValue = g_pAppManager->m_nMGStat3;
            break;
        default:
            nValue = -1;
            g_pExoBase->m_pDebug->LogError(0x2f1b, ".\\vmachinecommands.cpp", "CVirtualMachineCommands::ExecuteCommandGetMGStat");
            break;
        }

        if (!pVM->StackPushInteger(nValue)) {
            return -99;
        }
        return 0;
    }

    return -100;
}
