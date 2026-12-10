// Function: je_game_00489430
// Address:  0x00489430 (3621 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:17:27.182Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00489430
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetLocalVar(int nCommandId, int nParameters) implements the NWScript VM command dispatcher for reading per-object local variables stored in CCampaign::m_VarStore (+0x10c).
 * 
 * Parameters and VM stack protocol:
 * - Pops a target CObjectId via CVirtualMachine::StackPopObject and a signed integer variable index via StackPopInteger, returning -100 (0xffffff9c) on stack underflow.
 * - Resolves the target object's area sub-ID bits (masked by g_nObjSubMask = 0x07f80000, shifted by g_nObjSubShift = 0x13) based on object type bits (g_nObjTypeMask = 0xf8000000, g_nObjTypeShift = 0x1b):
 *   - Type 5 (module/global object): clears the area sub-ID to 0 (converting INVALID_OBJECT_ID 0xffffffff to 0 first).
 *   - Type 7 (area-scoped object): stamps the area sub-ID from CCampaign::GetCurrentArea()->m_nId (+0x8), or falls back to CCampaign::GetAreaIndex(&GetPendingArea()->m_resRef) (+0x20) during area transitions.
 * 
 * Supported NWScript command opcodes:
 * - 0x33 (GetLocalInt): fetches int via CCampaignVarStore::GetInt and pushes via StackPushInteger (defaults to 0 if var store is null).
 * - 0x34 (GetLocalFloat): fetches float via GetFloat, pushes via StackPushFloat, formats "%f" into sResult, and logs a diagnostic string via CErrorAssert::WriteLog.
 * - 0x35 (GetLocalString): fetches CExoString via GetString (default ""), pushes via StackPushString, and logs the lookup.
 * - 0x36 (GetLocalObject): fetches 4-byte CObjectId (hidden sret return) via GetObject (default 0xffffffff), pushes via StackPushObject, and logs the lookup.
 * - 0x99 (GetLocalLocation): constructs a 28-byte CScriptLocation, copies from GetLocation if var store is non-null, pushes as engine structure type 2 via StackPushEngineStructure, and logs "value complex".
 * - 0x30a (GetLocalBoolean): packs 16 booleans per integer slot using signed index arithmetic: bit = nVarIndex % 16, slot = (nVarIndex / 16) | 0x8000, returning ((GetInt(oid, slot) & (1 << bit)) != 0).
 * 
 * Returns 0 on success, -99 (0xffffff9d) if the VM StackPush call fails, or 0 for unrecognized command IDs. Modders inspecting or extending local script variables should note the 0x8000 slot-ID bit reserved for packed local booleans and the 56-state C++ EH unwind table driven by the CExoString concatenation chains in the diagnostic logging calls.
 */

extern const unsigned int INVALID_OBJECT_ID;
extern const unsigned int g_nObjTypeMask;
extern const unsigned int g_nObjTypeShift;
extern const unsigned int g_nObjSubMask;
extern const unsigned int g_nObjSubShift;

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* szText);
    CExoString(int nValue);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString operator+(const CExoString& rhs) const;
    const char* CStr() const;
    void __cdecl Format(const char* szFmt, ...);
};

struct CErrorAssert;
extern void __cdecl WriteLogRaw(CErrorAssert* pAssert, const char* szMsg);

struct CErrorAssert {
    __forceinline void WriteLog(const CExoString& sMsg) {
        WriteLogRaw(this, sMsg.CStr());
    }
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CErrorAssert* m_pAssert; // 0x08
};

extern CExoBase* g_pExoBase;

struct CObjectId {
    unsigned int m_nId;

    inline CObjectId() {}
    inline CObjectId(unsigned int nId) : m_nId(nId) {}
    void SetAreaId(unsigned int nArea);
    inline void ClearAreaId() {
        if (m_nId == INVALID_OBJECT_ID) {
            m_nId = 0;
        }
        m_nId = ((0u << g_nObjSubShift) & g_nObjSubMask) | (m_nId & ~g_nObjSubMask);
    }
};

struct CScriptLocation {
    int m_aData[7]; // 28 bytes (rep movsd 7)
    CScriptLocation();
    ~CScriptLocation();
};

struct CScriptStackEntry {
    CExoString m_sName;         // 0x00..0x0b
    unsigned char m_pad0c[0x1c];// total 0x28
};

struct CVirtualMachine {
    unsigned char m_pad00[0xc];
    int m_nRecursionLevel;             // 0x0c
    unsigned char m_pad10[0x18];
    CScriptStackEntry m_aScripts[8];   // 0x28 (stride 0x28)
    inline const CExoString& GetScriptName() { int n = m_nRecursionLevel; return m_aScripts[n].m_sName; }

    int StackPopInteger(int* pOut);
    int StackPopObject(CObjectId* pOut);
    int StackPushInteger(int nVal);
    int StackPushFloat(float fVal);
    int StackPushString(CExoString* pStr);
    int StackPushEngineStructure(int nStructId, void* pStruct);
    int StackPushObject(CObjectId oid);
};

struct CResRef {
    char m_resRef[16];
};

struct CCurrentArea {
    unsigned char m_pad00[0x8];
    unsigned int m_nId; // 0x08
};

struct CPendingArea {
    unsigned char m_pad00[0x20];
    CResRef m_resRef; // 0x20
};

struct CCampaignVarStore {
    int GetInt(unsigned int oid, int nVarIndex);
    float GetFloat(unsigned int oid, int nVarIndex);
    CExoString GetString(unsigned int oid, int nVarIndex);
    CObjectId GetObject(unsigned int oid, int nVarIndex);
    CScriptLocation GetLocation(unsigned int oid, int nVarIndex);
};

struct CCampaign {
    unsigned char m_pad00[0x10c];
    CCampaignVarStore m_VarStore; // 0x10c

    CCurrentArea* GetCurrentArea();
    CPendingArea* GetPendingArea();
    unsigned int GetAreaIndex(CResRef* pResRef);
    inline CCampaignVarStore* GetVarStore() { return &m_VarStore; }
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // 0x9c
    CCampaign* m_pCampaign;             // 0xa0
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int ExecuteCommandGetLocalVar(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetLocalVar(int nCommandId, int nParameters)
{
    int nVarIndex;
    CObjectId oidParam;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CExoString sResult;

    if (!pVM->StackPopObject(&oidParam)) {
        return -100;
    }

    unsigned int oidTarget;
    {
        CObjectId oidTmp = oidParam;
        unsigned int nType = (oidTmp.m_nId & g_nObjTypeMask) >> g_nObjTypeShift;
        if (nType == 5) {
            oidTmp.ClearAreaId();
        } else if (nType == 7) {
            if (g_pAppManager->m_pCampaign->GetCurrentArea()) {
                oidTmp.SetAreaId((g_pAppManager->m_pCampaign->GetCurrentArea()->m_nId & g_nObjSubMask) >> g_nObjSubShift);
            } else if (g_pAppManager->m_pCampaign->GetPendingArea()) {
                oidTmp.SetAreaId(g_pAppManager->m_pCampaign->GetAreaIndex(&g_pAppManager->m_pCampaign->GetPendingArea()->m_resRef));
            }
        }
        oidTarget = oidTmp.m_nId;
    }

    if (!pVM->StackPopInteger(&nVarIndex)) {
        return -100;
    }

    CCampaignVarStore* pVarStore = g_pAppManager->m_pCampaign->GetVarStore();
    int bOk;

    switch (nCommandId) {
    case 0x33:
        bOk = pVM->StackPushInteger(pVarStore ? pVarStore->GetInt(oidTarget, nVarIndex) : 0);
        break;
    case 0x34:
        {
            float fVal = pVarStore ? pVarStore->GetFloat(oidTarget, nVarIndex) : 0.0f;
            bOk = pVM->StackPushFloat(fVal);
            sResult.Format("%f", (double)fVal);
            g_pExoBase->m_pAssert->WriteLog(
                CExoString("GetLocalFloat called on object ") + (int)oidParam.m_nId +
                " variable " + nVarIndex +
                " from " + pVM->GetScriptName() +
                " value " + sResult);
        }
        break;
    case 0x35:
        {
            sResult = pVarStore ? pVarStore->GetString(oidTarget, nVarIndex) : CExoString("");
            bOk = pVM->StackPushString(&sResult);
            g_pExoBase->m_pAssert->WriteLog(
                CExoString("GetLocalString called on object ") + (int)oidParam.m_nId +
                " variable " + nVarIndex +
                " from " + pVM->GetScriptName() +
                " value " + sResult);
        }
        break;
    case 0x36:
        {
            CObjectId oidVal = pVarStore ? pVarStore->GetObject(oidTarget, nVarIndex) : CObjectId(0xffffffff);
            bOk = pVM->StackPushObject(oidVal);
            g_pExoBase->m_pAssert->WriteLog(
                CExoString("GetLocalObject called on object ") + (int)oidParam.m_nId +
                " variable " + nVarIndex +
                " from " + pVM->GetScriptName() +
                " value " + (int)oidVal.m_nId);
        }
        break;
    case 0x99:
        {
            CScriptLocation loc;
            if (pVarStore) {
                loc = pVarStore->GetLocation(oidTarget, nVarIndex);
            }
            bOk = pVM->StackPushEngineStructure(2, &loc);
            g_pExoBase->m_pAssert->WriteLog(
                CExoString("GetLocalLocation called on object ") + (int)oidParam.m_nId +
                " variable " + nVarIndex +
                " from " + pVM->GetScriptName() +
                " value complex");
        }
        break;
    case 0x30a:
        {
            int nBit = nVarIndex % 16;
            nVarIndex = (nVarIndex / 16) | 0x8000;
            bOk = pVM->StackPushInteger(pVarStore ? ((pVarStore->GetInt(oidTarget, nVarIndex) & (1 << nBit)) != 0) : 0);
        }
        break;
    default:
        return 0;
    }

    if (!bOk) {
        return -99;
    }
    return 0;
}
