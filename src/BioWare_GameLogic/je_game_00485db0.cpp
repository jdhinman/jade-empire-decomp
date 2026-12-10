// Function: je_game_00485db0
// Address:  0x00485db0 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:56:26.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485db0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandResetObjectState implements a NWScript virtual machine command handler that pops an object identifier from the script stack, invokes a virtual reset hook on the resolved game object if valid, and pushes 0 onto the VM stack.
 * 
 * Parameters: int nCommandId and int nNumParams (standard 8-byte __thiscall script command signature returning with ret 8).
 * 
 * Key globals and fields: g_pAppManager->m_pVirtualMachine (+0x9C) provides StackPopObject(CObjectId*) and StackPushInteger(int), while g_pAppManager->m_pClientExoApp (+0xA0) provides GetGameObject(CObjectId*). Resolved CGameObject pointers expose the virtual method at vtable offset +0x18.
 * 
 * Algorithm: Caches pVM = g_pAppManager->m_pVirtualMachine in esi and calls StackPopObject(&oidTarget); on failure returns -100 (0xFFFFFF9C). Copies the popped object ID into a lookup slot and resolves pObj = GetGameObject(&oidLookup); if non-null, dispatches vtable[6] (+0x18). Finally pushes 0 via StackPushInteger(0), returning 0 on success or -99 (0xFFFFFF9D) on stack overflow.
 * 
 * Compiler codegen details: MSVC 7.1 allocates an 8-byte frame for both CObjectId slots and lowers the final ternary push check into branchless neg/sbb/and 0x63/add -99.
 */

struct CObjectId {
    unsigned int m_nId;
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
    int StackPopObject(CObjectId* pOutObj);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void ResetObjectState();
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(CObjectId* pObjId);
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandResetObjectState(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandResetObjectState(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CObjectId oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    CObjectId oidLookup = oidTarget;
    CGameObject* pObj = g_pAppManager->GetClientExoApp()->GetGameObject(&oidLookup);
    if (pObj) {
        pObj->ResetObjectState();
    }
    if (!pVM->StackPushInteger(0)) {
        return -99;
    }
    return 0;
}
