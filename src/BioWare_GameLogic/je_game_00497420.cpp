// Function: je_game_00497420
// Address:  0x00497420 (286 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:22:58.893Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497420
/*
 * Notes:
 * NWScript virtual machine command handler taking two string parameters (s1 and s2) and registering or updating a case-normalized key/value pair in the global engine subsystem at g_pEngine->m_pSubA0 (+0xA0) via 0x00425A40. Both strings are popped sequentially from the VM stack (returning error -100 if either pop fails) and converted to uppercase via CExoString::AsUpperCase (0x00654320) before being passed by const reference to SetEntry. Script modders can note that both string arguments are normalized to uppercase automatically, so lookups against this subsystem are case-insensitive.
 */

typedef int int32_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    ~CExoString();
    CExoString AsUpperCase();
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* psOut);
};

struct CSubA0 {
    void SetEntry(const CExoString& rKey, const CExoString& rVal);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;
};

extern CEngine* g_pEngine;

struct CScriptCommands {
    int32_t ExecuteCommandSetEntry(int32_t nCommandId, int32_t nParameters);
};

int32_t CScriptCommands::ExecuteCommandSetEntry(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    CExoString s1;
    if (!pVM->StackPopString(&s1)) {
        return -100;
    }
    CExoString s2;
    if (!pVM->StackPopString(&s2)) {
        return -100;
    }
    g_pEngine->m_pSubA0->SetEntry(s1.AsUpperCase(), s2.AsUpperCase());
    return 0;
}
