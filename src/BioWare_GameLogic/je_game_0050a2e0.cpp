// Function: je_game_0050a2e0
// Address:  0x0050a2e0 (265 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:39:47.391Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050a2e0
/*
 * Notes:
 * This effect/combat handler applies a 2DA-driven status or visual effect to a target actor. After checking pObj and casting via virtual slot +0x18 (AsActor), it reads pEff->m_nRowD8 (+0xd8) and queries 2DA table 0x31 (49) via g_p2DARoot->GetMgr()->Get2DA(0x31)->GetINTEntry. It passes the actor 4-byte object ID at +0x08 along with the looked-up integer and 0 to ApplyToId, applies two modifier calls on the actor (flags 0x20 and 0x01, parameter 0, -1, float 2.0f), and if pActor->m_pSub358 (+0x358) is non-null, calls SetVal(-1.0f) before returning the global status constant.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szStr);
    ~CExoString();
};

struct C2DA {
    int32_t GetINTEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

struct C2DAMgr {
    C2DA* Get2DA(int32_t nId);
};

struct C2DARoot {
    C2DAMgr* m_pMgr;

    C2DAMgr* GetMgr() { return m_pMgr; }
};

extern C2DARoot* g_p2DARoot;
extern int32_t g_nStatusOk;

struct CId {
    uint32_t m_nVal;

    CId(const CId& rhs) {
        if (this != &rhs) {
            m_nVal = rhs.m_nVal;
        }
    }
};

extern void __cdecl ApplyToId(CId id, int32_t nVal, int32_t nFlag);

struct CSub358 {
    void SetVal(float fVal);
};

struct CActor {
    char m_pad0[8];
    CId m_id08;
    char m_pad0C[0x358 - 0xc];
    CSub358* m_pSub358;

    void AddMod(int32_t nType, int32_t a2, int32_t a3, float fVal);
};

struct CBaseObj {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CActor* AsActor();
};

struct CEffect {
    char m_pad0[0xd8];
    int32_t m_nRowD8;
};

struct CEffectHandler {
    int32_t OnApply(CBaseObj* pObj, CEffect* pEff);
};

int32_t CEffectHandler::OnApply(CBaseObj* pObj, CEffect* pEff) {
    if (pObj != 0 && pObj->AsActor() != 0) {
        CActor* pActor = pObj->AsActor();
        int32_t nRow = pEff->m_nRowD8;
        int32_t nVal = 0;
        {
            CExoString sCol("Col");
            g_p2DARoot->GetMgr()->Get2DA(0x31)->GetINTEntry(nRow, sCol, &nVal);
        }
        ApplyToId(pActor->m_id08, nVal, 0);
        pActor->AddMod(0x20, 0, -1, 2.0f);
        pActor->AddMod(0x1, 0, -1, 2.0f);
        if (pActor->m_pSub358 != 0) {
            pActor->m_pSub358->SetVal(-1.0f);
        }
    }
    return g_nStatusOk;
}
