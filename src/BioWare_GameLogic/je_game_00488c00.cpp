// Function: je_game_00488c00
// Address:  0x00488c00 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:04:14.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488c00
/*
 * Notes:
 * NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandGetTimeSecond`) implementing the `GetTimeSecond()` script intrinsic in BioWare's Aurora engine.
 * 
 * Parameters & Globals:
 * - `this` (`ecx`): unused `CNWVirtualMachineCommands*` instance.
 * - `nCommandId` (`[esp+0x4]`), `nParameters` (`[esp+0x8]`): standard NWScript command dispatch arguments (unused, callee-cleaned via `ret 0x8`).
 * - `g_pAppManager`: global `CAppManager*` singleton providing `m_pVirtualMachine` at `+0x9c` (`CVirtualMachine*`) and `m_pWorldTimer` at `+0xd0` (`CWorldTimer*`).
 * - `g_pExoBase`: global `CExoBase*` singleton providing `m_pExoDebug` at `+0x08` (`CExoDebug*`).
 * 
 * Algorithm & Side Effects:
 * - Reads `CVirtualMachine*` and `CWorldTimer*` from `g_pAppManager`.
 * - Queries the current world clock second via `CWorldTimer::GetTimeSecond()`.
 * - Logs `"GetTimeSecond returns %d"` with the queried second to `CExoDebug::WriteToLogFile` (variadic `__cdecl`, passing `this` explicitly on the stack).
 * - Pushes the integer result onto the NWScript VM stack via `CVirtualMachine::StackPushInteger(nSecond)`.
 * - Returns `0` (`SCRIPT_ERROR_NONE`) on success, or `-99` (`-0x63`, `SCRIPT_ERROR_STACK_OVERFLOW`) if the stack push fails.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2` caches `m_pVirtualMachine` in `edi` before calling `GetTimeSecond()`, preserves `nSecond` in `esi` across the variadic log call, and compiles the `-99` vs `0` return branch branchlessly via `neg eax; sbb eax, eax; and eax, 0x63; add eax, -99`.
 */

#include "je_common.h"

class CWorldTimer {
public:
    int GetTimeSecond();
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    unsigned char m_padA0[0x30];
    CWorldTimer* m_pWorldTimer;         // +0xd0
};

class CExoDebug {
public:
    void WriteToLogFile(const char* sFormat, ...);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;             // +0x8
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetTimeSecond(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetTimeSecond(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nSecond = g_pAppManager->m_pWorldTimer->GetTimeSecond();
    g_pExoBase->m_pExoDebug->WriteToLogFile("GetTimeSecond returns %d", nSecond);
    if (!pVM->StackPushInteger(nSecond)) {
        return -99;
    }
    return 0;
}
