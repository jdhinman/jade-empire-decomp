// Function: je_game_0049b9d0
// Address:  0x0049b9d0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:10:44.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b9d0
/*
 * Notes:
 * Role & Subsystem:
 * CNWVirtualMachineCommands::ExecuteCommandTriggerObjectAction is an NWScript virtual machine command handler in BioWare_GameLogic.cpp. It pops a single object ID parameter from the script VM stack, resolves the corresponding game object on the server application, and triggers an action method on that object.
 * 
 * Parameters & Data Structures:
 * - this (ECX): Pointer to CNWVirtualMachineCommands (unused).
 * - nCommandId (int, [esp+0x4]), nParameters (int, [esp+0x8]): Standard NWScript command handler arguments (unused).
 * - g_pAppManager (CAppManager*, VA 0x0076c924): Global application manager holding:
 *   - +0x9c: CVirtualMachine* m_pVirtualMachine
 *   - +0xa0: CServerExoApp* m_pServerExoApp
 * - Return value (int, EAX): 0 on success, or -100 (0xFFFFFF9C, VM stack underflow error) if StackPopObject fails.
 * 
 * Algorithm & Side Effects:
 * Calls g_pAppManager->GetVirtualMachine()->StackPopObject(&nObjectId) (VA 0x006948f0). On failure, returns -100 immediately. Otherwise resolves the target object via g_pAppManager->GetServerExoApp()->GetGameObject(nObjectId) (VA 0x004246d0), invokes CGameObject::OnScriptCommand() (VA 0x004af980) on the returned pointer, and returns 0.
 * 
 * Edge Cases & Codegen:
 * Does not null-check the pointer returned by GetGameObject before dispatching OnScriptCommand. Using inline CAppManager::GetVirtualMachine/GetServerExoApp accessors under MSVC 2003 (/O2) reproduces the exact eax/ecx/edx register allocation in the prologue, with push ecx/pop ecx managing the 4-byte local slot.
 */

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
};

class CGameObject {
public:
    void OnScriptCommand();
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(unsigned int nObjectId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandTriggerObjectAction(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandTriggerObjectAction(int nCommandId, int nParameters) {
    unsigned int nObjectId;
    if (!g_pAppManager->GetVirtualMachine()->StackPopObject(&nObjectId)) {
        return -100;
    }
    g_pAppManager->GetServerExoApp()->GetGameObject(nObjectId)->OnScriptCommand();
    return 0;
}
