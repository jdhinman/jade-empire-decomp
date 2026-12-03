// Function: je_game_00498b80
// Address:  0x00498b80 (272 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:19:52.133Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498b80
/*
 * Notes:
 * Sibling NWScript built-in command handler to je_game_00498a70 that forwards two string arguments and a normalized boolean flag to the global game manager. It pops two CExoString values (je_crt_00694af0) and a 32-bit integer (je_crt_006948f0) from the virtual machine stack at g_pEngine->m_pVM (+0x9c), returning error code -100 (0xffffff9c) if any pop fails after destroying both local strings via je_render_005a1a50. When the unsigned count/state field at g_pEngine->m_pSubA0 (+0xa0)->m_uCount1EC (+0x1ec) is greater than zero, it normalizes the third integer argument to 0 or 1 (nFlag != 0) and invokes je_ai_004259b0(s1, s2, nFlag != 0) on the manager, then cleans up both strings and returns 0. Modders calling this script command should note that any non-zero integer is coerced to 1 and that calls are ignored when +0x1ec is zero.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* pStr);
    int32_t StackPopInteger(int32_t* pVal);
};

struct CSubA0 {
    char m_pad0[0x1ec];
    uint32_t m_uCount1EC;

    void DoAction(const CExoString& s1, const CExoString& s2, int32_t bFlag);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommandAction(int32_t nCmdId, int32_t nNumParams);
};

int32_t CScriptCmds::ExecuteCommandAction(int32_t nCmdId, int32_t nNumParams) {
    CExoString s1;
    CExoString s2;
    int32_t nFlag = 0;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    if (!pVM->StackPopString(&s1) || !pVM->StackPopString(&s2) || !pVM->StackPopInteger(&nFlag)) {
        return -100;
    }
    CSubA0* pSubA0 = g_pEngine->m_pSubA0;
    if (pSubA0->m_uCount1EC > 0) {
        pSubA0->DoAction(s1, s2, nFlag != 0);
    }
    return 0;
}
