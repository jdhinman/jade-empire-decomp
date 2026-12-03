// Function: je_game_0048e800
// Address:  0x0048e800 (237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:50:49.774Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e800
/*
 * Notes:
 * This NWScript command handler implements IntToString(int nInteger). It fetches CVirtualMachine* from g_pEngine->GetVM() (+0x9c) and pops a single 32-bit integer via StackPopInt(&nVal), returning VM error -100 (0xffffff9c) if the pop fails. It then converts nVal to its decimal string representation by constructing a block-scoped CExoString(nVal) temporary, assigning it to the local CExoString sOut via CExoString::operator=, and pushing &sOut back onto the script stack via StackPushString. Returns -99 (0xffffff9d) if the stack push fails, or 0 on success.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    CExoString(int32_t nVal);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CVirtualMachine {
    int32_t StackPopInt(int32_t* pOut);
    int32_t StackPushString(CExoString* pStr);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;

    CVirtualMachine* GetVM() { return m_pVM; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommandIntToString(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommandIntToString(int32_t nCmd, int32_t nParams) {
    CExoString sOut;
    int32_t nVal;
    CVirtualMachine* pVM = g_pEngine->GetVM();
    if (!pVM->StackPopInt(&nVal)) {
        return -100;
    }
    {
        CExoString sTemp(nVal);
        sOut = sTemp;
    }
    if (!pVM->StackPushString(&sOut)) {
        return -99;
    }
    return 0;
}
