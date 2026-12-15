// Function: je_game_00488a70
// Address:  0x00488a70 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:53:56.566Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488a70
/*
 * Notes:
 * Subsystem & Role: NWScript virtual machine command handler CNWVirtualMachineCommands::ExecuteCommandGetSystemTime in BioWare_GameLogic.cpp (VA 0x00488a70, 71 bytes, __thiscall with ret 0x8). Queries the host UTC system clock via Win32 and pushes the low 32 bits of the resulting 100-nanosecond FILETIME timestamp onto the NWScript VM stack.
 * 
 * Parameters & Key Offsets: Accepts the standard two 32-bit VM handler arguments (nCommandId, nParameters), both unused. Reads the active CVirtualMachine pointer from g_pAppManager->m_pVirtualMachine at offset +0x9C of the global CAppManager singleton (VA 0x0076c924). Allocates a 0x18-byte stack frame containing FILETIME ft at [esp+0x4] (8 bytes) and SYSTEMTIME st at [esp+0xC] (16 bytes).
 * 
 * Algorithm & Side Effects: Calls KERNEL32!GetSystemTime(&st), converts it with KERNEL32!SystemTimeToFileTime(&st, &ft), and pushes ft.dwLowDateTime as a 32-bit integer via CVirtualMachine::StackPushInteger (VA 0x00694940). Returns 0 on success or -99 (VM stack error code) if the push fails. Because dwLowDateTime rolls over roughly every 429.5 seconds, scripts typically use it as a high-resolution entropy seed or short delta timer.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy) caches m_pVirtualMachine in esi before the Win32 calls and lowers the 0 / -99 conditional return into a branchless neg eax / sbb eax, eax / and eax, 0x63 / add eax, 0xffffff9d sequence.
 */

#include "je_common.h"
#include <windows.h>

class CVirtualMachine {
public:
    int32_t StackPushInteger(int32_t nValue);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetSystemTime(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetSystemTime(int32_t nCommandId, int32_t nParameters) {
    (void)nCommandId;
    (void)nParameters;

    SYSTEMTIME st;
    FILETIME ft;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    GetSystemTime(&st);
    SystemTimeToFileTime(&st, &ft);
    if (!pVM->StackPushInteger(static_cast<int32_t>(ft.dwLowDateTime))) {
        return -99;
    }
    return 0;
}
