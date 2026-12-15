// Function: je_game_00496d40
// Address:  0x00496d40 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:28:51.974Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00496d40
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandTriggerSubsystemAction (BioWare_GameLogic.cpp, 0x00496d40) is an NWScript virtual machine command handler that pops a single 32-bit integer argument from the script stack and forwards it to a game subsystem hosted on the global application manager.
 * 
 * Parameters & Key Fields (this in ECX, 2 unused stack args, ret 0x8):
 * - nCommandId (int, [esp+0x4]): NWScript command identifier passed by the VM dispatcher.
 * - nParameters (int, [esp+0x8]): parameter count supplied by the VM dispatcher.
 * - g_pAppManager (0x0076c924): global CGameAppManager* singleton.
 *   - +0x9C (CVirtualMachine* m_pVirtualMachine): active NWScript virtual machine.
 *   - +0xB4 (CGameSubsystem* m_pSubsystem): target game subsystem receiving the popped argument.
 * 
 * Algorithm & Side Effects:
 * Calls CVirtualMachine::StackPopInteger (0x006948f0) to pop one integer into a stack local. If the pop fails (returns 0), the handler immediately aborts and returns -100 (0xFFFFFF9C, the standard Aurora NWScript stack-underflow error code). Otherwise, it invokes the subsystem method at 0x0047a350 with the popped integer and returns 0 (success).
 * 
 * Codegen Notes:
 * Accessing m_pVirtualMachine and m_pSubsystem through inline getter methods on CGameAppManager aligns MSVC 7.1 (/O2) scratch-register allocation (EAX/EDX for the pop call, EAX/ECX for the subsystem call) identically across all 19 instructions.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CGameSubsystem {
public:
    void TriggerSubsystemAction(int nValue);
};

class CGameAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x14];
    CGameSubsystem* m_pSubsystem;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameSubsystem* GetSubsystem() { return m_pSubsystem; }
};

extern CGameAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandTriggerSubsystemAction(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandTriggerSubsystemAction(int nCommandId, int nParameters) {
    int nValue;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nValue)) {
        return -100;
    }
    g_pAppManager->GetSubsystem()->TriggerSubsystemAction(nValue);
    return 0;
}
