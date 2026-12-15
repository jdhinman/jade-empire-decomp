// Function: je_game_0048fc90
// Address:  0x0048fc90 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:56:17.807Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048fc90
/*
 * Notes:
 * Subsystem & Role: NWScript virtual machine command handler CNWVirtualMachineCommands::ExecuteCommandSetScriptState in BioWare_GameLogic.cpp (VA 0x0048fc90, 71 bytes, __thiscall with ret 0x8). Pops a 32-bit integer parameter from the script VM stack, normalizes any negative value to -1, and writes it to the active CServerExoApp state field at offset +0x148.
 * 
 * Parameters & Key Offsets: Receives the standard two 32-bit VM command arguments (nCommandId, nParameters), both unused. Reads CAppManager::m_pVirtualMachine at offset +0x9C and CAppManager::m_pServerExoApp at offset +0xA0 from the global CAppManager singleton (VA 0x0076c924). Updates CServerExoApp::m_nScriptState at offset +0x148.
 * 
 * Algorithm & Side Effects: Allocates a 4-byte stack slot for nValue and invokes CVirtualMachine::StackPopInteger(&nValue) (VA 0x006948f0). If the pop fails, returns -100 (0xffffff9c, VM stack underflow error) immediately without modifying server state. Otherwise, clamps any value < 0 to -1, stores the result into m_pServerExoApp->m_nScriptState, and returns 0.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy) reserves the 4-byte local with push ecx / pop ecx. Caching m_pVirtualMachine in a local pointer shifts the scratch register allocation phase to eax/ecx/edx for the pop and store sequences, and taking &nValue causes the clamp to write -1 back to [esp] via or eax, -1.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pnValue);
};

class CServerExoApp {
public:
    uint8_t m_pad00[0x148];
    int32_t m_nScriptState;
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetScriptState(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSetScriptState(int32_t nCommandId, int32_t nParameters) {
    (void)nCommandId;
    (void)nParameters;

    int32_t nValue;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    if (nValue < 0) {
        nValue = -1;
    }
    g_pAppManager->m_pServerExoApp->m_nScriptState = nValue;
    return 0;
}
