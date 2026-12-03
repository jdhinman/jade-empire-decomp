// Function: je_game_00498880
// Address:  0x00498880 (307 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:51:51.148Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498880
/*
 * Notes:
 * NWScript virtual machine command handler at 0x00498880 (BioWare_GameLogic.cpp) taking three string parameters from the script stack. It default-constructs three 12-byte engine strings (s1, s2, s3) under EH states 0..2 and pops each from the VM at g_pApp+0x9c via 0x00694af0, returning error code -100 if any pop fails. It then loads the manager at g_pApp+0xa0 and checks whether the unsigned counter/flag at +0x1ec is greater than 0; if so, it forwards all three strings by reference to 0x00425950. Finally it destroys all three strings in reverse order and returns 0. Modders tracing three-string NWScript calls (such as area transition, journal, or script-event hooks) can inspect g_pApp+0xa0+0x1ec to see why a call is silently skipped when the counter is zero.
 */

struct CString0C {
    char* m_sString;
    uint32_t m_nLen;
    uint32_t m_nCap;
    CString0C();
    ~CString0C();
};

struct CVM {
    int32_t StackPopString(CString0C* pOut);
};

struct CObjectMgr {
    int32_t m_pad[123];
    uint32_t m_u1EC;
    void DispatchStrings(const CString0C& s1, const CString0C& s2, const CString0C& s3);
};

struct CApp {
    int32_t m_pad[39];
    CVM* m_pVM;
    CObjectMgr* m_pObjMgr;
};

extern CApp* g_pApp;

struct CCommandHandler {
    int32_t ExecuteCommandThreeStrings(int32_t nCmd, int32_t nArgs);
};

int32_t CCommandHandler::ExecuteCommandThreeStrings(int32_t nCmd, int32_t nArgs) {
    CString0C s1;
    CString0C s2;
    CString0C s3;
    CVM* pVM = g_pApp->m_pVM;
    if (!pVM->StackPopString(&s1) || !pVM->StackPopString(&s2) || !pVM->StackPopString(&s3)) {
        return -100;
    }
    CObjectMgr* pObjMgr = g_pApp->m_pObjMgr;
    if (pObjMgr->m_u1EC > 0) {
        pObjMgr->DispatchStrings(s1, s2, s3);
    }
    return 0;
}
