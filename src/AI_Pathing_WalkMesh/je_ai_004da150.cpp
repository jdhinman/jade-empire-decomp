// Function: je_ai_004da150
// Address:  0x004da150 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:14:11.521Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da150
/*
 * Notes:
 * CAI::TryStart attempts to open a conversation through the manager at +0x74. Inputs are four stack dwords plus the owner pointer at +0. If the manager is missing the function returns 0 and leaves AI state unchanged. If Init succeeds the function returns 1 and keeps the manager. If Init fails, the same teardown as HandleResponse runs: Cleanup(owner), +0x7c and +0x80 cleared, +0x84 set to -1, +0x88 cleared, manager Close(1), and +0x74 nulled, then returns 1. Callers 0x0044cff0 and 0x0044fd70 rely on the 0/1 result. The -1 sentinel at +0x84 is the unset conversation handle; skipping the Close call leaks the manager object.
 */

struct CMgr {
    virtual void Close(int mode);
    int Init(int a, int* pOwner, int b, int c, int d);
    void Cleanup(int* pOwner);
};

struct CAI {
    int* m_pOwner;
    char m_pad04[0x70];
    CMgr* m_pMgr;
    char m_pad78[0x04];
    int m_nField7C;
    int m_nField80;
    int m_nField84;
    int m_nField88;

    int TryStart(int a, int b, int c, int d);
};

int CAI::TryStart(int a, int b, int c, int d)
{
    CMgr* pMgr = m_pMgr;
    if (pMgr == 0)
        return 0;
    int d_ = d;
    int c_ = c;
    int b_ = b;
    int* pOwner = m_pOwner;
    int a_ = a;
    if (pMgr->Init(a_, pOwner, b_, c_, d_) != 0)
        return 1;
    if (m_pMgr == 0)
        return 1;
    m_pMgr->Cleanup(m_pOwner);
    pMgr = m_pMgr;
    m_nField7C = 0;
    m_nField80 = 0;
    m_nField84 = -1;
    m_nField88 = 0;
    if (pMgr != 0)
        pMgr->Close(1);
    m_pMgr = 0;
    return 1;
}
