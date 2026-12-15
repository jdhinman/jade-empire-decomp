// Function: je_game_00507ee0
// Address:  0x00507ee0 (457 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:56:59.901Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00507ee0
/*
 * Notes:
 * CGameEffectApplier::OnApplyHeartbeatEffect (BioWare_GameLogic.cpp) initializes a periodic/heartbeat game effect from 2DA table 0x41 when applied to a valid Aurora game object.
 * 
 * Parameters & Layout:
 * - pTarget ([esp+0x4]): target CGameObject*; validated via null check and virtual AsSWObject() (vtable +0x18).
 * - pEffect ([esp+0x8]): CGameEffect* with +0x0c float m_fDuration, +0xc8 float m_fPeriod, +0xd8 int m_n2daRow, and SetInteger(int, int) at 0x50f8a0.
 * - bLoading ([esp+0xc]): unused flag (ret 0xc).
 * - Globals: g_pRules (0x76c928 -> +0x00 C2DArrays*), g_nEffectFailure (0x6f4e74 = 1), g_nEffectSuccess (0x6f4e70 = 0).
 * 
 * Algorithm & Side Effects:
 * Initializes nResult to g_nEffectFailure. If pTarget, pTarget->AsSWObject(), and pEffect are all non-null, it fetches 2DA table 0x41 via 0x65e030 and looks up row pEffect->m_n2daRow. It reads float columns "Duration" and "Period" (0x658480) into fDuration and fPeriod and writes them to pEffect->m_fDuration and pEffect->m_fPeriod. It then reads int column "HeartbeatEffect" (0x658620); if > 0, it stores it in integer slot 0 via SetInteger(0, nHeartbeatEffect), reads "HeartbeatParameter", and stores it in slot 1 via SetInteger(1, nHeartbeatParam). Sets nResult to g_nEffectSuccess and returns.
 * 
 * Codegen:
 * Single-exit nResult hoisted into edi, implicit const char* -> CExoString temporaries (SEH states 0..3), and MSVC's dead-argument slot reuse for fDuration (+0x8) and fPeriod (+0xc) match all 126 instructions and the 0x20 local frame exactly.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocId;

    CExoString();
    CExoString(const char* pText);
    ~CExoString();
};

class C2DA {
public:
    int GetFLOATEntry(int nRow, const CExoString& sColumn, float* pOutValue);
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pOutValue);
};

class C2DArrays {
public:
    C2DA* GetTable(int nTableId);
};

class CRules {
public:
    C2DArrays* m_p2DArrays;
};

extern CRules* g_pRules;
extern int g_nEffectSuccess;
extern int g_nEffectFailure;

class CGameEffect {
public:
    int m_nPad000[3];
    float m_fDuration;
    int m_nPad010[46];
    float m_fPeriod;
    int m_nPad0cc[3];
    int m_n2daRow;

    void SetInteger(int nIndex, int nValue);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual CGameObject* AsSWObject();
};

class CGameEffectApplier {
public:
    int OnApplyHeartbeatEffect(CGameObject* pTarget, CGameEffect* pEffect, int bLoading);
};

int CGameEffectApplier::OnApplyHeartbeatEffect(CGameObject* pTarget, CGameEffect* pEffect, int bLoading) {
    int nResult = g_nEffectFailure;
    if (pTarget != 0 && pTarget->AsSWObject() != 0 && pEffect != 0) {
        int nRow = pEffect->m_n2daRow;
        C2DA* p2DA = g_pRules->m_p2DArrays->GetTable(0x41);

        float fDuration = 0.0f;
        float fPeriod = 0.0f;
        p2DA->GetFLOATEntry(nRow, "Duration", &fDuration);
        p2DA->GetFLOATEntry(nRow, "Period", &fPeriod);
        pEffect->m_fDuration = fDuration;
        pEffect->m_fPeriod = fPeriod;

        int nHeartbeatEffect = 0;
        p2DA->GetINTEntry(nRow, "HeartbeatEffect", &nHeartbeatEffect);
        if (nHeartbeatEffect > 0) {
            pEffect->SetInteger(0, nHeartbeatEffect);
            int nHeartbeatParam = 0;
            p2DA->GetINTEntry(nRow, "HeartbeatParameter", &nHeartbeatParam);
            pEffect->SetInteger(1, nHeartbeatParam);
        }
        nResult = g_nEffectSuccess;
    }
    return nResult;
}
