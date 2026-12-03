// Function: je_game_00491020
// Address:  0x00491020 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:26:25.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491020
/*
 * Notes:
 * NWScript virtual machine command handler that queries an area-scoped subsystem by resource reference (CResRef). It pops a string argument sName from the VM stack (returning -100 on stack underflow) and initializes nResult to 0. If g_pEngine->m_pSubA0 (+0xa0), the active area/module returned by GetArea(), and its subsystem pointer at +0x7f0 are all non-null, it constructs a 16-byte CResRef from sName and calls Lookup(res) to compute nResult. Finally it pushes nResult onto the VM stack (returning -99 on push failure, 0 on success).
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

struct CResRef {
    char m_sz[16];
    CResRef(const CExoString& s);
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* psOut);
    int32_t StackPushInteger(int32_t nVal);
};

struct CSub7F0 {
    int32_t Lookup(const CResRef& res);
};

struct CArea {
    char m_pad0[0x7f0];
    CSub7F0* m_pSub7F0;
};

struct CSubA0 {
    CArea* GetArea();
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;
};

extern CEngine* g_pEngine;

struct CServer {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CServer::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    CExoString sName;
    int32_t nResult = 0;
    if (!pVM->StackPopString(&sName)) {
        return -100;
    }
    if (g_pEngine->m_pSubA0 != 0 && g_pEngine->m_pSubA0->GetArea() != 0) {
        CSub7F0* pSub = g_pEngine->m_pSubA0->GetArea()->m_pSub7F0;
        if (pSub != 0) {
            CResRef res(sName);
            nResult = pSub->Lookup(res);
        }
    }
    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
