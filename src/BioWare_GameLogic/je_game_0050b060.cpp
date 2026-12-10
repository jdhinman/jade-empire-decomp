// Function: je_game_0050b060
// Address:  0x0050b060 (343 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:17:25.179Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050b060
/*
 * Notes:
 * CEffectListHandler::OnApplySupportAura handles application of a henchman/follower support aura effect by validating target eligibility and populating the effect's duration, parameters, integer modifiers, and visual effect from 2DA table 0x56.
 * 
 * Signature & Parameters:
 * - this (ECX): CEffectListHandler* (unused).
 * - pTarget (esp+0x04): CGameObject* target object, downcast to CCreature* via virtual slot +0x18 (AsCreature).
 * - pEffect (esp+0x08): CGameEffect* holding m_fDuration (+0x0c), m_nCreatorId (+0x18), m_fParam (+0xc8), and m_nTableRow (+0xd8).
 * - bLoadingGame (esp+0x0c): Unused flag parameter retained by the effect handler table ABI.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = g_nEffectRemove (value 1). Returns early if pTarget, pTarget->AsCreature(), or pEffect is null.
 * 2. If pCreature is a player (virtual slot +0x28 AsPlayerCreature() non-null), verifies that the player's active henchman ID (GetActiveHenchmanId(), returned as a non-POD 4-byte CObjectId) matches pEffect->m_nCreatorId.
 * 3. Confirms the creature is alive (IsDeadOrDying() == 0) and nRow = pEffect->m_nTableRow > 0.
 * 4. Fetches 2DA table 0x56 via g_pRules->m_p2DArrays->Get2DA(0x56), reads float columns 1 and 2 into pEffect->m_fDuration and pEffect->m_fParam, loops i = 0..3 reading integer columns i+3 and calling pEffect->SetInteger(i + 1, nVal) for positive values, and reads column 14 to call pCreature->ApplyVisualEffect(nVfx, 1, nRow, 2.0f) when positive.
 * 5. Sets nResult = g_nEffectKeep (value 0) and returns nResult.
 * 
 * Codegen Details:
 * Combining the initial null-check early return with nested inner guards and a 0-based 4-iteration loop triggers MSVC 7.1 /G7 to push ebp at L1, overlap fVal1/fVal2 onto dead argument slots [esp+0x24]/[esp+0x28], spill the loop countdown to [esp+0x14], and unify the single exit epilogue.
 */

class CObjectId {
public:
    unsigned long m_nId;
    CObjectId() : m_nId(0xFFFFFFFF) {}
    CObjectId(const CObjectId& other) : m_nId(other.m_nId) {}
};

class C2DA {
public:
    int GetFLOATEntry(int nRow, int nCol, float* pOut);
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

class C2DArrays {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DArrays* m_p2DArrays;
};

extern CRules* g_pRules;
extern int g_nEffectKeep;
extern int g_nEffectRemove;

class CGameEffect {
public:
    int m_nPad0[3];
    float m_fDuration;
    int m_nPad10[2];
    unsigned long m_nCreatorId;
    int m_nPad1c[43];
    float m_fParam;
    int m_nPadcc[3];
    int m_nTableRow;

    void SetInteger(int nIndex, int nValue);
};

class CPlayerCreature {
public:
    CObjectId GetActiveHenchmanId();
};

class CCreature {
public:
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual void Method18();
    virtual void Method1c();
    virtual void Method20();
    virtual void Method24();
    virtual CPlayerCreature* AsPlayerCreature();

    int IsDeadOrDying();
    void ApplyVisualEffect(int nVfxId, int bParam, int nRow, float fScale);
};

class CGameObject {
public:
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual CCreature* AsCreature();
};

class CEffectListHandler {
public:
    int OnApplySupportAura(CGameObject* pTarget, CGameEffect* pEffect, int bLoadingGame);
};

int CEffectListHandler::OnApplySupportAura(CGameObject* pTarget, CGameEffect* pEffect, int bLoadingGame) {
    int nResult = g_nEffectRemove;
    if (pTarget == 0 || pTarget->AsCreature() == 0 || pEffect == 0) {
        return nResult;
    }
    CCreature* pCreature = pTarget->AsCreature();
    if (pCreature->AsPlayerCreature() == 0 ||
        pCreature->AsPlayerCreature()->GetActiveHenchmanId().m_nId == pEffect->m_nCreatorId) {
        if (pCreature->IsDeadOrDying() == 0) {
            int nRow = pEffect->m_nTableRow;
            if (nRow > 0) {
                float fVal1 = 0.0f;
                float fVal2 = 0.0f;
                C2DA* p2DA = g_pRules->m_p2DArrays->Get2DA(0x56);
                p2DA->GetFLOATEntry(nRow, 1, &fVal1);
                p2DA->GetFLOATEntry(nRow, 2, &fVal2);
                pEffect->m_fDuration = fVal1;
                pEffect->m_fParam = fVal2;

                for (int i = 0; i < 4; i++) {
                    int nVal = 0;
                    p2DA->GetINTEntry(nRow, i + 3, &nVal);
                    if (nVal > 0) {
                        pEffect->SetInteger(i + 1, nVal);
                    }
                }

                int nVfx = 0;
                p2DA->GetINTEntry(nRow, 14, &nVfx);
                if (nVfx > 0) {
                    pCreature->ApplyVisualEffect(nVfx, 1, nRow, 2.0f);
                }
                nResult = g_nEffectKeep;
            }
        }
    }
    return nResult;
}
