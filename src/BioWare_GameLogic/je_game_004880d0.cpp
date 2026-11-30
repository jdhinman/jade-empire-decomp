// Function: je_game_004880d0
// Address:  0x004880d0 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-11-30T11:24:31.475Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004880d0
/*
 * Notes:
 * NWScript virtual machine command handler implementing GetStringByStrRef. It pops the integer StrRef from the VM stack (returning VM error -100 on underflow), queries the global TLK table (g_pTlkMgr->m_pTlk) via inline FetchString (which resets flag byte m_b0C at +0x0c and invokes FetchStringImpl(nStrRef, &sOut, 0, 1)) into a 16-byte CExoLocString, copies the resulting string into a 12-byte CExoString, and pushes it back onto the VM stack (returning -99 on push failure, 0 on success). Directly relevant to dialogue, localization, and NWScript TLK string modding.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    CExoString(const CExoString& rhs);
    ~CExoString();
};

struct CExoLocString : public CExoString {
    int32_t m_nStrRef;
};

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pnOut);
    int32_t StackPushString(const CExoString& s);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
};

struct CTlkTable {
    char m_pad0[0x0c];
    uint8_t m_b0C;

    void FetchStringImpl(int32_t nStrRef, CExoLocString* psOut, int32_t nGender, int32_t bFlag);
    void FetchString(int32_t nStrRef, CExoLocString* psOut) {
        m_b0C = 0;
        FetchStringImpl(nStrRef, psOut, 0, 1);
    }
};

struct CTlkMgr {
    char m_pad0[0x10];
    CTlkTable* m_pTlk;
};

extern CEngine* g_pEngine;
extern CTlkMgr* g_pTlkMgr;

struct CServer {
    int32_t ExecuteCommandGetStringByStrRef(int32_t nCmd, int32_t nParams);
};

int32_t CServer::ExecuteCommandGetStringByStrRef(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    int32_t nStrRef;
    if (!pVM->StackPopInteger(&nStrRef)) {
        return -100;
    }
    CExoLocString sOut;
    g_pTlkMgr->m_pTlk->FetchString(nStrRef, &sOut);
    CExoString sCopy(sOut);
    if (!pVM->StackPushString(sCopy)) {
        return -99;
    }
    return 0;
}
