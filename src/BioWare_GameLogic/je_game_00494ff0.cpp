// Function: je_game_00494ff0
// Address:  0x00494ff0 (291 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:00:54.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494ff0
/*
 * Notes:
 * NWScript virtual machine command handler that sets a 16-byte CResRef field at offset +0x2FC inside the global engine subsystem at g_pEngine->m_pSubA0 (+0xA0) — typically used for area/module transition, movie, or sound resource selection. It pops the resource name string s1 from the VM stack and, if more than one script parameter was passed (nParameters > 1), pops a second optional filter/guard string s2 (returning -100 on any stack pop failure). If s2 is empty or passes the global check at g_pCheckMgr, it converts s1 into a 16-byte CResRef (0x00656BE0) and assigns it into m_resRef2FC via CResRef::operator= (0x00655020), returning 0. Script modders can note the optional second parameter guard and the +0x2FC CResRef slot in m_pSubA0.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_pStr;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    ~CExoString();
};

struct CResRef {
    uint32_t m_a[4];

    CResRef(const CExoString& rStr);
    CResRef operator=(const CResRef& rRef);
};

struct CSubA0 {
    char m_pad0[0x2fc];
    CResRef m_resRef2FC;
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* psOut);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;
};

struct CCheckMgr {
    int32_t Check(const CExoString* ps);
};

extern CEngine* g_pEngine;
extern CCheckMgr* g_pCheckMgr;

struct CScriptCommands {
    int32_t ExecuteCommandSetResRef(int32_t nCommandId, int32_t nParameters);
};

int32_t CScriptCommands::ExecuteCommandSetResRef(int32_t nCommandId, int32_t nParameters) {
    CExoString s1;
    CExoString s2;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    if (!pVM->StackPopString(&s1)) {
        return -100;
    }
    if (nParameters > 1 && !pVM->StackPopString(&s2)) {
        return -100;
    }
    if (s2.m_pStr == 0 || s2.m_pStr[0] == '\0' || g_pCheckMgr->Check(&s2) != 0) {
        CResRef resRef(s1);
        CSubA0* pSub = g_pEngine->m_pSubA0;
        pSub->m_resRef2FC = resRef;
    }
    return 0;
}
