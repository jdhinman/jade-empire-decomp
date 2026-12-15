// Function: je_game_005080b0
// Address:  0x005080b0 (580 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:22:09.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005080b0
/*
 * Notes:
 * CEffectListHandler::OnPulseEffectTransformed (ceffectlisthandlereffects.cpp) handles periodic pulse updates for transformation effects on a CGameObject target in Jade Empire's Aurora effect system.
 * 
 * Parameters & Key Offsets:
 * - pTarget (CGameObject*): validated non-null and checked via virtual AsCreature() (vtable +0x18). On CCreature, m_id08 (+0x08) holds the creator object ID and virtual GetStats() (vtable +0x13c) returns CCreatureStats whose m_nId1C (+0x1c) provides the stat object ID.
 * - pEffect (CGameEffect*): m_nFlags0A (+0x0a, bit 0x20 set on spawned pulse effect), m_fDuration (+0x0c, checked against -1.0f via inline GetDuration()), m_nRowD8 (+0xd8, 2DA row index into table 0x41), and m_nFieldFC (+0xfc, set to 1 on the spawned effect).
 * 
 * Algorithm & Side Effects:
 * Defaults to returning g_nEffectError (0x6f4e74, value 1). If pTarget is not a creature or pEffect is null, returns g_nEffectError. If pEffect->GetDuration() != -1.0f, returns g_nEffectSuccess (0x6f4e70, value 0). Otherwise queries 2DA table 0x41 at row m_nRowD8 for column "OnlyCheckForRemove"; if <= 0, reads GetInt(0) (effect tag) and GetInt(1) (int param), creates a new effect via CRulesManager::CreateEffect (logging an assert on null at line 0x7ae), flags it (+0x0a |= 0x20, +0xfc = 1), binds int 0, object ID 0, and creator, then calls CCreature::ApplyEffect. Next queries column "Stat"; if <= -1 returns g_nEffectError; if HasStyle(nStyleId) > 0 returns g_nEffectSuccess; otherwise triggers feedback effects 0x2a and 0x60 (duration 2.0f) and returns g_nEffectError.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /EHsc) uses an inline GetDuration() getter so float comparison against -1.0f emits fld/fld/fucompp rather than integer bit-pattern cmp. Writing the early return `if (nStyleId <= -1) return nResult;` increases nResult's reference weight so its spill slot lands at [esp+0x10] and nInt1 at [esp+0x14], matching all 179 instructions and stack_delta == 0.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* szText);
    ~CExoString();
};

class C2DATable {
public:
    void GetINTEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

class C2DAManager {
public:
    C2DATable* GetTable(int32_t nTableId);
};

class C2DAManagerHolder {
public:
    C2DAManager* m_pManager;
    C2DAManager* GetManager() { return m_pManager; }
};

class CGameEffect {
public:
    uint8_t m_pad00[0x0a];
    uint8_t m_nFlags0A;       // 0x0a
    uint8_t m_pad0B;
    float m_fDuration;        // 0x0c
    float GetDuration() const { return m_fDuration; }
    uint8_t m_pad10[0xc8];
    int32_t m_nRowD8;         // 0xd8
    uint8_t m_padDC[0x20];
    int32_t m_nFieldFC;       // 0xfc

    int32_t GetInt(int32_t nIndex);
    void SetInt(int32_t nIndex, int32_t nValue);
    void SetObjectId(int32_t nIndex, uint32_t nObjId);
    void SetCreator(void* pCreatorId);
};

class CCreatureStats {
public:
    uint8_t m_pad00[0x1c];
    uint32_t m_nId1C;
};

class CCreature {
public:
    uint8_t m_pad04[0x04];
    uint32_t m_id08;

    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B();
    virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B();
    virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V4A(); virtual void V4B();
    virtual void V4C(); virtual void V4D(); virtual void V4E();
    virtual CCreatureStats* GetStats(); // +0x13c (index 79 = 0x4f)

    void ApplyEffect(CGameEffect* pEffect, int32_t nFlag1, int32_t nFlag2);
    int32_t HasStyle(int32_t nStyleId);
    void TriggerFeedbackEffect(int32_t nEffectId, int32_t nFlag, int32_t nParam, float fDuration);
};

class CGameObject {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual CCreature* AsCreature(); // +0x18
};

class CRulesManager {
public:
    CGameEffect* CreateEffect(int32_t nType, int32_t nFlag);
};

class CGameApp {
public:
    uint8_t m_pad00[0xa0];
    CRulesManager* m_pRules;
};

class CAssertLogger {
public:
    void Log(int32_t nLine, const char* szFile, const char* szMsg);
};

class CErrorSystem {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CAssertLogger* m_pLogger;
};

extern C2DAManagerHolder* g_p2DAHolder;
extern CGameApp* g_pGameApp;
extern CErrorSystem* g_pErrorSystem;
extern uint32_t g_nEffectError;
extern uint32_t g_nEffectSuccess;

class CEffectListHandler {
public:
    uint32_t OnPulseEffectTransformed(CGameObject* pTarget, CGameEffect* pEffect);
};

uint32_t CEffectListHandler::OnPulseEffectTransformed(CGameObject* pTarget, CGameEffect* pEffect) {
    uint32_t nResult = g_nEffectError;
    if (pTarget == 0 || pTarget->AsCreature() == 0) {
        return nResult;
    }

    if (pEffect != 0) {
        if (pEffect->GetDuration() == -1.0f) {
            CCreature* pCreature = pTarget->AsCreature();
            int32_t nRow = pEffect->m_nRowD8;
            int32_t nFlag = 0;
            g_p2DAHolder->GetManager()->GetTable(0x41)->GetINTEntry(nRow, "OnlyCheckForRemove", &nFlag);

            if (nFlag <= 0) {
                int32_t nInt0 = pEffect->GetInt(0);
                int32_t nInt1 = pEffect->GetInt(1);
                CGameEffect* pNewEff = g_pGameApp->m_pRules->CreateEffect(nInt0, 0);
                if (pNewEff == 0) {
                    g_pErrorSystem->m_pLogger->Log(0x7ae, ".\\ceffectlisthandlereffects.cpp", "Bad effect tag in CGameEffect passed to OnPulseEffectTransformed");
                }
                pNewEff->m_nFlags0A |= 0x20;
                pNewEff->m_nFieldFC = 1;
                pNewEff->SetInt(0, nInt1);
                pNewEff->SetObjectId(0, pCreature->GetStats()->m_nId1C);
                pNewEff->SetCreator(&pCreature->m_id08);
                pCreature->ApplyEffect(pNewEff, 0, 0);
            }

            int32_t nStyleId = -1;
            g_p2DAHolder->GetManager()->GetTable(0x41)->GetINTEntry(nRow, "Stat", &nStyleId);
            if (nStyleId <= -1) {
                return nResult;
            }
            if (pCreature->HasStyle(nStyleId) > 0) {
                return g_nEffectSuccess;
            }
            pCreature->TriggerFeedbackEffect(0x2a, 1, 1, 2.0f);
            pCreature->TriggerFeedbackEffect(0x60, 1, nStyleId, 2.0f);
            return nResult;
        }
        return g_nEffectSuccess;
    }

    return nResult;
}
