// Function: je_game_0048a260
// Address:  0x0048a260 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:32:15.743Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a260
/*
 * Notes:
 * CScriptCmds::ExecuteCommand (0x0048a260, 241 bytes) is an NWScript command handler (ret 0x8) that resolves an object ID by tag string for object type filter 11 (0xb). It caches g_pEngine->m_pVM (+0x9c), default-constructs a 12-byte CExoString sTag (EH state 0), and pops the tag via StackPopString (0x00694af0), returning -100 (0xffffff9c) on error. It then normalizes the tag via sTag.AsTAG() (0x00654320, EH state 1), invokes g_pEngine->m_pSubA0 (+0xa0)->FindObjectByTag(sUpper, 0, 11) (0x00424710), destroys the temporary normalized string, and pushes the returned uint32_t object ID via StackPushObject (0x00694cf0), returning -99 (0xffffff9d) on push failure or 0 on success. Modders searching for type-11 objects in scripts can rely on automatic tag normalization via AsTAG().
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
    CExoString AsTAG();
};

struct CSubA0 {
    uint32_t FindObjectByTag(const CExoString& sTag, int32_t nNth, int32_t nType);
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* pOut);
    int32_t StackPushObject(uint32_t oid);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;

    CSubA0* GetSubA0() { return m_pSubA0; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    CExoString sTag;
    if (!pVM->StackPopString(&sTag)) {
        return -100;
    }
    uint32_t oid = g_pEngine->GetSubA0()->FindObjectByTag(sTag.AsTAG(), 0, 11);
    if (!pVM->StackPushObject(oid)) {
        return -99;
    }
    return 0;
}
