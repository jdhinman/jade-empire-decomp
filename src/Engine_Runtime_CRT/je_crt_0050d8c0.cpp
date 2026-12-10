// Function: je_crt_0050d8c0
// Address:  0x0050d8c0 (1839 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:03:50.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050d8c0
/*
 * Notes:
 * CEffectHandler::OnApplyStyleEffect applies a combat style/status effect defined by 2DA table 0x0e to a target creature. It takes three stack parameters (pTarget, pEffect, and an unused flag) and returns g_nEffectResultFail (1) or g_nEffectResultSuccess (0).
 * 
 * Algorithm & Struct Offsets:
 * - Entry guards verify pTarget != 0, pTarget->AsCreature() (vtable +0x18) != 0, pEffect != 0, pEffect->m_nEffectRow (+0xd8) > 0, and !pCreature->HasState(0x19, nRow).
 * - Looks up 2DA table 0x0e via g_pRulesManager->m_p2daManager->GetTable(0x0e), reads float column 2 into pEffect->m_fDuration (+0xc8), and resolves the creator creature via g_pGameApp->m_pObjectManager (+0xa0)->GetCreature(pEffect->m_idCreator +0x18). If found and FindStyleIndex(pEffect->m_nStyleId +0x1c) >= 0, fetches CStyleEntry* from pCreator->m_aStyles (+0x464).
 * - Loops i = 0..3 over 2DA columns i+3; for each positive sub-effect, stores it in pEffect slot i+1, selects state ID 0xb..0xe and modifier float from CStyleEntry (+0x28..+0x34, defaulting to 0.0f if pStyleEntry is null) via a 4-entry jump-table switch, calls pCreature->ApplyState(nStateId, 1, nRow, 2.0f), and records the modifier in pEffect float slot 0.
 * - Reads column 7 or 8 (depending on IsSecondaryGender) to trigger feedback via __cdecl TriggerEffectFeedback passing CGameObjectId (pCreature +0x08) by value with an inline self-assignment-checked copy constructor, applies column 0xd via ApplySpecialModifier, applies state 0x19, and for positive column 0xe applies that state plus state 0x3a on non-player creatures (toggling m_bFlag684 +0x684), updates combat state, and sets pCreature->m_pAnimController (+0x358)->SetFloat(-1.0f).
 * - Finally, if IsLocalPlayer() or temporary CVfxManager().CanPlayEffect() succeeds and pEffect->AttachToObject(pTarget) succeeds, reads column 0xf (nVfxId): on the local player, adds an icon to HUD panel 0x21 (g_pGameApp->m_pGuiManager +0xb4) and stores nVfxId in pEffect->m_nVfxHandle (+0xf8); otherwise spawns a world VFX via CVfxManager().PlayVfx(pCreature, 0xc, nVfxId).
 * 
 * Compiler Codegen Notes:
 * - SEH frame (sub esp, 0x1c) manages two temporary CVfxManager instances with inline empty virtual destructors (one guarded by a conditional-init flag inside the || expression, one in the else branch).
 * - Inline GetCreatorId()/GetStyleId() getters, a local CObjectManager* pObjMgr, and a local int32_t bIsLocal reproduce the exact register phase, 16-byte loop alignment, and cmp eax, ebp comparison for a 313/313 exact match.
 */

struct C2daTable {
    int32_t GetFloatValue(int32_t nRow, int32_t nCol, float* pOut);
    int32_t GetIntValue(int32_t nRow, int32_t nCol, int32_t* pOut);
};

struct C2daManager {
    C2daTable* GetTable(int32_t nTableId);
};

struct CRulesManager {
    C2daManager* m_p2daManager; // +0x00
};

extern CRulesManager* g_pRulesManager;

struct CGameObjectId {
    uint32_t m_nId;

    inline CGameObjectId(const CGameObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CStyleEntry {
    unsigned char m_pad00[0x28];
    float m_fMod0; // +0x28
    float m_fMod1; // +0x2c
    float m_fMod2; // +0x30
    float m_fMod3; // +0x34
};

struct CStyleArray {
    CStyleEntry*& operator[](int32_t nIndex);
};

struct CAnimController {
    void SetFloat(float fVal);
};

struct CPlayerCreature;

struct CCreature {
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual CPlayerCreature* AsPlayer(); // +0x28

    unsigned char m_pad04[0x04];
    CGameObjectId m_idSelf; // +0x08
    unsigned char m_pad0c[0x34c];
    CAnimController* m_pAnimController; // +0x358
    unsigned char m_pad35c[0x108];
    CStyleArray m_aStyles; // +0x464
    unsigned char m_pad465[0x21f];
    int32_t m_bFlag684; // +0x684

    int32_t HasState(int32_t nStateId, int32_t nRow);
    int32_t FindStyleIndex(int32_t nStyleId);
    void ApplyState(int32_t nStateId, int32_t bFlag, int32_t nRow, float fVal);
    int32_t IsSecondaryGender();
    void ApplySpecialModifier(int32_t nVal);
    void UpdateCombatState();
    int32_t IsLocalPlayer();
};

struct CGameObject {
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual CCreature* AsCreature(); // +0x18
};

struct CGameEffect {
    unsigned char m_pad00[0x18];
    CGameObjectId m_idCreator; // +0x18
    int32_t m_nStyleId;        // +0x1c
    unsigned char m_pad20[0xa8];
    float m_fDuration;         // +0xc8
    unsigned char m_padcc[0x0c];
    int32_t m_nEffectRow;      // +0xd8
    unsigned char m_paddc[0x1c];
    int32_t m_nVfxHandle;      // +0xf8

    inline const CGameObjectId& GetCreatorId() const { return m_idCreator; }
    inline int32_t GetStyleId() const { return m_nStyleId; }
    void SetInteger(int32_t nIndex, int32_t nValue);
    void SetFloat(int32_t nIndex, float fValue);
    int32_t AttachToObject(CGameObject* pTarget);
};

struct CObjectManager {
    CCreature* GetCreature(const CGameObjectId& idObj);
};

struct CGuiHudPanel {
    void AddEffectIcon(int32_t nVfxId, int32_t bFlag);
};

struct CGuiManager {
    CGuiHudPanel* GetPanel(int32_t nPanelId);
};

struct CGameApplication {
    unsigned char m_pad00[0xa0];
    CObjectManager* m_pObjectManager; // +0xa0
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;       // +0xb4
};

extern CGameApplication* g_pGameApp;
extern int32_t g_nEffectResultSuccess;
extern int32_t g_nEffectResultFail;

extern "C" void TriggerEffectFeedback(
    int32_t nFeedbackId,
    CGameObjectId idTarget,
    int32_t bFlag1,
    int32_t nParam2,
    int32_t bFlag3,
    int32_t nParam4,
    int32_t bFlag5
);

struct CVfxManager {
    inline CVfxManager() {}
    virtual ~CVfxManager() {}

    int32_t CanPlayEffect(const CGameObjectId& idCreator, const CGameObjectId& idTarget);
    int32_t PlayVfx(CCreature* pCreature, int32_t nSlot, int32_t nVfxId);
};

struct CEffectHandler {
    int32_t OnApplyStyleEffect(CGameObject* pTarget, CGameEffect* pEffect, int32_t bUnused);
};

int32_t CEffectHandler::OnApplyStyleEffect(CGameObject* pTarget, CGameEffect* pEffect, int32_t bUnused) {
    int32_t nResult = g_nEffectResultFail;
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        CCreature* pCreature = pTarget->AsCreature();
        int32_t nRow = pEffect->m_nEffectRow;
        if (nRow > 0 && pCreature->HasState(0x19, nRow) == 0) {

    float fDuration = 0.0f;
    C2daTable* pTable = g_pRulesManager->m_p2daManager->GetTable(0x0e);
    pTable->GetFloatValue(nRow, 2, &fDuration);
    pEffect->m_fDuration = fDuration;

    CStyleEntry* pStyleEntry = 0;
    CObjectManager* pObjMgr = g_pGameApp->m_pObjectManager;
    CCreature* pCreator = pObjMgr->GetCreature(pEffect->GetCreatorId());
    if (pCreator != 0) {
        int32_t nStyleIdx = pCreator->FindStyleIndex(pEffect->GetStyleId());
        if (nStyleIdx >= 0) {
            pStyleEntry = pCreator->m_aStyles[nStyleIdx];
        }
    }

    for (int32_t i = 0; i < 4; i++) {
        int32_t nSubEffect = 0;
        pTable->GetIntValue(nRow, i + 3, &nSubEffect);
        if (nSubEffect > 0) {
            pEffect->SetInteger(i + 1, nSubEffect);
            int32_t nStateId = 0;
            float fModifier = 1.0f;
            switch (i) {
                case 0:
                    nStateId = 0xb;
                    fModifier = (pStyleEntry != 0) ? pStyleEntry->m_fMod0 : 0.0f;
                    break;
                case 1:
                    nStateId = 0xc;
                    fModifier = (pStyleEntry != 0) ? pStyleEntry->m_fMod1 : 0.0f;
                    break;
                case 2:
                    nStateId = 0xd;
                    fModifier = (pStyleEntry != 0) ? pStyleEntry->m_fMod2 : 0.0f;
                    break;
                case 3:
                    nStateId = 0xe;
                    fModifier = (pStyleEntry != 0) ? pStyleEntry->m_fMod3 : 0.0f;
                    break;
            }
            pCreature->ApplyState(nStateId, 1, nRow, 2.0f);
            pEffect->SetFloat(0, fModifier);
        }
    }

    int32_t nFeedbackId = 0;
    int32_t nFeedbackCol = 7;
    if (pCreature->IsSecondaryGender() != 0) {
        nFeedbackCol = 8;
    }
    pTable->GetIntValue(nRow, nFeedbackCol, &nFeedbackId);
    if (nFeedbackId > 0) {
        TriggerEffectFeedback(nFeedbackId, pCreature->m_idSelf, 1, -2, 1, 0, 1);
    }

    int32_t nSpecialVal = 0;
    pTable->GetIntValue(nRow, 0xd, &nSpecialVal);
    if (nSpecialVal > 0) {
        pCreature->ApplySpecialModifier(nSpecialVal);
    }

    pCreature->ApplyState(0x19, 1, nRow, 2.0f);

    int32_t nExtraState = 0;
    pTable->GetIntValue(nRow, 0xe, &nExtraState);
    if (nExtraState > 0) {
        pCreature->ApplyState(nExtraState, 1, nRow, 2.0f);
        if (pCreature->AsPlayer() == 0) {
            pCreature->m_bFlag684 = 0;
            pCreature->ApplyState(0x3a, 1, nRow, 2.0f);
            pCreature->m_bFlag684 = 1;
        }
        pCreature->UpdateCombatState();
        pCreature->m_pAnimController->SetFloat(-1.0f);
    }

    int32_t bIsLocal = pCreature->IsLocalPlayer();
    if (bIsLocal != 0 || CVfxManager().CanPlayEffect(pEffect->m_idCreator, pCreature->m_idSelf) != 0) {
        if (pEffect->AttachToObject(pTarget) != 0) {
            int32_t nVfxId = 0;
            pTable->GetIntValue(nRow, 0xf, &nVfxId);
            if (pCreature->IsLocalPlayer() != 0) {
                if (g_pGameApp->m_pGuiManager->GetPanel(0x21) != 0) {
                    CGuiHudPanel* pPanel = g_pGameApp->m_pGuiManager->GetPanel(0x21);
                    pPanel->AddEffectIcon(nVfxId, 1);
                    pEffect->m_nVfxHandle = nVfxId;
                }
            } else {
                pEffect->m_nVfxHandle = CVfxManager().PlayVfx(pCreature, 0xc, nVfxId);
            }
        }
    }

    nResult = g_nEffectResultSuccess;
        }
    }
    return nResult;
}
