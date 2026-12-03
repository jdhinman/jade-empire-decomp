// Function: je_crt_0050c660
// Address:  0x0050c660 (245 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:09:52.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050c660
/*
 * Notes:
 * CEffectHandler::OnApply (0x0050c660, 245 bytes) is a __thiscall effect application handler (ret 0x8) taking a target CGameObject* and CEffect*. After checking that pObj, pObj->AsCreature() (vtable +0x18), and pEff are non-null, it reads the 2DA row index from pEff->m_nRowD8 (+0xd8), fetches 2DA table 0xa0 from g_p2DARoot->m_pMgr->Get2DA(0xa0) (0x0065e030), and triggers pCreature->SetAction(0x45, 0, -1, 2.0f) (0x004be030). It then constructs a block-scoped 12-byte CExoString column name (EH state 0) to query an integer entry via GetINTEntry(nRow, sCol, &nVal) (0x00658620). When nVal > 0, it invokes __cdecl ApplyBonus(pCreature->m_oid, nVal, 0) (0x005039c0), passing the creature 4-byte COID (+0x08) by value via its self-checked copy constructor. All paths return g_nEffectResult. Modders editing 2DA table 0xa0 can control whether and what bonus value is applied when this effect triggers.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szVal);
    ~CExoString();
};

struct COID {
    uint32_t m_id;

    COID(const COID& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
    }
};

struct C2DA {
    void GetINTEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

struct C2DAMgr {
    C2DA* Get2DA(int32_t nIndex);
};

struct C2DARoot {
    C2DAMgr* m_pMgr;
};

extern C2DARoot* g_p2DARoot;
extern int32_t g_nEffectResult;

void ApplyBonus(COID oid, int32_t nVal, int32_t nFlag);

struct CCreature {
    int32_t m_nPad00;
    int32_t m_nPad04;
    COID m_oid;

    void SetAction(int32_t nType, int32_t a, int32_t b, float fVal);
};

struct CGameObject {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CCreature* AsCreature();
};

struct CEffect {
    char m_pad0[0xd8];
    int32_t m_nRowD8;
};

struct CEffectHandler {
    int32_t OnApply(CGameObject* pObj, CEffect* pEff);
};

int32_t CEffectHandler::OnApply(CGameObject* pObj, CEffect* pEff) {
    if (pObj != 0 && pObj->AsCreature() != 0 && pEff != 0) {
        CCreature* pCreature = pObj->AsCreature();
        int32_t nRow = pEff->m_nRowD8;
        C2DA* p2DA = g_p2DARoot->m_pMgr->Get2DA(0xa0);
        pCreature->SetAction(0x45, 0, -1, 2.0f);
        int32_t nVal = 0;
        {
            CExoString sCol("col");
            p2DA->GetINTEntry(nRow, sCol, &nVal);
        }
        if (nVal > 0) {
            ApplyBonus(pCreature->m_oid, nVal, 0);
        }
    }
    return g_nEffectResult;
}
