// Function: je_game_00480340
// Address:  0x00480340 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:58:45.870Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480340
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandEventConversation implements the NWScript EventConversation() command handler in the Aurora/Odyssey scripting virtual machine (vmachinecommands.cpp).
 * 
 * Parameters & Layout:
 * - __thiscall handler receiving (int32_t nCommandId, int32_t nParameters), both unused by this zero-argument command.
 * - Allocates a 0x34-byte local CScriptEvent (uint16_t m_nType at +0x00, 12 uint32_t payload fields) with non-trivial ctor/dtor establishing an SEH frame.
 * - Caches CVirtualMachine* from g_pAppManager->m_pVirtualMachine (+0x9c) in esi and retrieves CExoDebug* via CExoBase::GetExoDebug() (+0x08).
 * 
 * Behavior & Edge Cases:
 * - Unconditionally invokes CExoDebug::Assert (line 0x1939 of vmachinecommands.cpp) and CExoDebug::WriteToLogFile with a deprecation trace string.
 * - Sets event.m_nType = 7 (conversation event) and calls CVirtualMachine::StackPushEngineStructure(1, &event) (structure ID 1 = engine event).
 * - Returns 0 on success or -99 (0xffffff9d, stack overflow) on failure, running ~CScriptEvent() on both paths.
 * 
 * Codegen:
 * - Using inline CExoBase::GetExoDebug() instead of direct member access shifts MSVC 7.1's scratch-register allocation after WriteToLogFile so &event is materialized in eax rather than ecx.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLineNumber, const char* sFileName, const char* sMessage);
    void __cdecl WriteToLogFile(const char* sFormat, ...);
};

class CExoBase {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CExoDebug* m_pcExoDebug;

    CExoDebug* GetExoDebug() { return m_pcExoDebug; }
};

class CScriptEvent {
public:
    uint16_t m_nType;
    uint16_t m_pad02;
    uint32_t m_nData[12];

    CScriptEvent();
    ~CScriptEvent();
};

class CVirtualMachine {
public:
    int32_t StackPushEngineStructure(int32_t nStructureId, void* pStructure);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandEventConversation(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandEventConversation(int32_t nCommandId, int32_t nParameters) {
    CScriptEvent event;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    g_pExoBase->GetExoDebug()->Assert(0x1939, ".\\vmachinecommands.cpp", "Who are you and what you using EventConversation");
    g_pExoBase->GetExoDebug()->WriteToLogFile("AMF: EXECUTING COMMAND FOR CONVERSATION\n");
    event.m_nType = 7;
    if (!pVM->StackPushEngineStructure(1, &event)) {
        return -99;
    }
    return 0;
}
