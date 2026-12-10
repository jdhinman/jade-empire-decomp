// Function: je_game_0047c540
// Address:  0x0047c540 (270 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:04:10.548Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047c540
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandActionByObject handles NWScript commands that apply an integer parameter to a target server object—either directly for command ID 0x24 or by queuing action 0x0F on the object's action queue.
 * 
 * Parameters & Layout:
 * - this (ECX): CNWVirtualMachineCommands* holding m_oidCaller (CObjectId at +0x08).
 * - nCommandId ([esp+4]): int32_t NWScript command ID (0x24 invokes SetActionParam directly; other IDs queue action 0x0F).
 * - nParameters ([esp+8]): int32_t argument count (1 uses m_oidCaller; > 1 pops an explicit target object ID).
 * - Global CAppManager* g_pAppManager exposes CVirtualMachine* m_pVirtualMachine (+0x9C) and CServerExoApp* m_pServerExoApp (+0xA0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes oidTarget = m_oidCaller and pops nIntParam via StackPopInteger; returns -100 on failure.
 * 2. When nParameters > 1, pops oidTarget via StackPopObject (returning -100 on failure); if oidTarget is invalid (0xFFFFFFFF), falls back to pServerExoApp->GetSubSystem()->GetDefaultObjectId().
 * 3. If oidTarget is still 0xFFFFFFFF, returns 0.
 * 4. Resolves pObj = pServerExoApp->GetGameObject(oidTarget). If non-null: when nCommandId == 0x24 calls pObj->SetActionParam(nIntParam) and returns 0; otherwise if pObj->CanQueueAction() succeeds, calls pObj->AddAction(0xF, 0xFFFF, 1, &nIntParam) with 22 trailing default-zero arguments.
 * 5. Returns 0.
 * 
 * Codegen Details:
 * Using the copy-constructible CObjectId wrapper for GetGameObject(CObjectId) and 26-argument default-zero AddAction matches all 93 instructions and stack slots on the first compile.
 */

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& o) : m_nId(o.m_nId) {}
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pOutVal);
    int32_t StackPopObject(CObjectId* pOutId);
};

class CServerObject {
public:
    void SetActionParam(int32_t nValue);
    int32_t CanQueueAction();
    void AddAction(
        uint32_t nActionId,
        uint16_t nGroupId,
        uint32_t nParamType1 = 0, void* pParam1 = 0,
        uint32_t nParamType2 = 0, void* pParam2 = 0,
        uint32_t nParamType3 = 0, void* pParam3 = 0,
        uint32_t nParamType4 = 0, void* pParam4 = 0,
        uint32_t nParamType5 = 0, void* pParam5 = 0,
        uint32_t nParamType6 = 0, void* pParam6 = 0,
        uint32_t nParamType7 = 0, void* pParam7 = 0,
        uint32_t nParamType8 = 0, void* pParam8 = 0,
        uint32_t nParamType9 = 0, void* pParam9 = 0,
        uint32_t nParamType10 = 0, void* pParam10 = 0,
        uint32_t nParamType11 = 0, void* pParam11 = 0,
        uint32_t nParamType12 = 0, void* pParam12 = 0
    );
};

class CServerSubSystem {
public:
    uint32_t GetDefaultObjectId();
};

class CServerExoApp {
public:
    CServerSubSystem* GetSubSystem();
    CServerObject* GetGameObjectByRef(const CObjectId& oid);
    CServerObject* GetGameObject(CObjectId oid) { return GetGameObjectByRef(oid); }
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    uint8_t m_pad00[0x8];
    CObjectId m_oidCaller;

    int32_t ExecuteCommandActionByObject(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandActionByObject(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CObjectId oidTarget = m_oidCaller;
    int32_t nIntParam;

    if (!pVM->StackPopInteger(&nIntParam)) {
        return -100;
    }

    if (nParameters > 1) {
        if (!pVM->StackPopObject(&oidTarget)) {
            return -100;
        }
        if (oidTarget.m_nId == 0xFFFFFFFF) {
            oidTarget.m_nId = g_pAppManager->m_pServerExoApp->GetSubSystem()->GetDefaultObjectId();
        }
    }

    if (oidTarget.m_nId == 0xFFFFFFFF) {
        return 0;
    }

    CServerObject* pObj = g_pAppManager->m_pServerExoApp->GetGameObject(oidTarget);
    if (pObj) {
        if (nCommandId == 0x24) {
            pObj->SetActionParam(nIntParam);
            return 0;
        }
        if (pObj->CanQueueAction()) {
            pObj->AddAction(0xF, 0xFFFF, 1, &nIntParam);
        }
    }

    return 0;
}
