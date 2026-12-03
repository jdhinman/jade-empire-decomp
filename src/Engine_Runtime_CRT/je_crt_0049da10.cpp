// Function: je_crt_0049da10
// Address:  0x0049da10 (4306 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T18:24:59.122Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049da10
/*
 * Notes:
 * Implements the NWScript virtual machine command handler for retrieving global campaign/module variables (GetGlobalInt, GetGlobalBoolean, GetGlobalFloat, GetGlobalString, GetGlobalObject, and GetGlobalLocation) in Jade Empire: Special Edition. Pops the global variable name string from the VM stack via CVirtualMachine::StackPopString (returning -100 on stack underflow), then resolves its numeric index from 2DA table 0x15 (globalcat.2da) via column 0. If the variable name is not found in the table, logs an error including the active script name from CVirtualMachine::m_scripts[m_nRecursionLevel] and returns -17389 (0xffffbc13). Reads the variable category from column 1 of table 0x15 and locates the module script variable table at offset +0x10c of CAppManager::m_pModule. Dispatches on the command ID (0x23e..0x308): integer reads directly from GetInt; boolean packs 32 flags per slot using signed (index % 32) bit offset and ((index / 32) | 0x80000000) key; float reads via GetFloat and formats with CExoString::Format; string retrieves a CExoString or empty fallback; object retrieves a CObjectId or 0xffffffff (OBJECT_INVALID); location copies a 28-byte CScriptLocation and pushes engine structure type 2. Each handled case pushes its result onto the VM stack, logs the read value with the script name, and returns -99 (0xffffff9d) if the stack push failed or 0 on success. Modders adding custom global variables must register them in globalcat.2da (table index 0x15) or GetGlobal* calls will fail with error -17389.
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

struct CObjectId {
    uint32_t m_id;
    CObjectId(uint32_t id) : m_id(id) {}
};

struct CScriptLocation {
    uint32_t m_data[7];
    CScriptLocation();
    ~CScriptLocation();
};

struct CNWSScriptVarTable {
    int32_t GetInt(int32_t nIndex, int32_t bFlag);
    float GetFloat(int32_t nIndex, int32_t bFlag);
    CExoString GetString(int32_t nIndex, int32_t bFlag);
    CObjectId GetObject(int32_t nIndex, int32_t bFlag);
    CScriptLocation GetLocation(int32_t nIndex, int32_t bFlag);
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

struct CVirtualMachineScript {
    uint8_t m_pad0[0x18];
    CExoString m_sName;
    uint8_t m_pad1[0x28 - 0x18 - sizeof(CExoString)];
};

struct CVirtualMachine {
    uint8_t m_pad0[0x0c];
    int32_t m_nRecursionLevel;
    CVirtualMachineScript m_scripts[8];

    const CExoString& GetScriptName() const {
        int32_t n = m_nRecursionLevel; return *(const CExoString*)((const double*)this + ((n << 2) + n + 5));
    }

    int32_t StackPopString(CExoString* pOut);
    int32_t StackPushInteger(int32_t nVal);
    int32_t StackPushFloat(float fVal);
    int32_t StackPushString(CExoString* pVal);
    int32_t StackPushObject(uint32_t nObjId);
    int32_t StackPushEngineStructure(int32_t nType, void* pStruct);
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
    int32_t sub_0049da10(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_0049da10(int32_t nCommandId, int32_t nParameters) {
    (void)nParameters;
    CExoString sVarName;
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    CExoString sVal;

    if (!pVM->StackPopString(&sVarName)) {
        return -100;
    }

    int32_t nIndex = 0;
    C2DA* p2DA = (*g_p2daHolder->m_pTables)[0x15];
    if (!p2DA->GetIntRow(&sVarName, 0, &nIndex)) {
        g_pLogHolder->m_pLog->LogErrorStr(
            0x39d9,
            "nwvm.cpp",
            CExoString("Global variable not found: ") + sVarName + " in script " +
             pVM->GetScriptName());
        return -17389;
    }

    CExoString sCategory;
    C2DA* p2DA2 = (*g_p2daHolder->m_pTables)[0x15];
    p2DA2->GetStringEntry(&sVarName, 1, &sCategory);

    CNWSScriptVarTable* pVarTable = &g_pAppManager->m_pModule->m_varTable;
    int32_t nPushOk = 1;

    switch (nCommandId) {
        case 0x23e: {
            int32_t nVal = (pVarTable != 0) ? pVarTable->GetInt(nIndex, 0) : 0;
            nPushOk = pVM->StackPushInteger(nVal);
            g_pLogHolder->m_pLog->LogInfoStr(
                CExoString("GetGlobalInt: ") + sVarName + " in script " +
                 pVM->GetScriptName() + " = " +
                 nVal);
            break;
        }
        case 0x23f: {
            int32_t nBit = nIndex % 32;
            nIndex = (nIndex / 32) | 0x80000000;
            int32_t bVal = (pVarTable != 0) ? ((pVarTable->GetInt(nIndex, 0) & (1 << nBit)) != 0) : 0;
            nPushOk = pVM->StackPushInteger(bVal);
            g_pLogHolder->m_pLog->LogInfoStr(
                CExoString("GetGlobalBoolean: ") + sVarName + " in script " +
                 pVM->GetScriptName() + " = " +
                 bVal);
            break;
        }
        case 0x240: {
            float fVal = (pVarTable != 0) ? pVarTable->GetFloat(nIndex, 0) : 0.0f;
            nPushOk = pVM->StackPushFloat(fVal);
            sVal.Format("%f", fVal);
            g_pLogHolder->m_pLog->LogInfoStr(
                CExoString("GetGlobalFloat: ") + sVarName + " in script " +
                 pVM->GetScriptName() + " = " +
                 sVal);
            break;
        }
        case 0x241: {
            sVal = (pVarTable != 0) ? pVarTable->GetString(nIndex, 0) : CExoString("");
            nPushOk = pVM->StackPushString(&sVal);
            g_pLogHolder->m_pLog->LogInfoStr(
                CExoString("GetGlobalString: ") + sVarName + " in script " +
                 pVM->GetScriptName() + " = " +
                 sVal);
            break;
        }
        case 0x242: {
            CObjectId objId = (pVarTable != 0) ? pVarTable->GetObject(nIndex, 0) : CObjectId(0xffffffff);
            uint32_t nObjId = objId.m_id;
            nPushOk = pVM->StackPushObject(nObjId);
            g_pLogHolder->m_pLog->LogInfoStr(
                CExoString("GetGlobalObject: ") + sVarName + " in script " +
                 pVM->GetScriptName() + " = " +
                 (int32_t)nObjId);
            break;
        }
        case 0x308: {
            CScriptLocation loc;
            if (pVarTable != 0) {
                loc = pVarTable->GetLocation(nIndex, 0);
            }
            nPushOk = pVM->StackPushEngineStructure(2, &loc);
            g_pLogHolder->m_pLog->LogInfoStr(
                CExoString("GetGlobalLocation: ") + sVarName + " in script " +
                 pVM->GetScriptName() + " = <loc>");
            break;
        }
        }

    if (!nPushOk) {
        return -99;
    }
    return 0;
}
