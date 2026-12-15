// Function: je_game_00488b60
// Address:  0x00488b60 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:04:03.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488b60
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetTimeMinute implements the NWScript GetTimeMinute() virtual machine command handler in BioWare_GameLogic.cpp. It follows the standard Aurora VM command signature (int ExecuteCommand(int nCommandId, int nParameters), __thiscall with two unused 32-bit stack parameters cleaned by ret 8).
 * 
 * Algorithm and struct offsets:
 * - Reads the global application manager pointer at 0x0076c924 (g_pAppManager), caching CVirtualMachine* at offset +0x9c in EDI and loading CWorldTimer* at offset +0xd0 into ECX.
 * - Invokes CWorldTimer::GetTimeMinute() (0x004a5c90) and preserves the returned integer minute value in ESI across subsequent calls.
 * - Loads g_pExoBase (0x0076c588), dereferences CExoDebug* at offset +0x8, and calls the variadic CExoDebug::WriteToLogFile(const char*, ...) (0x00654070) with format string "GetTimeMinute returns %d" (0x006eb660) and the minute value.
 * - Pushes the minute integer onto the script VM stack via CVirtualMachine::StackPushInteger(int) (0x00694940) using the cached EDI pointer.
 * - Converts the boolean push result into a VM status code without branching: MSVC 7.1 lowers `if (!pVM->StackPushInteger(nMinute)) return -99; return 0;` to `neg eax; sbb eax, eax; and eax, 0x63; add eax, -99`, returning 0 (SCRIPT_ERROR_NONE) on success or -99 (stack push failure) on error.
 * 
 * Edge cases and invariants:
 * - Both nCommandId and nParameters are ignored because GetTimeMinute() takes zero script arguments.
 * - Holding CVirtualMachine* in a local pointer prior to GetTimeMinute() lets MSVC reuse the single g_pAppManager load in EAX for both +0xd0 and +0x9c.
 */

#include "je_common.h"

class CWorldTimer {
public:
    int GetTimeMinute();
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CExoDebug {
public:
    void WriteToLogFile(const char* szFormat, ...);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    uint8_t m_padA0[0x30];
    CWorldTimer* m_pWorldTimer;
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetTimeMinute(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetTimeMinute(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nMinute = g_pAppManager->m_pWorldTimer->GetTimeMinute();
    g_pExoBase->m_pExoDebug->WriteToLogFile("GetTimeMinute returns %d", nMinute);
    if (!pVM->StackPushInteger(nMinute)) {
        return -99;
    }
    return 0;
}
