// Function: je_game_00506db0
// Address:  0x00506db0 (673 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T22:09:54.322Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00506db0
/*
 * Notes:
 * Effect handler callback invoked when applying a secondary 2DA-driven status effect to a target CNWSObject. After validating that the target object resolves to a non-null CNWSCreature via AsCreature() and that the incoming CEffect pointer is valid, the handler queries 2DA table 0x44 using the effect row index at CEffect+0xD8 and compares a creature property lookup in 2DA table 0x3 against column c1 of the effect row. It also performs a uniform random roll ((float)rand() * (1/32768.0f) <= 0.5f) that can suppress the primary application branch. When the roll succeeds and the engine configuration flag at CConfig+0xD4 is enabled, it reads column c2 and, if positive, stores the value at CNWSCreature+0x4D0 and notifies the sub-object at CNWSCreature+0x524. Finally, it resolves an effect count (default 1, or overridden by column c3 when active) and, if positive, constructs a type-0x20 follow-up CEffect via CArea::CreateEffect, copies owner ID, flag bit 0x20 at +0x0A, and metadata fields at +0x1C/+0xEC, and applies it to the creature. Modders can tune the trigger conditions, secondary stat update, and spawned effect parameters by editing the corresponding rows and columns in 2DA table 0x44.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" {
    int32_t __cdecl rand();
}

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct C2DA {
    void GetINTEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

struct C2DAMgr {
    C2DA* Get2DA(int32_t nId);
};

struct CRules {
    C2DAMgr* m_p2DAMgr;
};

extern CRules* g_pRules;
extern int32_t g_nRetVal;

struct CObjectId {
    uint32_t m_id;
};

struct CEffect {
    uint8_t m_pad0[0x0a];
    uint8_t m_bFlags0a;
    uint8_t m_pad1[0x1c - 0x0b];
    int32_t m_n1c;
    uint8_t m_pad2[0xd8 - 0x20];
    int32_t m_nRow;
    uint8_t m_pad3[0xec - 0xdc];
    int32_t m_nec;

    void SetOwner(CObjectId* pId);
};

struct CArea {
    CEffect* CreateEffect(int32_t nType, int32_t nCount);
};

struct CConfig {
    uint8_t m_pad[0xd4];
    int32_t m_bEnabled;
};

struct CEngineHolder {
    uint8_t m_pad0[0xa0];
    CArea* m_pArea;
    uint8_t m_pad1[0xb8 - 0xa4];
    CConfig* m_pCfg;

    CConfig* GetCfg() { return m_pCfg; }
};

extern CEngineHolder* g_pEngine;

struct CSub524 {
    void OnUpdate(int32_t nVal);
};

struct CNWSCreature {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();

    uint32_t m_n04;
    CObjectId m_id;
    uint8_t m_pad0[0x4d0 - 0x0c];
    int32_t m_n4d0;
    uint8_t m_pad1[0x524 - 0x4d4];
    CSub524* m_p524;

    int32_t GetVal();
    int32_t GetData(int32_t nIdx);
    void ApplyEffect(CEffect* pEff, int32_t a, int32_t b);
};

struct CNWSObject {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14();
    virtual CNWSCreature* AsCreature();
};

struct CEffectHandler {
    int32_t OnApplyEffect(CNWSObject* pObj, CEffect* pEffect, int32_t bFlag);
};

int32_t CEffectHandler::OnApplyEffect(CNWSObject* pObj, CEffect* pEffect, int32_t bFlag) {
    int32_t nRet = g_nRetVal;
    if (pObj == 0 || pObj->AsCreature() == 0) {
        return nRet;
    }
    if (pEffect != 0) {
        CNWSCreature* pCreature = pObj->AsCreature();
        int32_t nRow = pEffect->m_nRow;
        C2DA* p2DA = g_pRules->m_p2DAMgr->Get2DA(0x44);

        int32_t bApply = 1;
        int32_t nCreatureVal = pCreature->GetVal();
        int32_t nVal1 = 0;
        {
            CExoString sCol0("c0");
            C2DAMgr* pMgr = g_pRules->m_p2DAMgr;
            pMgr->Get2DA(0x3)->GetINTEntry(nCreatureVal, sCol0, &nVal1);
        }

        int32_t nVal2 = 0;
        {
            CExoString sCol1("c1");
            p2DA->GetINTEntry(nRow, sCol1, &nVal2);
        }

        if (nVal1 != nVal2) {
            bApply = 0;
        }
        if ((float)rand() * 0.000030517578f <= 0.5f) {
            bApply = 0;
        }

        if (bApply != 0 && g_pEngine->GetCfg()->m_bEnabled != 0) {
            int32_t nVal3 = 0;
            {
                CExoString sCol2("c2");
                p2DA->GetINTEntry(nRow, sCol2, &nVal3);
            }
            if (nVal3 > 0) {
                pCreature->m_n4d0 = nVal3;
                CSub524* pSub = pCreature->m_p524;
                pSub->OnUpdate(pCreature->GetData(0));
            }
        }

        int32_t nCount = 1;
        if (bApply != 0) {
            CExoString sCol3("c3");
            p2DA->GetINTEntry(nRow, sCol3, &nCount);
        }
        if (nCount > 0) {
            CArea* pArea = g_pEngine->m_pArea;
            CEffect* pNewEff = pArea->CreateEffect(0x20, nCount);
            pNewEff->SetOwner(&pCreature->m_id);
            pNewEff->m_bFlags0a |= 0x20;
            pNewEff->m_n1c = pEffect->m_n1c;
            pNewEff->m_nec = pEffect->m_nec;
            pCreature->ApplyEffect(pNewEff, 0, 0);
        }
        return nRet;
    }

    return nRet;
}
