// Function: je_game_00485190
// Address:  0x00485190 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:38:05.312Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485190
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteGetCurrentTarget is an Aurora NWScript command handler that resolves the currently executing script object (m_nCurrentObjectId at this+0x08), checks whether it is a creature via virtual cast AsCreature() (vtable +0x18), and pushes its target object identifier (offset +0x77c) onto the VM stack. It initializes nResultId from the global g_nInvalidObjectId sentinel (0xffffffff), looks up the object via g_pAppManager->m_pServerExoApp->GetGameObject, and when both pObj and pObj->AsCreature() are non-null, calls AsCreature() a second time to read m_nTargetObjectId. Finally, it pushes nResultId via pVM->StackPushObject; MSVC 7.1 compiles the ternary error return (!ok ? -99 : 0) branchlessly using neg/sbb/and 0x63/add -99.
 */

extern unsigned int g_nInvalidObjectId;

struct CObjectId {
    unsigned int m_nId;
};

struct CCreatureObject {
    unsigned int m_pad00[479];
    unsigned int m_nTargetObjectId;
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual CCreatureObject* AsCreature() = 0;
};

struct CVirtualMachine {
    int StackPushObject(unsigned int nObjectId);
};

struct CServerExoApp {
    CGameObject* GetGameObject(const CObjectId& cObjectId);
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    unsigned int m_pad00[2];
    unsigned int m_nCurrentObjectId;

    int ExecuteGetCurrentTarget(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteGetCurrentTarget(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    CObjectId cObjId;
    cObjId.m_nId = m_nCurrentObjectId;
    unsigned int nResultId = g_nInvalidObjectId;
    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(cObjId);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        nResultId = pObj->AsCreature()->m_nTargetObjectId;
    }
    if (!pVM->StackPushObject(nResultId)) {
        return -99;
    }
    return 0;
}
