// Function: je_game_00486160
// Address:  0x00486160 (272 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:14:43.613Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00486160
/*
 * Notes:
 * Implements the NWScript GetObjectByTag(string sTag, int nNth) built-in command handler. It pops a CExoString tag (je_crt_00694af0) and a 32-bit integer occurrence index nNth (je_crt_006948f0) from the virtual machine stack at g_pEngine->m_pVM (+0x9c), returning error code -100 (0xffffff9c) if either pop fails. Next, it normalizes the tag to lowercase via CExoString::AsLowerCase (je_game_00654320) into a temporary CExoString and queries the global object manager at g_pEngine->m_pSubA0 (+0xa0) via je_game_00424710(sLowerTag, nNth, 0), then destroys the temporary lowercase string (je_render_005a1a50). Finally, it pushes the resulting 32-bit object ID onto the VM stack via je_crt_00694cf0, returning -99 (0xffffff9d) on push failure or 0 on success after destroying sTag. Modders scripting in NWScript can rely on tag lookups being case-insensitive due to the unconditional AsLowerCase() conversion.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
    CExoString AsLowerCase() const;
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* pStr);
    int32_t StackPopInteger(int32_t* pVal);
    int32_t StackPushObject(uint32_t nId);
};

struct CSubA0 {
    uint32_t FindByTag(const CExoString& sTag, int32_t nNth, int32_t nFlag);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;

    CSubA0* GetSubA0() { return m_pSubA0; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommandGetObjectByTag(int32_t nCmdId, int32_t nNumParams);
};

int32_t CScriptCmds::ExecuteCommandGetObjectByTag(int32_t nCmdId, int32_t nNumParams) {
    CExoString sTag;
    int32_t nNth;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    if (!pVM->StackPopString(&sTag) || !pVM->StackPopInteger(&nNth)) {
        return -100;
    }
    uint32_t idObj = g_pEngine->GetSubA0()->FindByTag(sTag.AsLowerCase(), nNth, 0);
    if (!pVM->StackPushObject(idObj)) {
        return -99;
    }
    return 0;
}
