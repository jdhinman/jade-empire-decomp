// Function: je_game_00497a70
// Address:  0x00497a70 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:25:27.541Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497a70
/*
 * Notes:
 * CScriptCmds::ExecuteCommand (0x00497a70, 242 bytes) is an NWScript command handler (ret 0x8) closely paralleling 0x00490520. It caches g_pEngine->m_pVM (+0x9c) before default-constructing a 12-byte CExoString sName (EH state 0), pops a string argument via StackPopString (0x00694af0) returning -100 (0xffffff9c) on error, and checks whether g_pEngine->m_pSubA0 (+0xa0) and GetArea() (0x004246d0) are non-null. When an area is active, it converts sName to a 16-byte CResRef (0x00656be0, triggering the MSVC /GS security cookie) and queries GetArea()->Lookup2(resRef) (0x004b4fa0). Finally it pushes the integer result via StackPushInteger (0x00694940), destroys sName, and returns -99 (0xffffff9d) on push failure or 0 on success. Modders querying area state through this script command must ensure the resource reference string does not exceed 16 characters.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
};

struct CResRef {
    char m_szResRef[16];
    CResRef(const CExoString& sName);
};

struct CArea {
    int32_t Lookup2(const CResRef& resRef);
};

struct CSubA0 {
    CArea* GetArea();
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* pOut);
    int32_t StackPushInteger(int32_t nVal);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;

    CVirtualMachine* GetVM() { return m_pVM; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->GetVM();
    int32_t nResult = 0;
    CExoString sName;
    if (!pVM->StackPopString(&sName)) {
        return -100;
    }
    if (g_pEngine->m_pSubA0 != 0 && g_pEngine->m_pSubA0->GetArea() != 0) {
        CResRef resRef(sName);
        CSubA0* pSub = g_pEngine->m_pSubA0;
        nResult = pSub->GetArea()->Lookup2(resRef);
    }
    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
