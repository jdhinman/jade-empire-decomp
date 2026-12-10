// Function: je_game_00497030
// Address:  0x00497030 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:07:40.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497030
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandResetCreature executes an NWScript command that pops an object ID from the VM stack, resolves the game object, and invokes ResetState if it is a creature.
 * 
 * Parameters: int nCmdId, int nNumParams (standard NWScript command handler parameters, unused). Returns 0 on success or -100 (0xFFFFFF9C) if StackPopObject fails.
 * 
 * Key globals and fields: g_pAppManager holding CVirtualMachine* m_pVM (+0x9C) and CClientExoApp* m_pClientExoApp (+0xA0). CGameObject exposes AsCreature() at vtable offset +0x34.
 * 
 * Algorithm: Pops objId via g_pAppManager->GetVM()->StackPopObject(&objId), returning -100 on failure. Copies objId into a second local lookupId and resolves pObj = g_pAppManager->m_pClientExoApp->GetGameObject(&lookupId). If pObj is non-null and pObj->AsCreature() returns a non-null CCreature*, calls AsCreature() again and invokes ResetState(). Always returns 0 afterward.
 * 
 * Compiler codegen details: MSVC 7.1 allocates an 8-byte stack frame for objId and lookupId, shrink-wraps push/pop esi inside the post-pop path, and loads g_pAppManager into eax via inline GetVM() before using ecx directly for m_pClientExoApp.
 */

struct CObjectId {
    unsigned int m_nId;
};

class CCreature {
public:
    void ResetState();
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30();
    virtual CCreature* AsCreature();
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(CObjectId* pObjId);
};

class CVirtualMachine {
public:
    int StackPopObject(CObjectId* pOutId);
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVM;
    CClientExoApp* m_pClientExoApp;

    CVirtualMachine* GetVM() { return m_pVM; }
    CClientExoApp* GetClient() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandResetCreature(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandResetCreature(int nCmdId, int nNumParams) {
    CObjectId objId;
    if (g_pAppManager->GetVM()->StackPopObject(&objId) == 0) {
        return -100;
    }
    CObjectId lookupId = objId;
    CGameObject* pObj = g_pAppManager->GetClient()->GetGameObject(&lookupId);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        pObj->AsCreature()->ResetState();
    }
    return 0;
}
