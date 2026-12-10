// Function: je_game_00491890
// Address:  0x00491890 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:28:43.186Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491890
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteResetSubState is an Aurora NWScript command handler taking (nCommandId, nNumParams) that pops a target object identifier from the virtual machine stack and resets a sub-state flag on the resolved game object. It accesses g_pAppManager->m_pVirtualMachine (+0x9c) to call StackPopObject(&nObjId); if the pop fails, it returns the standard script VM stack-underflow error code -100 (0xffffff9c). Otherwise, it copies the popped 32-bit identifier into a CObjectId temporary and looks up the object through g_pAppManager->m_pServerExoApp->GetGameObject (+0xa0). If both the returned CGameObject pointer and its sub-controller pointer at offset +0x358 are non-null, it invokes SetStateFlags(1, 0) on the sub-controller, then returns 0 (success) regardless of whether the object existed.
 */

struct CObjectId {
    unsigned int m_nId;
};

struct CSubStateController {
    void SetStateFlags(int nFlagA, int nFlagB);
};

struct CGameObject {
    unsigned int m_pad00[214];
    CSubStateController* m_pSubState;

    CSubStateController* GetSubState() { return m_pSubState; }
};

struct CVirtualMachine {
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
    int ExecuteResetSubState(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteResetSubState(int nCommandId, int nNumParams) {
    unsigned int nObjId;
    if (!g_pAppManager->GetVirtualMachine()->StackPopObject(&nObjId)) {
        return -100;
    }
    CObjectId cObjId;
    cObjId.m_nId = nObjId;
    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(cObjId);
    if (pObj != 0) {
        CSubStateController* pSub = pObj->GetSubState();
        if (pSub != 0) {
            pSub->SetStateFlags(1, 0);
        }
    }
    return 0;
}
