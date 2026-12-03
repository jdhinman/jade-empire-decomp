// Function: je_game_004838c0
// Address:  0x004838c0 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:42:16.379Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004838c0
/*
 * Notes:
 * This NWScript command handler queries the global resource manager (g_pResMan) for a named resource and returns an integer result to the calling script. It retrieves CVirtualMachine* from g_pEngine->GetVM() (+0x9c) and pops a CExoString resource name and an int32_t parameter (such as a resource type or lookup mode) via StackPopString and StackPopInt, returning VM error -100 (0xffffff9c) if either pop fails. It then constructs a 16-byte CResRef from the CExoString and calls g_pResMan->Lookup(resRef, nVal, 0). The returned integer is pushed onto the VM stack via StackPushInt, returning -99 (0xffffff9d) on push failure or 0 on success. Modders can hook g_pResMan->Lookup to expose virtual or overridden resources to NWScript.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
};

struct CResRef {
    int32_t m_nData[4];

    CResRef(const CExoString& sName);
};

struct CResMan {
    int32_t Lookup(const CResRef& resRef, int32_t nParam, int32_t nFlag);
};

extern CResMan* g_pResMan;

struct CVirtualMachine {
    int32_t StackPopString(CExoString* pOut);
    int32_t StackPopInt(int32_t* pOut);
    int32_t StackPushInt(int32_t nVal);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;

    CVirtualMachine* GetVM() { return m_pVM; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->GetVM();
    CExoString sName;
    int32_t nVal;
    if (!pVM->StackPopString(&sName)) {
        return -100;
    }
    if (!pVM->StackPopInt(&nVal)) {
        return -100;
    }
    CResRef resRef(sName);
    int32_t nRes = g_pResMan->Lookup(resRef, nVal, 0);
    if (!pVM->StackPushInt(nRes)) {
        return -99;
    }
    return 0;
}
