// Function: je_game_00498a70
// Address:  0x00498a70 (272 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:16:16.680Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498a70
/*
 * Notes:
 * NWScript built-in command handler that dispatches a resource reference and string parameter to the game manager. It pops two CExoString arguments from the virtual machine stack at g_pEngine->m_pVM (+0x9c) via je_crt_00694af0, returning error code -100 (0xffffff9c) if either pop fails after destroying both strings (je_render_005a1a50). If the unsigned counter/state field at g_pEngine->m_pSubA0 (+0xa0)->m_uCount1EC (+0x1ec) is greater than zero, it extracts the C-string pointer from the first argument via je_crt_00653f10, constructs a 16-byte stack CResRef via je_res_00656c00 (which activates the /GS security cookie check je_crt_006b2a40), and calls je_ai_00425930(res, s2) on the manager before returning 0. Modders invoking this script command should ensure the first argument is a valid 16-character ResRef name and note that calls when +0x1ec is zero are silently ignored.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
    const char* CStr() const;
};

struct CResRef {
    char m_resRef[16];
    CResRef(const char* sz);
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* pStr);
};

struct CSubA0 {
    char m_pad0[0x1ec];
    uint32_t m_uCount1EC;

    void LoadResource(const CResRef& res, const CExoString& sArg);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;

    CSubA0* GetSubA0() { return m_pSubA0; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommandLoad(int32_t nCmdId, int32_t nNumParams);
};

int32_t CScriptCmds::ExecuteCommandLoad(int32_t nCmdId, int32_t nNumParams) {
    CExoString s1;
    CExoString s2;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    if (!pVM->StackPopString(&s1) || !pVM->StackPopString(&s2)) {
        return -100;
    }
    if (g_pEngine->GetSubA0()->m_uCount1EC > 0) {
        CResRef res(s1.CStr());
        g_pEngine->GetSubA0()->LoadResource(res, s2);
    }
    return 0;
}
