// Function: je_game_00509c40
// Address:  0x00509c40 (679 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T22:03:02.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509c40
/*
 * Notes:
 * CEffectHandler::OnApplyKnockback applies a knockback/stagger combat effect to a target CNWSCreature. After confirming that the target object, its CNWSCreature interface (vtable +0x18), and the effect pointer are non-null, it updates the low 3 subtype bits of the effect flags word at offset 0xa with the global subtype constant and reads a float parameter from 2DA table 0x40 using the effect row ID at offset 0xd8, storing it into effect offset 0xc. It then queries 2DA table 0x12 using the creature row ID (vtable +0x11c) to check whether knockback is permitted; if permitted and the creature does not have state 0x48 active, it resolves the creator creature via the active area manager. When the creator exists, it computes the normalized direction vector from the target to the creator, turns the target toward the creator at 360 deg/s, looks up the knockback action ID from 2DA table 0x40, clears the creature action manager at offset 0x358, enqueues a 64-byte CAction (type 0xb at +0x20), and plays animations 0x1b and 0x2f at 2.0f speed.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct CVector {
    float x, y, z;
};

CVector* __cdecl VecSub(CVector* pOut, const CVector* a, const CVector* b);
CVector* __cdecl VecNorm(CVector* pOut, const CVector* v);

struct CTransform {
    uint32_t m_n00;
    CVector m_vPos;
};

struct C2DA {
    void GetFLOATEntry(int32_t nRow, const CExoString& sCol, float* pOut);
    void GetINTEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

struct C2DAMgr {
    C2DA* Get2DA(int32_t nId);
};

struct CRules {
    C2DAMgr* m_p2DAMgr;
};

extern CRules* g_pRules;
extern uint16_t g_wSubType;
extern int32_t g_nRetVal;

struct CAction {
    int32_t m_n00;
    uint32_t m_pad0[7];
    int32_t m_n20;
    int32_t m_n24;
    uint32_t m_pad1[6];
    CAction();
};

struct CActionMgr {
    void Clear(int32_t a, int32_t b);
    int32_t AddAction(CAction* pAct, int32_t nFlag);
};

struct CNWSCreature {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6c();
    virtual void Slot70();
    virtual CTransform* GetTransform();
    virtual void Slot78(); virtual void Slot7c();
    virtual void Slot80(); virtual void Slot84(); virtual void Slot88(); virtual void Slot8c();
    virtual void Slot90(); virtual void Slot94(); virtual void Slot98(); virtual void Slot9c();
    virtual void SlotA0(); virtual void SlotA4(); virtual void SlotA8(); virtual void SlotAc();
    virtual void SlotB0(); virtual void SlotB4(); virtual void SlotB8(); virtual void SlotBc();
    virtual void SlotC0(); virtual void SlotC4(); virtual void SlotC8(); virtual void SlotCc();
    virtual void SlotD0(); virtual void SlotD4(); virtual void SlotD8(); virtual void SlotDc();
    virtual void SlotE0(); virtual void SlotE4(); virtual void SlotE8(); virtual void SlotEc();
    virtual void SlotF0(); virtual void SlotF4(); virtual void SlotF8(); virtual void SlotFc();
    virtual void Slot100(); virtual void Slot104(); virtual void Slot108(); virtual void Slot10c();
    virtual void Slot110(); virtual void Slot114(); virtual void Slot118();
    virtual int32_t GetRowId();

    uint32_t m_pad0[213];
    CActionMgr* m_pActionMgr;

    int32_t HasState(int32_t nState);
    void SetFacing(CVector vDir, int32_t a, int32_t b, float fSpeed);
    void PlayAnim(int32_t nAnim, int32_t a, int32_t b, float fSpeed);
};

struct CNWSObject {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14();
    virtual CNWSCreature* AsCreature();
};

struct CEffect {
    uint16_t m_pad0[5];
    uint16_t m_wFlags0a;
    float m_f0c;
    uint32_t m_pad1[50];
    int32_t m_nRow;

    int32_t GetCreatorId(int32_t nIdx);
};

struct CArea {
    CNWSCreature* GetCreatureById(int32_t nId);
};

struct CEngineHolder {
    uint32_t m_pad0[40];
    CArea* m_pArea;
};

extern CEngineHolder* g_pEngine;

struct CEffectHandler {
    int32_t OnApplyKnockback(CNWSObject* pObj, CEffect* pEffect, int32_t bFlag);
};

int32_t CEffectHandler::OnApplyKnockback(CNWSObject* pObj, CEffect* pEffect, int32_t bFlag) {
    if (pObj != 0 && pObj->AsCreature() != 0 && pEffect != 0) {
        CNWSCreature* pCreature = pObj->AsCreature();
        int32_t nRow = pEffect->m_nRow;
        pEffect->m_wFlags0a = (pEffect->m_wFlags0a & 0xfff8) | g_wSubType;

        float fVal = 0.0f;
        {
            CExoString sCol0("c0");
            C2DAMgr* pMgr = g_pRules->m_p2DAMgr;
            pMgr->Get2DA(0x40)->GetFLOATEntry(nRow, sCol0, &fVal);
        }
        pEffect->m_f0c = fVal;

        int32_t nCreatureRow = pCreature->GetRowId();
        int32_t nAllow = 0;
        {
            CExoString sCol1("c1");
            C2DAMgr* pMgr = g_pRules->m_p2DAMgr;
            pMgr->Get2DA(0x12)->GetINTEntry(nCreatureRow, sCol1, &nAllow);
        }
        if (nAllow > 0) {
            int32_t nState = pCreature->HasState(0x48);
            if (nState == 0) {
            CArea* pArea = g_pEngine->m_pArea;
            CNWSCreature* pTarget = pArea->GetCreatureById(pEffect->GetCreatorId(nState));
            if (pTarget != 0) {
                CVector vNorm;
                {
                    CVector vDiff;
                    CTransform* pTrans = pCreature->GetTransform();
                    CTransform* pTargetTrans = pTarget->GetTransform();
                    VecNorm(&vNorm, VecSub(&vDiff, &pTargetTrans->m_vPos, &pTrans->m_vPos));
                }
                pCreature->SetFacing(vNorm, 1, 0, 360.0f);

                int32_t nAnimId = 0;
                {
                    CExoString sCol2("c2");
                    C2DAMgr* pMgr = g_pRules->m_p2DAMgr;
                    pMgr->Get2DA(0x40)->GetINTEntry(nRow, sCol2, &nAnimId);
                }

                pCreature->m_pActionMgr->Clear(0, 0);
                CAction act;
                act.m_n00 = nAnimId;
                act.m_n20 = 0xb;
                act.m_n24 = 0;
                CActionMgr* pActMgr = pCreature->m_pActionMgr;
                if (pActMgr->AddAction(&act, 0)) {
                    pCreature->PlayAnim(0x1b, 1, -1, 2.0f);
                    pCreature->PlayAnim(0x2f, 1, -1, 2.0f);
                }
            }
            }
        }
    }
    return g_nRetVal;
}
