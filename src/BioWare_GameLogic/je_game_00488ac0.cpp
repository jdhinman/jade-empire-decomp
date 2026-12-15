// Function: je_game_00488ac0
// Address:  0x00488ac0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:03:25.409Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488ac0
/*
 * Notes:
 * Subsystem & Role: NWScript virtual machine command handler CNWVirtualMachineCommands::ExecuteCommandGetTimeHour in BioWare_GameLogic.cpp (VA 0x00488ac0, 72 bytes, __thiscall with ret 0x8). Implements the GetTimeHour() script command by reading the current in-game hour from the world timer, writing a diagnostic log line, and pushing the hour onto the VM stack.
 * 
 * Parameters & Key Offsets: Receives the standard two 32-bit VM command arguments (nCommandId, nParameters), both unused. Reads CAppManager::m_pVirtualMachine at offset +0x9C and CAppManager::m_pWorldTimer at offset +0xD0 from g_pAppManager (VA 0x0076c924), and CExoBase::m_pExoDebug at offset +0x8 from g_pExoBase (VA 0x0076c588).
 * 
 * Algorithm & Side Effects: Calls CWorldTimer::GetTimeHour() (VA 0x004a5c30), logs the result via variadic CExoDebug::WriteToLogFile("GetTimeHour returns %d", nHour) (VA 0x00654070), and pushes nHour via CVirtualMachine::StackPushInteger (VA 0x00694940). Returns 0 on success or -99 (VM stack error) if StackPushInteger fails.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy) keeps m_pVirtualMachine in edi and nHour in esi across calls, passes this on the stack for the __cdecl variadic log call (add esp, 0xc), and lowers the 0 / -99 return into branchless neg eax / sbb eax, eax / and eax, 0x63 / add eax, 0xffffff9d.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPushInteger(int32_t nValue);
};

class CWorldTimer {
public:
    int32_t GetTimeHour();
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    uint8_t m_padA0[0x30];
    CWorldTimer* m_pWorldTimer;
};

class CExoDebug {
public:
    void __cdecl WriteToLogFile(const char* szFormat, ...);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetTimeHour(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetTimeHour(int32_t nCommandId, int32_t nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nHour = g_pAppManager->m_pWorldTimer->GetTimeHour();
    g_pExoBase->m_pExoDebug->WriteToLogFile("GetTimeHour returns %d", nHour);
    if (!pVM->StackPushInteger(nHour)) {
        return -99;
    }
    return 0;
}
