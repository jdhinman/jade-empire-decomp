// Function: je_game_00509010
// Address:  0x00509010 (328 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:26:14.719Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509010
/*
 * Notes:
 * CGameEffectListHandler::OnApplyDerivedEffect (VA 0x00509010, 328 bytes) handles applying a derived/chained CGameEffect to a target CGameObject in the BioWare Aurora game logic subsystem.
 * 
 * Parameters & Key Struct Fields:
 * - pTarget (CGameObject*): Target object; vtable slot +0x18 (AsCreature) yields the CCreatureObject* receiving the spawned effect.
 * - pEffect (CGameEffect*): Triggering effect instance:
 *   - +0x1C (m_oidCreator): Object ID of the effect creator.
 *   - +0xD8 (m_nSubEffectId): Optional fallback sub-effect ID when integer slot 0 is 0.
 *   - +0xEC (m_nImpactFlags): Impact/metadata flags propagated to the newly created effect.
 *   - Integer slots 0..2 via GetInteger (0x0050F860) / SetInteger (0x0050F8A0) and string slot 0 via GetString (0x0050FA00).
 * - g_pGameEngine+0xA0 (CGameEffectFactory*): Effect factory invoked via CreateEffect (0x00424C30).
 * 
 * Algorithm & Side Effects:
 * 1. Returns g_nEffectHandlerResult (0x006F4E74, value 1) immediately if pTarget or pEffect is null.
 * 2. Chooses nEffectId = pEffect->GetSubEffectId() (and clears bCopySubEffectId) if m_nSubEffectId > 0 and GetInteger(0) == 0; otherwise uses GetInteger(0) and keeps bCopySubEffectId = 1.
 * 3. Copies string slot 0 into a 12-byte CExoString local (SEH-protected), parses its integer value via AsINT (0x00653ED0), and calls CreateEffect(nEffectId, sParam.AsINT()).
 * 4. If creation succeeds, conditionally copies m_nSubEffectId, copies m_oidCreator, integer slots 0 (from sParam.AsINT()), 1, and 2, plus m_nImpactFlags, then calls pTarget->AsCreature()->ApplyEffect(pNewEffect, 0, 0) (0x004C4EB0) if AsCreature() is non-null.
 * 
 * Compiler Codegen:
 * MSVC 7.1 spills bCopySubEffectId into the dead pTarget stack slot (+0x8), caches pFactory in ebp across sParam.AsINT(), and using inline CGameEffect getters/setters reproduces the exact callee-saved register coloring (ebx/ebp/edi/esi) and eax/edi scratch reuse.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocationTag;

    CExoString(const CExoString& sOther);
    ~CExoString();
    int AsINT();
};

class CGameEffect {
public:
    unsigned char m_pad00[0x1c];
    unsigned int m_oidCreator;      // 0x1c
    unsigned char m_pad20[0xb8];
    int m_nSubEffectId;             // 0xd8
    unsigned char m_padDC[0x10];
    int m_nImpactFlags;             // 0xec

    int GetInteger(int nIndex);
    void SetInteger(int nIndex, int nValue);
    const CExoString& GetString(int nIndex);

    int GetSubEffectId() const { return m_nSubEffectId; }
    void SetSubEffectId(int nValue) { m_nSubEffectId = nValue; }
    unsigned int GetCreator() const { return m_oidCreator; }
    void SetCreator(unsigned int oidCreator) { m_oidCreator = oidCreator; }
    int GetImpactFlags() const { return m_nImpactFlags; }
    void SetImpactFlags(int nFlags) { m_nImpactFlags = nFlags; }
};

class CGameEffectFactory {
public:
    CGameEffect* CreateEffect(int nEffectId, int nParam);
};

class CGameEngine {
public:
    unsigned char m_pad00[0xa0];
    CGameEffectFactory* m_pEffectFactory; // 0xa0
};

class CCreatureObject {
public:
    void ApplyEffect(CGameEffect* pEffect, int bLoadingGame, int bUseImpactTime);
};

class CGameObject {
public:
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4() = 0;
    virtual void vfn5() = 0;
    virtual CCreatureObject* AsCreature() = 0; // +0x18
};

extern CGameEngine* g_pGameEngine;
extern int g_nEffectHandlerResult;

class CGameEffectListHandler {
public:
    int OnApplyDerivedEffect(CGameObject* pTarget, CGameEffect* pEffect);
};

int CGameEffectListHandler::OnApplyDerivedEffect(CGameObject* pTarget, CGameEffect* pEffect) {
    if (pTarget != 0 && pEffect != 0) {
        int bCopySubEffectId = 1;
        int nEffectId;
        if (pEffect->GetSubEffectId() > 0 && pEffect->GetInteger(0) == 0) {
            nEffectId = pEffect->GetSubEffectId();
            bCopySubEffectId = 0;
        } else {
            nEffectId = pEffect->GetInteger(0);
        }

        CExoString sParam(pEffect->GetString(0));
        CGameEffectFactory* pFactory = g_pGameEngine->m_pEffectFactory;
        CGameEffect* pNewEffect = pFactory->CreateEffect(nEffectId, sParam.AsINT());
        if (pNewEffect != 0) {
            if (bCopySubEffectId) {
                pNewEffect->SetSubEffectId(pEffect->GetSubEffectId());
            }
            pNewEffect->SetCreator(pEffect->GetCreator());
            pNewEffect->SetInteger(0, sParam.AsINT());
            pNewEffect->SetInteger(1, pEffect->GetInteger(1));
            pNewEffect->SetInteger(2, pEffect->GetInteger(2));
            pNewEffect->SetImpactFlags(pEffect->GetImpactFlags());

            if (pTarget->AsCreature() != 0) {
                pTarget->AsCreature()->ApplyEffect(pNewEffect, 0, 0);
            }
        }
    }
    return g_nEffectHandlerResult;
}
