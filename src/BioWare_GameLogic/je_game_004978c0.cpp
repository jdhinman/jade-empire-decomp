// Function: je_game_004978c0
// Address:  0x004978c0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:21:20.412Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004978c0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora NWScript virtual machine command stub in BioWare_GameLogic.cpp (originally .\vmachinecommands.cpp line 0x618a / 24970, CVirtualMachineCommands::ExecuteCommandToggleDistortion, __thiscall, 2 stack arguments, ret 0x8). Handles the ToggleDistortion script command, which was left unimplemented in the shipping build.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CVirtualMachineCommands instance (unused in body).
 * - nCommandId (stack +0x4), nParameters (stack +0x8): Standard Aurora VM command dispatch parameters (unused).
 * - g_pAppManager->m_pVirtualMachine (+0x9C): Active CVirtualMachine instance used to pop script arguments.
 * - g_pExoBase->m_pExoDebug (+0x08): Engine debug logger receiving the unimplemented-command diagnostic.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates a 4-byte stack local nToggle and pops one integer parameter via CVirtualMachine::StackPopInteger(&nToggle).
 * 2. If StackPopInteger fails (returns 0), returns VM error code -100 (0xFFFFFF9C, stack underflow).
 * 3. Otherwise logs "ToggleDistortion incomplete. Bug Dan Hein" with source file ".\vmachinecommands.cpp" and line 24970 (0x618A) via CExoDebug::WriteToErrorFile, then returns 0 (success).
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) allocates nToggle with push ecx / pop ecx, loads global singleton pointers into EAX before dereferencing into ECX when cached in local pointers pVM and pDebug, and passes &nToggle in EDX.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopInteger(int* pnValue);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

struct CExoDebug {
    void WriteToErrorFile(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

class CVirtualMachineCommands {
public:
    int ExecuteCommandToggleDistortion(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandToggleDistortion(int nCommandId, int nParameters) {
    int nToggle;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nToggle)) {
        return -100;
    }
    CExoDebug* pDebug = g_pExoBase->m_pExoDebug;
    pDebug->WriteToErrorFile(0x618a, ".\\vmachinecommands.cpp", "ToggleDistortion incomplete. Bug Dan Hein");
    return 0;
}
