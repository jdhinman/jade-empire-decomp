// Function: je_game_004883d0
// Address:  0x004883d0 (291 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:58:53.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004883d0
/*
 * Notes:
 * NWScript virtual machine command handler implementing a single-string transformation (GetStringUpperCase or GetStringLowerCase). It default-constructs two 12-byte engine strings (sIn and sOut), pops the input string from the VM stack via g_pEngine->m_pVM->StackPopString(&sIn) (returning error -100 on failure), invokes the string case-conversion method at 0x00654320 returning a temporary CExoString assigned to sOut, and pushes sOut onto the VM stack via StackPushString (returning error -99 on failure, or 0 on success). Modders writing NWScript string utilities or hooking VM string commands can note the 12-byte CExoString ABI and the standard -100/-99 stack error codes.
 */

typedef int int32_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString AsUpperCase();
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
    int32_t ExecuteCommandGetStringUpperCase(int32_t nCommandId, int32_t nParameters);
};

int32_t CScriptCommands::ExecuteCommandGetStringUpperCase(int32_t nCommandId, int32_t nParameters) {
    CExoString sIn;
    CExoString sOut;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    if (!pVM->StackPopString(&sIn)) {
        return -100;
    }
    sOut = sIn.AsUpperCase();
    if (!pVM->StackPushString(&sOut)) {
        return -99;
    }
    return 0;
}
