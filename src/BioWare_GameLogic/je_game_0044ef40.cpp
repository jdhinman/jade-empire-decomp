// Function: je_game_0044ef40
// Address:  0x0044ef40 (301 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T16:16:42.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044ef40
/*
 * Notes:
 * CController::DispatchPair resolves two game objects by numeric target ID (oTarget1, oTarget2) via the global app object manager (g_pApp->m_pObjMgr->GetGameObject) and issues area/object actions. First object, when present, receives a forwarded 11-arg DoAction built directly from the caller's stack params (target, CParam20, ints, CString tag ref). Second object, when present, receives a synthetic default action: fresh CParam20(-1,1) with empty tag CString, zero int, and constant flags (1,1,1,1,0). Behavior: no-op when either lookup misses (null check). Edge cases: both targets may alias the same object (double dispatch); tag string 'tag' is a placeholder replaced by callers higher in the chain. For modding: hooking DispatchPair lets you intercept paired-script dispatches (e.g. force actions on both targets, log oTarget IDs, or replace the synthetic second action with custom params). The uint32_t copy-before-call idiom is a compiler artifact of taking the address of a by-value ID for GetGameObject(const uint32_t*); do not add extra copies when reimplementing — one reused local is the faithful pattern.
 */

struct CString0C {
    char* m_sString;
    uint32_t m_nLen;
    uint32_t m_nCap;
    CString0C();
    CString0C(const char* psz);
    ~CString0C();
};

struct CParam20 {
    CString0C m_s00;
    int32_t m_n0C;
    int32_t m_n10;
    CParam20() : m_n0C(-1), m_n10(1) {}
};

struct CGameObject {
    void DoAction(
        const CParam20* a0, int32_t a1, int32_t a2, const CString0C* a3,
        int32_t a4, const int32_t* a5, int32_t a6, int32_t a7,
        int32_t a8, int32_t a9, int32_t a10);
};

struct CObjectMgr {
    CGameObject* GetGameObject(const uint32_t* pOid);
    CGameObject* FindObject(uint32_t oid) {
        return GetGameObject(&oid);
    }
};

struct CApp {
    int32_t m_pad[40];
    CObjectMgr* m_pObjMgr;
};

extern CApp* g_pApp;

struct CController {
    void DispatchPair(
        uint32_t oTarget1,
        const CParam20* a1, int32_t a2, int32_t a3, const CString0C* a4,
        int32_t a5,
        uint32_t oTarget2,
        const int32_t* a7, int32_t a8, int32_t a9, int32_t a10);
};

void CController::DispatchPair(
    uint32_t oTarget1,
    const CParam20* a1, int32_t a2, int32_t a3, const CString0C* a4,
    int32_t a5,
    uint32_t oTarget2,
    const int32_t* a7, int32_t a8, int32_t a9, int32_t a10)
{
    uint32_t t = oTarget1;
    CObjectMgr* pMgr = g_pApp->m_pObjMgr;
    CGameObject* pObj1 = pMgr->GetGameObject(&t);
    if (pObj1) {
        pObj1->DoAction(a1, a2, a3, a4, a5, a7, a8, 1, a9, 1, a10);
    }
    t = oTarget2;
    pMgr = g_pApp->m_pObjMgr;
    CGameObject* pObj2 = pMgr->GetGameObject(&t);
    if (pObj2) {
        int32_t nZero = 0;
        CString0C sTag("tag");
        CParam20 param;
        pObj2->DoAction(&param, -1, 0, &sTag, 0, &nZero, 1, 1, 1, 1, 0);
    }
}
