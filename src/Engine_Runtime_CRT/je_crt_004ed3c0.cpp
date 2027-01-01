// Function: je_crt_004ed3c0
// Address:  0x004ed3c0 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:10:26.575Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ed3c0
/*
 * Notes:
 * Function at 0x004ed3c0 prepares a combat or dialog object. It writes 1 to this+0x50 and 0 to this+0x54, then calls two helpers on the incoming object pointer. If that object field at +0x12e4 is nonzero, it refreshes party members through g_pApp+0xa0 field +0xac with flag 1 and returns. Otherwise it resolves the current game object through g_pApp holder +0xac field +0x8, allocates a 4-byte helper, constructs it with argument 6, and stores the pointer at this+0x2c. The allocation is guarded by an SEH state store because the constructor may throw. A null allocation stores a null pointer.
 */

#include "je_common.h"

struct CArg {
    uint8_t pad00[0x12e4];
    int m_nFlag;
    void Prep(int n);
    void Finish();
};

struct CParty {
    void Refresh(int n);
};

struct CInner {
    uint8_t pad00[0x8];
    void* m_pObj;
};

struct CHolder {
    uint8_t pad00[0xac];
    CInner* m_pInner;
    CInner* GetInner() { return m_pInner; }
};

struct CGame {
    uint8_t pad00[0xac];
    CParty* m_pParty;
};

struct CObj {
    void Notify();
};

extern CGame* g_pGame;
extern CHolder* g_pHolder;

struct CTiny {
    int m_n;
    CTiny(int n);
};

struct COwner {
    uint8_t pad00[0x2c];
    CTiny* m_pTiny;
    uint8_t pad30[0x50 - 0x30];
    int m_nA;
    int m_nB;
    void sub_004ed3c0(CArg* pArg);
};

void COwner::sub_004ed3c0(CArg* pArg) {
    m_nA = 1;
    m_nB = 0;
    pArg->Prep(0);
    pArg->Finish();
    if (pArg->m_nFlag != 0) {
        g_pGame->m_pParty->Refresh(1);
        return;
    }
    ((CObj*)g_pHolder->GetInner()->m_pObj)->Notify();
    m_pTiny = new CTiny(6);
}
