// Function: je_game_00488b10
// Address:  0x00488b10 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:03:22.733Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488b10
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetTimeMillisecond (BioWare_GameLogic.cpp, VA 0x00488b10, 72 bytes) implements the NWScript GetTimeMillisecond() virtual machine command handler, querying the world timer, logging the returned value, and pushing it onto the script VM stack.
 * 
 * Parameters and key globals/offsets:
 * - Standard VM command handler signature (this in ECX unused, nCommandId and nParameters on stack, ret 0x8).
 * - g_pAppManager (0x0076c924): +0x9c holds CVirtualMachine* m_pVirtualMachine, +0xd0 holds CWorldTimer* m_pWorldTimer.
 * - g_pExoBase (0x0076c588): +0x08 holds CExoDebug* m_pExoDebug.
 * 
 * Algorithm and side effects:
 * Caches m_pVirtualMachine from g_pAppManager into EDI, invokes m_pWorldTimer->GetTimeMillisecond() (0x004a5d40), logs "GetTimeMillisecond returns %d" via m_pExoDebug->WriteToLogFile (variadic cdecl at 0x00654070), and pushes the millisecond integer onto the VM stack via CVirtualMachine::StackPushInteger (0x00694940). Returns 0 on success or -99 (VM stack overflow error code) if the push fails.
 * 
 * Edge cases and codegen notes:
 * Assumes g_pAppManager, m_pWorldTimer, m_pVirtualMachine, and g_pExoBase->m_pExoDebug are non-null. Under MSVC 7.1 /O2, the ternary return value compiles branchlessly to neg eax / sbb eax, eax / and eax, 0x63 / add eax, -99, and caching pVM before the timer call reproduces the exact load ordering from g_pAppManager.
 */

#include "je_common.h"

class CWorldTimer {
public:
    int GetTimeMillisecond();
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CExoDebug {
public:
    void WriteToLogFile(const char* szFormat, ...);
};

class CExoBase {
public:
    unsigned char m_pad0000[0x8];
    CExoDebug* m_pExoDebug;
};

class CAppManager {
public:
    unsigned char m_pad0000[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_pad00a0[0x30];
    CWorldTimer* m_pWorldTimer;
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetTimeMillisecond(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetTimeMillisecond(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nMilliseconds = g_pAppManager->m_pWorldTimer->GetTimeMillisecond();
    g_pExoBase->m_pExoDebug->WriteToLogFile("GetTimeMillisecond returns %d", nMilliseconds);
    return pVM->StackPushInteger(nMilliseconds) ? 0 : -99;
}
