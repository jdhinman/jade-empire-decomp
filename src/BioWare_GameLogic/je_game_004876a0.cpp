// Function: je_game_004876a0
// Address:  0x004876a0 (288 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:16:06.486Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004876a0
/*
 * Notes:
 * NWScript virtual machine command handler that queries whether a named module entry (such as a quest, plot, or cutscene/minigame resource identified by CResRef) is in active state 1. It pops the entry name string from the VM stack (returning error -100 on failure), assigns it into a 16-byte CResRef via CResRef::operator= (0x006550E0), checks that g_pEngine->m_pSubA0 (+0xA0) and its active module (0x00424700) are non-null, looks up the entry in module->m_p7F0 (+0x7F0) via 0x00459F80, and evaluates pEntry->GetState() == 1 (0x004599E0) into a 0/1 integer pushed onto the VM stack (returning -99 on push failure, or 0 on success).
 */

typedef int int32_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    ~CExoString();
};

struct CResRef {
    char m_sz[16];

    CResRef();
    CResRef operator=(const CExoString& rStr);
};

struct CEntry {
    int32_t GetState();
};

struct CSub7F0 {
    CEntry* Find(const CResRef& rRef);
};

struct CModule {
    char m_pad0[0x7f0];
    CSub7F0* m_p7F0;

    CEntry* FindEntry(const CResRef& rRef) {
        if (m_p7F0 != 0) {
            return m_p7F0->Find(rRef);
        }
        return 0;
    }
};

struct CSubA0 {
    CModule* GetModule();
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* psOut);
    int32_t StackPushInteger(int32_t nVal);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;
};

extern CEngine* g_pEngine;

struct CScriptCommands {
    int32_t ExecuteCommandCheckEntry(int32_t nCommandId, int32_t nParameters);
};

int32_t CScriptCommands::ExecuteCommandCheckEntry(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    CExoString sName;
    int32_t nRes = 0;
    CResRef resRef;
    if (!pVM->StackPopString(&sName)) {
        return -100;
    }
    resRef = sName;
    if (g_pEngine->m_pSubA0 != 0 && g_pEngine->m_pSubA0->GetModule() != 0) {
        CEntry* pEntry = g_pEngine->m_pSubA0->GetModule()->FindEntry(resRef);
        if (pEntry != 0) {
            nRes = (pEntry->GetState() == 1);
        }
    }
    if (!pVM->StackPushInteger(nRes)) {
        return -99;
    }
    return 0;
}
