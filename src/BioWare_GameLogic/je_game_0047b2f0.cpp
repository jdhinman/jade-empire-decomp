// Function: je_game_0047b2f0
// Address:  0x0047b2f0 (372 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:25:30.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047b2f0
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteActionFollow is an Aurora NWScript action command handler that pops 1 to 3 arguments from the script VM stack (required target object ID, optional follow distance float defaulting to 0.0f, and optional integer flag defaulting to 0) and queues two paired creature follow actions (IDs 0x1e and 0x1f, group 0xffff). Any failed stack pop returns -100 (0xffffff9c). It resolves m_nCurrentObjectId (+0x08) through g_pAppManager->m_pServerExoApp->GetGameObject()->AsCreature() (vtable +0x18), checks that GetStats() (vtable +0x7c) is non-null and its capability flag at +0xa8 is non-zero, and queues both 26-argument AddAction calls passing typed pointers to nTargetId (type 3), bRunFlag=1 (type 1), fFollowDist (type 2), and nExtraFlag (type 1) followed by sixteen zero padding arguments, then returns 0.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

struct CCreatureStats {
    unsigned int m_pad00[42];
    int m_bCanFollow;
};

struct CCreatureObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual CCreatureStats* GetStats() = 0;

    void AddAction(int nActionId, int nGroupId,
                   int nType0, void* pArg0,
                   int nType1, void* pArg1,
                   int nType2, void* pArg2,
                   int nType3, void* pArg3,
                   int nType4, void* pArg4,
                   int nType5, void* pArg5,
                   int nType6, void* pArg6,
                   int nType7, void* pArg7,
                   int nType8, void* pArg8,
                   int nType9, void* pArg9,
                   int nType10, void* pArg10,
                   int nType11, void* pArg11);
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
    int StackPopInteger(int* pOutInt);
    int StackPopFloat(float* pOutFloat);
    int StackPopObject(unsigned int* pOutObjectId);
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

    int ExecuteActionFollow(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteActionFollow(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int nTargetId;
    int bRunFlag = 1;
    float fFollowDist = 0.0f;
    int nExtraFlag = 0;

    if (!pVM->StackPopObject(&nTargetId)) {
        return -100;
    }
    if (nNumParams > 1) {
        if (!pVM->StackPopFloat(&fFollowDist)) {
            return -100;
        }
        if (nNumParams > 2) {
            if (!pVM->StackPopInteger(&nExtraFlag)) {
                return -100;
            }
        }
    }
    CCreatureObject* pCreature = g_pAppManager->GetServerExoApp()->GetGameObject(CObjectId(m_nCurrentObjectId))->AsCreature();
    if (pCreature != 0 && pCreature->GetStats() != 0 && pCreature->GetStats()->m_bCanFollow != 0) {
        pCreature->AddAction(0x1e, 0xffff, 3, &nTargetId, 1, &bRunFlag, 2, &fFollowDist, 1, &nExtraFlag,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        pCreature->AddAction(0x1f, 0xffff, 3, &nTargetId, 1, &bRunFlag, 2, &fFollowDist, 1, &nExtraFlag,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    return 0;
}
