// Function: je_game_0048f4c0
// Address:  0x0048f4c0 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:12:04.130Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f4c0
/*
 * Notes:
 * CScriptCmds::ExecuteCommandObjectToString (0x0048f4c0, 244 bytes) is an NWScript command handler (ret 0x8) implementing ObjectToString(). It pops a 32-bit object ID from g_pEngine->m_pVM (+0x9c) via StackPopObject (0x00694ca0), returning -100 (0xffffff9c) if the stack pop fails. On success it default-constructs a 12-byte CExoString sFormatted (EH state 0), formats the object ID via varargs CExoString::Format (0x00653fc0), extracts its C-string buffer via CStr() (0x00653f10), and passes it to g_pEngine->m_pVM->StackPushString (0x00694b40) which implicitly constructs a temporary CExoString under EH state 1. It saves !result into bl before destroying the temporary string and returns -99 (0xffffff9d) on push failure or 0 on success. Modders formatting or debugging NWScript object IDs can rely on this handler for the canonical hex string representation.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    CExoString(const char* szVal);
    ~CExoString();
    const char* CStr();
    void __cdecl Format(const char* szFmt, ...);
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pOut);
    int32_t StackPushString(const CExoString& sVal);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;

    CVirtualMachine* GetVM() { return m_pVM; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommandObjectToString(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommandObjectToString(int32_t nCmd, int32_t nParams) {
    uint32_t oid;
    CVirtualMachine* pVM = g_pEngine->GetVM();
    if (!pVM->StackPopObject(&oid)) {
        return -100;
    }
    CExoString sFormatted;
    sFormatted.Format("%08x", oid);
    if (!g_pEngine->GetVM()->StackPushString(sFormatted.CStr())) {
        return -99;
    }
    return 0;
}
