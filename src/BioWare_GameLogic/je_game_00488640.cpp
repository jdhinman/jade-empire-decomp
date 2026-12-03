// Function: je_game_00488640
// Address:  0x00488640 (291 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:59:24.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488640
/*
 * Notes:
 * NWScript virtual machine command handler implementing the counterpart single-string case-conversion command (GetStringLowerCase, paired with 0x004883D0). It constructs two 12-byte CExoString instances (sIn and sOut), pops the input string from the VM stack via g_pEngine->m_pVM->StackPopString(&sIn) (returning -100 on underflow), calls the string conversion method at 0x00654690 returning a temporary CExoString assigned into sOut, and pushes sOut back onto the VM stack via StackPushString (returning -99 on push failure, or 0 on success). Modders writing NWScript text-processing functions or extending VM string handlers can rely on this 12-byte CExoString layout and standard VM error codes.
 */

typedef int int32_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString AsLowerCase();
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* psOut);
    int32_t StackPushString(const CExoString* psIn);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
};

extern CEngine* g_pEngine;

struct CScriptCommands {
    int32_t ExecuteCommandGetStringLowerCase(int32_t nCommandId, int32_t nParameters);
};

int32_t CScriptCommands::ExecuteCommandGetStringLowerCase(int32_t nCommandId, int32_t nParameters) {
    CExoString sIn;
    CExoString sOut;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    if (!pVM->StackPopString(&sIn)) {
        return -100;
    }
    sOut = sIn.AsLowerCase();
    if (!pVM->StackPushString(&sOut)) {
        return -99;
    }
    return 0;
}
