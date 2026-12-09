// Function: je_game_0047d090
// Address:  0x0047d090 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:16:46.990Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047d090
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandActionTargetObject (0x0047d090, 204 bytes) is an NWScript virtual machine action-queuing command handler in BioWare's Aurora Engine that enqueues action type 9 (object-targeted action) on the currently executing script object.
 * 
 * Parameters & Key Offsets:
 * - Standard VM command signature (int nCmdId, int nNumParams), unused directly because operands are popped from the script stack.
 * - CNWVirtualMachineCommands fields: int m_bValidObject (+0x04) and unsigned int m_oidObject (+0x08).
 * - Reads g_pGameApp->m_pVirtualMachine (+0x9c) to pop oidTarget (StackPopObject, 0x00694ca0) and nFlag (StackPopInteger, 0x006948f0).
 * - Resolves m_oidObject via g_pGameApp->m_pObjMgr (+0xa0)->GetGameObject(const CObjectID&) (0x00461950).
 * - Checks CGameObject::CanAcceptActions() (0x00479bc0) before invoking CGameObject::AddAction (0x00479be0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes local int nDefaultFlag = 1 and pops oidTarget and nFlag from the VM stack; returns -100 if either pop fails.
 * 2. If m_bValidObject == 1, resolves pObj from m_oidObject. If pObj is non-null and pObj->CanAcceptActions() returns non-zero, queues action 9 (group 0xffff) with three typed parameters: (type 3, &oidTarget), (type 1, &nFlag), and (type 1, &nDefaultFlag), followed by 18 zero-initialized trailing slots.
 * 3. Returns 0.
 * 
 * Codegen Notes:
 * Declaring locals in the exact order `oidTarget`, `nFlag`, `nDefaultFlag = 1` lays out the 0x10-byte stack frame as `[esp+0x8] = id`, `[esp+0xc] = nDefaultFlag`, `[esp+0x10] = nFlag`, `[esp+0x14] = oidTarget`, while splitting the two `StackPop*` checks keeps the merged `return -100` epilogue inline.
 */

struct CObjectID {
    unsigned int m_id;
};

struct CGameObject {
    int CanAcceptActions();
    void AddAction(
        int nActionId, unsigned short nGroupId,
        int nType1, void* pParam1,
        int nType2, void* pParam2,
        int nType3, void* pParam3,
        int a0, int a1, int a2, int a3, int a4, int a5,
        int a6, int a7, int a8, int a9, int a10, int a11,
        int a12, int a13, int a14, int a15, int a16, int a17);
};

struct CVirtualMachine {
    int StackPopObject(unsigned int* pOutOid);
    int StackPopInteger(int* pOutVal);
};

struct CGameObjectManager {
    CGameObject* GetGameObject(const CObjectID& id);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectManager* m_pObjMgr;

    CVirtualMachine* GetVM() { return m_pVirtualMachine; }
    CGameObjectManager* GetObjMgr() { return m_pObjMgr; }
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    unsigned char m_pad00[0x4];
    int m_bValidObject;
    unsigned int m_oidObject;

    int ExecuteCommandActionTargetObject(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandActionTargetObject(int nCmdId, int nNumParams) {
    (void)nCmdId;
    (void)nNumParams;

    CVirtualMachine* pVM = g_pGameApp->GetVM();
    unsigned int oidTarget;
    int nFlag;
    int nDefaultFlag = 1;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nFlag)) {
        return -100;
    }

    if (m_bValidObject == 1) {
        CObjectID id;
        id.m_id = m_oidObject;
        CGameObject* pObj = g_pGameApp->GetObjMgr()->GetGameObject(id);
        if (pObj && pObj->CanAcceptActions()) {
            pObj->AddAction(
                9, 0xffff,
                3, &oidTarget,
                1, &nFlag,
                1, &nDefaultFlag,
                0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0);
        }
    }

    return 0;
}
