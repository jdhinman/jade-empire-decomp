// Function: je_game_00495600
// Address:  0x00495600 (4921 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:09:02.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00495600
/*
 * Notes:
 * CNWVirtualMachineCommands::sub_00495600 (ExecuteCommandSetLocalVar) is the NWScript VM command handler in Jade Empire: Special Edition responsible for setting local script variables on game objects (integers via 0x37, booleans via 0x30b bitfield packing into 16-bit buckets flagged with 0x8000, floats via 0x38, strings via 0x39, and objects via 0x3a). Before modifying CNWSScriptVarTable on the active module, it pops the target object ID from the VM stack and resolves special object-ID types: type 5 clears the area bits (normalizing g_oidSelf to 0), and type 7 resolves the area field using either the module's current area or fallback area tag lookup. Modders extending NWScript local variable storage, debugging invalid object IDs (type 2 with zero flag mask logs nwvm.cpp line 0x5dbb), or adding custom script variable types can hook or extend the command switch table here.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoString();
    CExoString(const char* sz);
    CExoString(int32_t nVal);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& rhs) const;
    const char* CStr() const;
    void __cdecl Format(const char* fmt, ...);
};

struct CScriptLocation {
    uint32_t m_data[7];
    CScriptLocation();
    ~CScriptLocation();
};

struct CNWSScriptVarTable {
    int32_t GetInt(uint32_t nObjId, int32_t nIndex);
    void SetInt(uint32_t nObjId, int32_t nIndex, int32_t nVal);
    void SetFloat(uint32_t nObjId, int32_t nIndex, float fVal);
    void SetString(uint32_t nObjId, int32_t nIndex, CExoString* pVal);
    void SetObject(uint32_t nObjId, int32_t nIndex, uint32_t nVal);
    void SetLocation(uint32_t nObjId, int32_t nIndex, CScriptLocation loc);
};

struct CLogSink {
    void LogError(int32_t nLine, const char* szFile, const char* szMsg);
    void __cdecl LogInfo(const char* szMsg, ...);

    __forceinline void LogInfoStr(const CExoString& s) {
        LogInfo(s.CStr());
    }
};

struct CLogHolder {
    uint8_t m_pad[8];
    CLogSink* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CArea {
    uint8_t m_pad0[0x08];
    uint32_t m_nId;
    uint8_t m_pad1[0x14];
    uint32_t m_tag;
};

struct CObjectId {
    uint32_t m_id;
    void SetArea(uint32_t nAreaId);
};

extern uint32_t g_oidTypeMask;
extern uint32_t g_oidTypeShift;
extern uint32_t g_oidSelf;
extern uint32_t g_oidAreaMask;
extern uint32_t g_oidAreaShift;
extern uint32_t g_oidFlagMask;

struct CVirtualMachine {
    uint8_t m_pad0[0x0c];
    int32_t m_nRecursionLevel;

    const CExoString& GetScriptName() const {
        int32_t n = m_nRecursionLevel;
        return *(const CExoString*)((const double*)this + ((n << 2) + n + 5));
    }

    int32_t StackPopInteger(int32_t* pOut);
    int32_t StackPopFloat(float* pOut);
    int32_t StackPopString(CExoString* pOut);
    int32_t StackPopObject(uint32_t* pOut);
    int32_t StackPopEngineStructure(int32_t nType, void** ppOut);
};

struct CModule {
    uint8_t m_pad[0x10c];
    CNWSScriptVarTable m_varTable;

    CArea* GetCurrentArea();
    CArea* GetFallbackArea();
    uint32_t LookupAreaId(void* pTag);
};

struct CAppManager {
    uint8_t m_pad[0x9c];
    CVirtualMachine* m_pVM;
    CModule* m_pModule;
    CModule* GetModule() { return m_pModule; }
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int32_t sub_00495600(int32_t nCommandId, int32_t nParameters);
};



int32_t CNWVirtualMachineCommands::sub_00495600(int32_t nCommandId, int32_t nParameters) {
    (void)nParameters;
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    CNWSScriptVarTable* pVarTable = &g_pAppManager->m_pModule->m_varTable;
    CExoString sVal;

    uint32_t nObjId;
    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }

    uint32_t typeMask = g_oidTypeMask;
    uint32_t nResolvedId = nObjId;
    {
        CObjectId resolved;
        resolved.m_id = nObjId;
        int32_t nType = (int32_t)((typeMask & nObjId) >> g_oidTypeShift);
        if (nType == 5) {
            if (nResolvedId == g_oidSelf) {
                nResolvedId = 0;
            }
            uint32_t zero = 0;
            uint32_t shift = g_oidAreaShift;
            uint32_t mask = g_oidAreaMask;
            nResolvedId = ((zero << shift) & mask) | (~mask & nResolvedId);
        } else if (nType == 7) {
            if (g_pAppManager->GetModule()->GetCurrentArea() != 0) {
                resolved.SetArea((g_pAppManager->GetModule()->GetCurrentArea()->m_nId & g_oidAreaMask) >> g_oidAreaShift);
                nResolvedId = resolved.m_id;
            } else if (g_pAppManager->GetModule()->GetFallbackArea() != 0) {
                CArea* pArea = g_pAppManager->GetModule()->GetFallbackArea();
                resolved.SetArea(g_pAppManager->GetModule()->LookupAreaId(&pArea->m_tag));
                nResolvedId = resolved.m_id;
            }
            typeMask = g_oidTypeMask;
        }
    }

    typeMask &= nResolvedId;
    if ((typeMask >> g_oidTypeShift) == 2 && (nResolvedId & g_oidFlagMask) == 0) {
        g_pLogHolder->m_pLog->LogError(0x5dbb, "nwvm.cpp", "Invalid object");
    }

    int32_t nIndex;
    if (!pVM->StackPopInteger(&nIndex)) {
        return -100;
    }

    switch (nCommandId) {
        case 0x37: {
            int32_t nVal;
            if (!pVM->StackPopInteger(&nVal)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetInt(nResolvedId, nIndex, nVal);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetLocalInt: obj ") + (int32_t)nObjId + ", var " + nIndex +
                    " in script " + pVM->GetScriptName() + " = " + nVal);
            }
            break;
        }
        case 0x30b: {
            int32_t bVal;
            if (!pVM->StackPopInteger(&bVal)) {
                return -100;
            }
            if (pVarTable != 0) {
                int32_t nBit = nIndex % 16;
                nIndex = (nIndex / 16) | 0x8000;
                int32_t nMask = pVarTable->GetInt(nResolvedId, nIndex);
                if (bVal != 0) {
                    nMask |= (1 << nBit);
                } else {
                    nMask &= ~(1 << nBit);
                }
                pVarTable->SetInt(nResolvedId, nIndex, nMask);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetLocalBoolean: obj ") + (int32_t)nObjId + ", var " + nIndex +
                    " in script " + pVM->GetScriptName() + " = " + bVal);
            }
            break;
        }
        case 0x38: {
            float fVal;
            if (!pVM->StackPopFloat(&fVal)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetFloat(nResolvedId, nIndex, fVal);
                sVal.Format("%f", fVal);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetLocalFloat: obj ") + (int32_t)nObjId + ", var " + nIndex +
                    " in script " + pVM->GetScriptName() + " = " + sVal);
            }
            break;
        }
        case 0x39: {
            if (!pVM->StackPopString(&sVal)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetString(nResolvedId, nIndex, &sVal);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetLocalString: obj ") + (int32_t)nObjId + ", var " + nIndex +
                    " in script " + pVM->GetScriptName() + " = " + sVal);
            }
            break;
        }
        case 0x3a: {
            uint32_t nVal;
            if (!pVM->StackPopObject(&nVal)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetObject(nResolvedId, nIndex, nVal);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetLocalObject: obj ") + (int32_t)nObjId + ", var " + nIndex +
                    " in script " + pVM->GetScriptName() + " = " + (int32_t)nVal);
            }
            break;
        }
        case 0x98: {
            CScriptLocation* pLoc;
            if (!pVM->StackPopEngineStructure(2, (void**)&pLoc)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetLocation(nResolvedId, nIndex, *pLoc);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetLocalLocation: obj ") + (int32_t)nObjId + ", var " + nIndex +
                    " in script " + pVM->GetScriptName() + " = <loc>");
            }
            delete pLoc;
            break;
        }
    }

    return 0;
}
