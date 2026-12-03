// Function: je_game_0049b680
// Address:  0x0049b680 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:11:44.483Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b680
/*
 * Notes:
 * This NWScript command handler is a shipping-build no-op (likely a debug or logging script command compiled out in release builds). To keep the NWScript VM stack balanced when called by compiled scripts, it retrieves CVirtualMachine* from g_pEngine->GetVM() (+0x9c) and pops four arguments in order: int32_t n1, int32_t n2, CExoString s1, and CExoString s2, returning VM error -100 (0xffffff9c) if any pop fails. After cleanly destroying both temporary CExoString instances under structured exception handling, it returns 0. Modders can hook this handler to re-enable custom script logging or debugging callbacks.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
};

struct CVirtualMachine {
    int32_t StackPopInt(int32_t* pOut);
    int32_t StackPopString(CExoString* pOut);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;

    CVirtualMachine* GetVM() { return m_pVM; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommandStub(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommandStub(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->GetVM();
    CExoString s1;
    CExoString s2;
    int32_t n1;
    int32_t n2;
    if (!pVM->StackPopInt(&n1)) {
        return -100;
    }
    if (!pVM->StackPopInt(&n2)) {
        return -100;
    }
    if (!pVM->StackPopString(&s1)) {
        return -100;
    }
    if (!pVM->StackPopString(&s2)) {
        return -100;
    }
    return 0;
}
