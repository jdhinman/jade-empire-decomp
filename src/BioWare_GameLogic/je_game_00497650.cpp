// Function: je_game_00497650
// Address:  0x00497650 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:32:33.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497650
/*
 * Notes:
 * Subsystem & Role:
 * BioWare_GameLogic.cpp — NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandResetAI`) that resolves the calling script's `OBJECT_SELF` entity, checks whether it exposes an AI controller via virtual slot 31 (`+0x7c`), and clears its AI state.
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, `__thiscall`, cleans 8 bytes via `ret 0x8`): `CNWVirtualMachineCommands` dispatcher instance with `unsigned int m_oidObjectSelf` at `+0x08`.
 * - `nCommandId` (`[esp+0x8]`): Dispatched NWScript command ID (unused).
 * - `nParameters` (`[esp+0xc]`): Parameter count (unused).
 * - `g_pAppManager` (`CAppManager*`): Global application manager holding `CServerExoApp* m_pServerExoApp` at `+0xa0`.
 * - `CGameObject`: Polymorphic game object whose vtable slot 31 (`+0x7c`) returns `CAIController*` (or `nullptr` if the object has no AI controller).
 * 
 * Algorithm & Side Effects:
 * 1. Copies `m_oidObjectSelf` into a local stack slot `oidSelf`, loads `g_pAppManager->m_pServerExoApp`, and calls `CServerExoApp::GetGameObject(const unsigned int&)`.
 * 2. If the returned `CGameObject*` is non-null and `pObj->GetAIController()` returns non-null, invokes `pObj->GetAIController()->ClearState()` (virtual dispatch is performed twice, matching `if (pObj && pObj->GetAIController()) pObj->GetAIController()->ClearState();`).
 * 3. Always returns `0` (success) to the NWScript VM.
 * 
 * Compiler Codegen Notes:
 * Caching `CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;` after `oidSelf = m_oidObjectSelf` causes MSVC 7.1 to allocate `g_pAppManager`/`pApp` in ECX and `&oidSelf` in EDX, matching the exact register coloring and argument push order.
 */

struct CAIController {
    void ClearState();
};

class CGameObject {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual CAIController* GetAIController();
};

struct CServerExoApp {
    CGameObject* GetGameObject(const unsigned int& oidObject);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    unsigned char m_pad00[0x8];
    unsigned int m_oidObjectSelf;

    int ExecuteCommandResetAI(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandResetAI(int nCommandId, int nParameters)
{
    unsigned int oidSelf = m_oidObjectSelf;
    CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
    CGameObject* pObj = pApp->GetGameObject(oidSelf);
    if (pObj && pObj->GetAIController()) {
        pObj->GetAIController()->ClearState();
    }
    return 0;
}
