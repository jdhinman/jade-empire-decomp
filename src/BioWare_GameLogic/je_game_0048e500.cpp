// Function: je_game_0048e500
// Address:  0x0048e500 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:31:19.122Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e500
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetPlayerState is an Aurora NWScript virtual machine command handler in BioWare_GameLogic.cpp (69 bytes, VA 0x0048e500). Registered in the VM command table with the standard __thiscall handler signature (int nCommandId, int nParameters) and 8-byte callee stack cleanup (ret 0x8), it pops one integer parameter from the script stack and stores it on the primary player creature.
 * 
 * Flow and struct offsets:
 * - Loads global g_pAppManager (0x0076c924) and reads CVirtualMachine* at offset +0x9c.
 * - Calls CVirtualMachine::StackPopInteger(&nValue) (0x006948f0), checking for type tag 0x3 (INTEGER). On failure (underflow or type mismatch), returns -100 (0xffffff9c, standard NWScript stack-underflow error code).
 * - Reloads g_pAppManager, reads CServerExoApp* at offset +0xa0, and calls GetPrimaryPlayerCreature() (0x00424700, querying object type 5).
 * - If non-null, writes the popped 32-bit integer to creature offset +0x12e4; if null, safely skips the write and still returns 0 (success).
 * 
 * MSVC 7.1 (/O2) codegen: Binding pVM and pServer to local temporaries causes the allocator to load g_pAppManager into EAX (5-byte A1 encoding) before indexing +0x9c/+0xa0 into ECX, and uses EDX for lea/push &nValue.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CServerCreature {
public:
    uint8_t m_pad00[0x12e4];
    int32_t m_nScriptState;
};

class CServerExoApp {
public:
    CServerCreature* GetPrimaryPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetPlayerState(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetPlayerState(int nCommandId, int nParameters) {
    int nValue;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    CServerCreature* pCreature = pServer->GetPrimaryPlayerCreature();
    if (pCreature) {
        pCreature->m_nScriptState = nValue;
    }

    return 0;
}
