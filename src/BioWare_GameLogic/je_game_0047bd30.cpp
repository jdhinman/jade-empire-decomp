// Function: je_game_0047bd30
// Address:  0x0047bd30 (459 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:13:56.464Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047bd30
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromObject (VA 0x0047bd30, 459 bytes, BioWare_GameLogic.cpp) implements the NWScript ActionMoveAwayFromObject(object oFleeFrom, int bRun=FALSE, float fMoveAwayRange=40.0, int nExtra=-1) virtual machine command handler in Jade Empire's Aurora/Odyssey scripting engine. Calling convention: __thiscall with CVirtualMachineCommands* this in ECX (saved in EDI), two 32-bit stack arguments (int nCommandId at [esp+0x24], int nNumParams at [esp+0x28] after sub esp,0x18 + push esi + push edi), returning int VM status in EAX (0 on completion/logged failure, -100 / 0xffffff9c on VM stack pop failure), callee-cleaned via ret 0x8. Struct layouts & globals: CVirtualMachineCommands holds int m_bValidObjectReport (+0x04) and uint32_t m_oidObjectReport (+0x08). CAppManager (g_pAppManager) exposes CVirtualMachine* m_pVirtualMachine (+0x9c, cached in ESI) and CObjectStorage* m_pObjectStorage (+0xa0). CExoBase (g_pExoBase) stores CExoDebug* m_pDebug at +0x08. CGameObject has virtual slot 6 (+0x18) AsCreature() returning CGameObject* (or NULL for non-creatures). Callees: CVirtualMachine::StackPopObject (0x00694ca0), StackPopInteger (0x006948f0), StackPopFloat (0x00694970), CExoDebug::WriteToLogFile (0x00654070), CObjectStorage::GetGameObject(const CObjectId&, CGameObject**) (0x004610b0, status compared against g_nObjectLookupSuccess), CGameObject::IsActionAllowed (0x00479bc0), and CGameObject_AI::AddAction (0x00479be0). Behavior & edge cases: Pops oidTarget, bRun (default 0), fMoveAwayRange, and optionally nExtra (default -1 when nNumParams <= 3); any pop failure immediately returns -100. Logs the target OID, verifies m_bValidObjectReport == 1, resolves the acting creature and target object via CObjectStorage, checks IsActionAllowed(), and enqueues action ID 3 (group 0xffff) with 5 typed parameters: (3, &oidTarget), (1, &bRun), (2, &fMoveAwayRange), (1, &nParam=10), (1, &nExtra) plus 7 zeroed slots, logging success or failure. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Defining CObjectStorage::GetGameObject to take const CObjectId& (with implicit CObjectId(unsigned int) converting ctor) together with inline CAppManager::GetVirtualMachine() and GetObjectStorage() getters causes MSVC 7.1 to materialize the temporary CObjectId in the dead nNumParams slot [esp+0x28] immediately after mov eax, ds:g_pAppManager and before mov ecx, [eax+0xa0] at both L50-52 and L81-83, producing a 100% (147/147, stack_delta=0) exact match.
 */

struct CExoDebug {
    void WriteToLogFile(const char* szFormat, ...);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern unsigned char g_nObjectLookupSuccess;

struct CVirtualMachine {
    int StackPopObject(unsigned int* pOid);
    int StackPopInteger(int* pVal);
    int StackPopFloat(float* pVal);
};

struct CGameObject {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual CGameObject* AsCreature();

    int IsActionAllowed();
    void AddAction(
        int nActionId, int nGroupId,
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
        int nType11, void* pArg11,
        int nType12, void* pArg12);
};

struct CObjectId {
    unsigned int m_dwId;

    CObjectId(unsigned int dwId) : m_dwId(dwId) {}
};

struct CObjectStorage {
    unsigned char GetGameObject(const CObjectId& rOid, CGameObject** ppOutObj);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectStorage* m_pObjectStorage;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CObjectStorage* GetObjectStorage() { return m_pObjectStorage; }
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCommands {
    unsigned char m_pad00[0x04];
    int m_bValidObjectReport;
    unsigned int m_oidObjectReport;

    int ExecuteCommandActionMoveAwayFromObject(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromObject(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    unsigned int oidTarget;
    CGameObject* pObj;
    int bRun = 0;
    int nExtra = -1;
    float fMoveAwayRange;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&bRun)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fMoveAwayRange)) {
        return -100;
    }
    if (nNumParams > 3 && !pVM->StackPopInteger(&nExtra)) {
        return -100;
    }

    g_pExoBase->m_pDebug->WriteToLogFile("ActionMoveAwayFromObject %x", oidTarget);

    if (m_bValidObjectReport == 1) {
        if (g_pAppManager->GetObjectStorage()->GetGameObject(m_oidObjectReport, &pObj) == g_nObjectLookupSuccess) {
            if (pObj->AsCreature() != 0) {
                if (!pObj->IsActionAllowed()) {
                    g_pExoBase->m_pDebug->WriteToLogFile("ActionMoveAwayFromObject failed.\n");
                    return 0;
                }
                CGameObject* pTargetObj;
                if (g_pAppManager->GetObjectStorage()->GetGameObject(oidTarget, &pTargetObj) == g_nObjectLookupSuccess) {
                    int nParam = 10;
                    pObj->AddAction(
                        3, 0xffff,
                        3, &oidTarget,
                        1, &bRun,
                        2, &fMoveAwayRange,
                        1, &nParam,
                        1, &nExtra,
                        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    g_pExoBase->m_pDebug->WriteToLogFile("ActionMoveAwayFromObject successful.\n");
                    return 0;
                }
            }
        }
    }

    g_pExoBase->m_pDebug->WriteToLogFile("ActionMoveAwayFromObject failed.\n");
    return 0;
}
