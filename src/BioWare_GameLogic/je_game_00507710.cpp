// Function: je_game_00507710
// Address:  0x00507710 (1092 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:02:44.438Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00507710
/*
 * Notes:
 * CEffectHandler::OnApplyPolymorph(CGameObject* pObject, CGameEffect* pEffect, int nUnused) applies a polymorph/transformation effect to a creature using rows from polymorph 2DA ID 0x2f.
 * 
 * Validation & returns: Returns g_nEffectResultError (1) if pObject is null, pObject->AsCreature() is null, or pEffect is null; otherwise completes the transformation and returns g_nEffectResultOk (0).
 * 
 * Algorithm & side effects:
 * 1. Reads "Duration" (stored to pEffect->m_fDuration at +0x0c) and "Delay" (float) from 2DA 0x2f for row pEffect->m_nPolymorphId (+0xd8).
 * 2. If the creature already has flag 0x2a, reads its existing appearance from m_appearanceHolder (+0x698) component->GetInner()->m_nAppearance (+0x20) and disables animation flag 0x48. Otherwise sets animation controller state flag (vtable +0x28), reads "Appearance" from the 2DA, enables animation flag 0x48, and notifies polymorph start/visuals passing m_oidSelf (+0x08) by value.
 * 3. Reads "VisualEffect" and "StartFlareEffect". When nVisualEffect > 0, creates and activates the visual effect at m_vPosition (+0x44), spawns the flare effect on "Root"/"Root" with zero Vector3 offset, and triggers visual flag 0x10 via a temporary CVisualEffectTrigger.
 * 4. Sets animation flags 0x1d (appearance) and 0x1f (effect integer 1), clears combat style state (+0x358), creates a delayed follow-up effect (type 0x36) via g_pGameServer->m_pEffectFactory (+0xa0) copying creator, polymorph ID, delay, and integers 0..2, marks both effects applied (+0xec = 1), and refreshes creature visuals (+0x550).
 * 
 * Compiler details: MSVC 7.1 (/O2 /EHsc, 0x34-byte frame, 8 SEH states). Parameter slots +0x08/+0x0c are reused for nAppearance/nVisualEffect, and temporary Vector3(0,0,0) shares the 12-byte [esp+0x20] slot with implicit CExoString column temporaries.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CExoString();
    CExoString(const char* pSource);
    ~CExoString();
};

struct CObjectID {
    unsigned int m_nId;

    CObjectID(const CObjectID& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class C2DA {
public:
    int GetFLOATEntry(int nRow, const CExoString& sCol, float* pValue);
    int GetINTEntry(int nRow, const CExoString& sCol, int* pValue);
};

class C2DARepository {
public:
    C2DA* Get2DA(int nId);
};

struct CExoBase {
    C2DARepository* m_p2DARepository;
};

extern CExoBase* g_pExoBase;

class CGameEffect {
public:
    unsigned char m_pad00[0x0c];
    float m_fDuration;
    unsigned char m_pad10[0xc8];
    int m_nPolymorphId;
    unsigned char m_padDC[0x04];
    float m_fDelay;
    unsigned char m_padE4[0x08];
    int m_nAppliedFlag;

    int GetInteger(int nIndex);
    void SetInteger(int nIndex, int nValue);
    void SetCreator(const CObjectID& oid);
};

class CEffectFactory {
public:
    CGameEffect* CreateEffect(int nType, int nSubType);
};

struct CGameServer {
    unsigned char m_pad00[0xa0];
    CEffectFactory* m_pEffectFactory;
};

extern CGameServer* g_pGameServer;

class CCreatureComponentInner {
public:
    unsigned char m_pad00[0x20];
    int m_nAppearance;
};

class CCreatureComponent {
public:
    virtual void Unused0();
    virtual CCreatureComponentInner* GetInner();
};

class CCreatureAppearanceHolder {
public:
    CCreatureComponent* GetComponent();
};

class CCreatureStats {
public:
    unsigned char m_pad00[0x2c];
    int m_nAppearanceType;
};

class CCreatureAnimationCtrl {
public:
    void SetStateFlag(int bFlag);
};

class CCreatureCombat {
public:
    void ClearStyleState(int a, int b);
};

class CCreatureVisuals {
public:
    void RefreshAppearance(int bFlag);
};

class CVisualEffectInstance {
public:
    void Activate();
};

class CGameCreature {
public:
    unsigned char m_pad04[0x04];
    CObjectID m_oidSelf;
    unsigned char m_pad0C[0x38];
    unsigned char m_vPosition[0x10];
    unsigned char m_pad54[0x304];
    CCreatureCombat* m_pCombat;
    unsigned char m_pad35C[0x1c8];
    CCreatureStats* m_pStats;
    CCreatureStats* GetStats() { return m_pStats; }
    unsigned char m_pad528[0x28];
    CCreatureVisuals* m_pVisuals;
    unsigned char m_pad554[0x144];
    CCreatureAppearanceHolder m_appearanceHolder;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CGameCreature* AsCreature();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CCreatureAnimationCtrl* GetAnimCtrl();

    int HasFlag(int nFlag);
    void SetAnimationFlag(int nFlag, int bEnable, int nParam, float fBlend);
    CVisualEffectInstance* CreateVisualEffect(int nVfxId, int bFlag1, int nParam2, void* pPos, int nParam4, int nParam5);
    void SpawnFlareEffect(int nVfxId, int bFlag1, int nParam2, int nParam3, int nParam4, int nParam5, const CExoString& sNode1, const CExoString& sNode2, const Vector3& vOffset);
    void ApplyEffect(CGameEffect* pEffect, int nParam1, int nParam2);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CGameCreature* AsCreature();
};

class CVisualEffectTrigger {
public:
    virtual ~CVisualEffectTrigger() {}
    void TriggerFlag(int bClear, int nMask);
};

extern void NotifyPolymorphStart(CObjectID oid, int nAppearanceType, int bFlag);
extern void NotifyPolymorphVisuals(CObjectID oid);

extern int g_nEffectResultOk;
extern int g_nEffectResultError;

class CEffectHandler {
public:
    int OnApplyPolymorph(CGameObject* pObject, CGameEffect* pEffect, int nUnused);
};

int CEffectHandler::OnApplyPolymorph(CGameObject* pObject, CGameEffect* pEffect, int nUnused) {
    int nResult = g_nEffectResultError;
    if (!pObject || !pObject->AsCreature() || !pEffect) {
        return nResult;
    }

    CGameCreature* pCreature = pObject->AsCreature();
    C2DA* pPoly2da = g_pExoBase->m_p2DARepository->Get2DA(0x2f);
    int nPolyId = pEffect->m_nPolymorphId;

    float fDuration = 0.0f;
    pPoly2da->GetFLOATEntry(nPolyId, "Duration", &fDuration);
    pEffect->m_fDuration = fDuration;

    float fDelay = 0.0f;
    pPoly2da->GetFLOATEntry(nPolyId, "Delay", &fDelay);

    int nAppearance = -1;
    {
    int nVisualEffect;
    if (pCreature->HasFlag(0x2a)) {
        CCreatureComponent* pComp = pCreature->m_appearanceHolder.GetComponent();
        if (pComp && pComp->GetInner()) {
            nAppearance = pComp->GetInner()->m_nAppearance;
        }
        pCreature->SetAnimationFlag(0x48, 0, -1, 2.0f);
    } else {
        if (pCreature->GetAnimCtrl()) {
            pCreature->GetAnimCtrl()->SetStateFlag(1);
        }
        pPoly2da->GetINTEntry(nPolyId, "Appearance", &nAppearance);
        pCreature->SetAnimationFlag(0x48, 1, -1, 2.0f);
        NotifyPolymorphStart(pCreature->m_oidSelf, pCreature->GetStats()->m_nAppearanceType, 1);
        NotifyPolymorphVisuals(pCreature->m_oidSelf);
    }

    nVisualEffect = 0;
    pPoly2da->GetINTEntry(nPolyId, "VisualEffect", &nVisualEffect);
    if (nVisualEffect > 0) {
        CVisualEffectInstance* pVfx = pCreature->CreateVisualEffect(nVisualEffect, 1, 0, pCreature->m_vPosition, 0, 0);
        pVfx->Activate();
    }

    int nStartFlareEffect = 0;
    pPoly2da->GetINTEntry(nPolyId, "StartFlareEffect", &nStartFlareEffect);
    if (nVisualEffect > 0) {
        pCreature->SpawnFlareEffect(nStartFlareEffect, 1, 0, 0, 0, -1, "Root", "Root", Vector3(0.0f, 0.0f, 0.0f));
        CVisualEffectTrigger().TriggerFlag(0, 0x10);
    }

    }
    pCreature->SetAnimationFlag(0x1d, 1, nAppearance, 2.0f);
    pCreature->SetAnimationFlag(0x1f, 1, pEffect->GetInteger(1), 2.0f);
    pCreature->m_pCombat->ClearStyleState(0, 0);

    CGameEffect* pDelayedEffect = g_pGameServer->m_pEffectFactory->CreateEffect(0x36, 0);
    pDelayedEffect->SetCreator(pCreature->m_oidSelf);
    pDelayedEffect->m_nPolymorphId = nPolyId;
    pDelayedEffect->m_fDelay = fDelay;
    pDelayedEffect->SetInteger(0, nAppearance);
    pDelayedEffect->SetInteger(1, pEffect->GetInteger(1));
    pDelayedEffect->SetInteger(2, pEffect->GetInteger(2));
    pDelayedEffect->m_nAppliedFlag = 1;
    pCreature->ApplyEffect(pDelayedEffect, 0, 0);

    pEffect->m_nAppliedFlag = 1;
    pCreature->m_pVisuals->RefreshAppearance(1);

    return g_nEffectResultOk;
}
