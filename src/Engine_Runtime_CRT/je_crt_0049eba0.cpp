// Function: je_crt_0049eba0
// Address:  0x0049eba0 (4290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T18:26:31.588Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049eba0
/*
 * Notes:
 * Implements the NWScript virtual machine command handler for writing global campaign/module variables (SetGlobalInt, SetGlobalBoolean, SetGlobalFloat, SetGlobalString, SetGlobalObject, and SetGlobalLocation) in Jade Empire: Special Edition. Pops the global variable name from the VM stack via CVirtualMachine::StackPopString (returning -100 on underflow) and looks up its numeric index in 2DA table 0x15 (globalcat.2da), column 0. If the variable name is unregistered, logs an error with the active script name from CVirtualMachine::m_scripts[m_nRecursionLevel] at line 0x5d0a and returns -17389 (0xffffbc13). Reads the variable category from column 1 of table 0x15 and dispatches on the command ID (0x23f..0x309) against the module script variable table at offset +0x10c of CAppManager::m_pModule. Each case pops the typed value from the VM stack (returning -100 on stack underflow) and updates the variable table if non-null, followed by logging the written value. SetGlobalBoolean packs 32 boolean flags per integer entry using signed (index % 32) bit shift and ((index / 32) | 0x80000000) key, reading the existing mask with GetInt and setting or clearing the target bit before calling SetInt. SetGlobalLocation pops engine structure type 2, passes the 28-byte CScriptLocation by value to SetLocation, and deletes the heap-allocated CScriptLocation afterward. Modders adding custom persistent globals must define them in globalcat.2da (table 0x15) so SetGlobal* writes succeed.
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
    int32_t GetInt(int32_t nIndex, int32_t bFlag);
    void SetInt(int32_t nIndex, int32_t bFlag, int32_t nVal);
    void SetFloat(int32_t nIndex, int32_t bFlag, float fVal);
    void SetString(int32_t nIndex, int32_t bFlag, CExoString* pVal);
    void SetObject(int32_t nIndex, int32_t bFlag, uint32_t nObjId);
    void SetLocation(int32_t nIndex, int32_t bFlag, CScriptLocation loc);
};

struct C2DA {
    int32_t GetIntRow(CExoString* pKey, int32_t nCol, int32_t* pOut);
    int32_t GetStringEntry(CExoString* pKey, int32_t nCol, CExoString* pOut);
};

struct CLogSink {
    void LogError(int32_t nLine, const char* szFile, const char* szMsg);
    void __cdecl LogInfo(const char* szMsg, ...);

    __forceinline void LogErrorStr(int32_t nLine, const char* szFile, const CExoString& s) {
        LogError(nLine, szFile, s.CStr());
    }
    __forceinline void LogInfoStr(const CExoString& s) {
        LogInfo(s.CStr());
    }
};

struct CLogHolder {
    uint8_t m_pad[8];
    CLogSink* m_pLog;
};

extern CLogHolder* g_pLogHolder;

template <typename T>
struct CExoArrayList {
    uint32_t m_pad0;
    int32_t m_nLen;
    int32_t m_nCap;
    T* m_pData;

    T& operator[](int32_t idx) {
        if (idx >= m_nLen) {
            g_pLogHolder->m_pLog->LogError(0x72b, "array.h", 0);
        }
        return m_pData[idx];
    }
};

struct C2DAListHolder {
    CExoArrayList<C2DA*>* m_pTables;
};

extern C2DAListHolder* g_p2daHolder;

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
};

struct CAppManager {
    uint8_t m_pad[0x9c];
    CVirtualMachine* m_pVM;
    CModule* m_pModule;
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int32_t sub_0049eba0(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_0049eba0(int32_t nCommandId, int32_t nParameters) {
    (void)nParameters;
    CExoString sVarName;
    CNWSScriptVarTable* pVarTable = &g_pAppManager->m_pModule->m_varTable;
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    CExoString sVal;

    if (!pVM->StackPopString(&sVarName)) {
        return -100;
    }

    int32_t nIndex = 0;
    C2DA* p2DA = (*g_p2daHolder->m_pTables)[0x15];
    if (!p2DA->GetIntRow(&sVarName, 0, &nIndex)) {
        g_pLogHolder->m_pLog->LogErrorStr(
            0x5d0a,
            "nwvm.cpp",
            CExoString("Global variable not found: ") + sVarName + " in script " +
             pVM->GetScriptName());
        return -17389;
    }

    CExoString sCategory;
    C2DA* p2DA2 = (*g_p2daHolder->m_pTables)[0x15];
    p2DA2->GetStringEntry(&sVarName, 1, &sCategory);

    switch (nCommandId) {
        case 0x23f: {
            int32_t nVal;
            if (!pVM->StackPopInteger(&nVal)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetInt(nIndex, 0, nVal);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetGlobalInt: ") + sVarName + " in script " +
                     pVM->GetScriptName() + " = " +
                     nVal);
            }
            break;
        }
        case 0x240: {
            int32_t bVal;
            if (!pVM->StackPopInteger(&bVal)) {
                return -100;
            }
            if (pVarTable != 0) {
                int32_t nBit = nIndex % 32;
                nIndex = (nIndex / 32) | 0x80000000;
                int32_t nMask = pVarTable->GetInt(nIndex, 0);
                if (bVal != 0) {
                    nMask |= (1 << nBit);
                } else {
                    nMask &= ~(1 << nBit);
                }
                pVarTable->SetInt(nIndex, 0, nMask);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetGlobalBoolean: ") + sVarName + " in script " +
                     pVM->GetScriptName() + " = " +
                     bVal);
            }
            break;
        }
        case 0x241: {
            float fVal;
            if (!pVM->StackPopFloat(&fVal)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetFloat(nIndex, 0, fVal);
                sVal.Format("%f", fVal);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetGlobalFloat: ") + sVarName + " in script " +
                     pVM->GetScriptName() + " = " +
                     sVal);
            }
            break;
        }
        case 0x242: {
            if (!pVM->StackPopString(&sVal)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetString(nIndex, 0, &sVal);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetGlobalString: ") + sVarName + " in script " +
                     pVM->GetScriptName() + " = " +
                     sVal);
            }
            break;
        }
        case 0x243: {
            uint32_t nObjId;
            if (!pVM->StackPopObject(&nObjId)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetObject(nIndex, 0, nObjId);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetGlobalObject: ") + sVarName + " in script " +
                     pVM->GetScriptName() + " = " +
                     (int32_t)nObjId);
            }
            break;
        }
        case 0x309: {
            CScriptLocation* pLoc;
            if (!pVM->StackPopEngineStructure(2, (void**)&pLoc)) {
                return -100;
            }
            if (pVarTable != 0) {
                pVarTable->SetLocation(nIndex, 0, *pLoc);
                g_pLogHolder->m_pLog->LogInfoStr(
                    CExoString("SetGlobalLocation: ") + sVarName + " in script " +
                     pVM->GetScriptName() + " = <loc>");
            }
            delete pLoc;
            break;
        }
    }

    return 0;
}
