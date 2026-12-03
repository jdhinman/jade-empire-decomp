// Function: je_game_004880d0
// Address:  0x004880d0 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:24:31.475Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004880d0
/*
 * Notes:
 * BioWare game-logic resource lookup routine. Takes an integer key reference, resolves it through a provider Find call, then fetches a 16-byte result record through the resource source with mode flags 1 and 0 after clearing the source ready flag. The result is copy-constructed into a 12-byte key object and passed to provider Verify. Returns 0 on success, -100 when the initial Find fails (key not found), -99 when Verify rejects the fetched record. The two stack args are unused. The nested SEH unwinding covers the result and key objects with byte-level try-level tracking for the inner copy. Useful pattern reference for other Find-Fetch-Verify lookup siblings in BioWare_GameLogic such as 00490520 which shares the same callee family and error codes.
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
