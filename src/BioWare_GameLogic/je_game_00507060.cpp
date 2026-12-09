// Function: je_game_00507060
// Address:  0x00507060 (1406 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:33:46.946Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00507060
/*
 * Notes:
 * CEffectHandler::OnApplyMultiStatEffect (0x00507060) is a game-effect applier callback in the BioWare Aurora effect subsystem that expands a composite effect into up to four individual typed sub-effects (types 0x15, 0x17, 0x18, 0x19) and applies each positive-magnitude sub-effect to the target creature.
 * 
 * Parameters & Key Offsets:
 * - pTarget (CGameObject*, [esp+0xc]): Target object; validated non-null and downcast to CCreature* via vtable +0x18 (AsCreature).
 * - pEffect (CGameEffect*, [esp+0x14]): Source composite effect whose integer slots 1..4 hold per-stat amounts, float slot 0 holds duration/scale, +0x18 holds CObjectID m_oidCreator, and +0x1c holds m_nParam1C.
 * - CGameEffect +0x08: 32-bit flags word m_uFlags (setting 0x200000 compiles to or BYTE PTR [esi+0xa], 0x20); +0xfc holds m_nDurationType (set to 1 on each spawned sub-effect).
 * - CAppManager +0xa0: CModuleManager* m_pModMgr; CreateEffect(nEffectType, nAmount) (0x424c30) allocates and initializes each sub-effect.
 * - Globals: g_nEffectStatusError (0x6f4e74, value 1) and g_nEffectStatusSuccess (0x6f4e70, value 0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult to g_nEffectStatusError; returns immediately if pTarget is null, not a creature, or pEffect is null.
 * 2. Checks creature immunities 9 and 8 via CCreature::HasImmunity (0x4b81f0); if immune to either, skips spawning and returns g_nEffectStatusSuccess.
 * 3. Loops i from 0 to 3, reading nAmount = pEffect->GetInteger(i + 1) (0x50f860). Whenever nAmount > 0, maps i through a 4-entry jump table (0->0x15, 1->0x17, 2->0x18, 3->0x19), creates a sub-effect, copies creator ID (0x50fe80), sets flag bit 0x200000 and m_nDurationType = 1, populates integer slots 0/4/5 (0x50f8a0) and float slot 0 (0x50f8f0/0x50f930), and applies it via CCreature::ApplyEffect (0x4c4eb0).
 * 
 * Compiler Codegen Notes:
 * Modeling CGameEffect's flags as a 32-bit unsigned int at +0x08 (m_uFlags |= 0x200000) rather than an 8-bit byte at +0x0a is critical: MSVC 7.1 narrows the OR into or BYTE PTR [esi+0xa], 0x20 after register coloring while shifting the tie-break between nAmount (ebx) and i+1 (ebp), matching all 106 instructions at 100.00%.
 */

typedef int BOOL;

struct CObjectID {
    unsigned int m_uID;
};

class CGameEffect {
public:
    unsigned char m_pad00[0x08];
    unsigned int m_uFlags;  // +0x08 (bit 0x200000 -> byte +0x0a bit 0x20)
    unsigned char m_pad0C[0x0c];
    CObjectID m_oidCreator; // +0x18
    int m_nParam1C;         // +0x1c
    unsigned char m_pad20[0xdc];
    int m_nDurationType;    // +0xfc

    int GetInteger(int nIndex);
    void SetInteger(int nIndex, int nValue);
    float GetFloat(int nIndex);
    void SetFloat(int nIndex, float fValue);
    void SetCreator(CObjectID* pCreator);
};

class CCreature {
public:
    BOOL HasImmunity(int nImmunityType);
    void ApplyEffect(CGameEffect* pEffect, int nArg2, int nArg3);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CCreature* AsCreature(); // +0x18
};

struct CModuleManager {
    CGameEffect* CreateEffect(int nEffectType, int nParam);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CModuleManager* m_pModMgr; // +0xa0
    CModuleManager* GetModMgr() { return m_pModMgr; }
};

extern CAppManager* g_pAppManager;
extern int g_nEffectStatusError;
extern int g_nEffectStatusSuccess;

class CEffectHandler {
public:
    int OnApplyMultiStatEffect(CGameObject* pTarget, CGameEffect* pEffect);
};

int CEffectHandler::OnApplyMultiStatEffect(CGameObject* pTarget, CGameEffect* pEffect)
{
    int nResult = g_nEffectStatusError;
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        CCreature* pCreature = pTarget->AsCreature();
        if (!pCreature->HasImmunity(9) && !pCreature->HasImmunity(8)) {
            for (int i = 0; i < 4; ++i) {
                int nAmount = pEffect->GetInteger(i + 1);
                if (nAmount > 0) {
                    int nEffectType = 0;
                    switch (i) {
                    case 0:
                        nEffectType = 0x15;
                        break;
                    case 1:
                        nEffectType = 0x17;
                        break;
                    case 2:
                        nEffectType = 0x18;
                        break;
                    case 3:
                        nEffectType = 0x19;
                        break;
                    }
                    CGameEffect* pSubEffect = g_pAppManager->GetModMgr()->CreateEffect(nEffectType, nAmount);
                    pSubEffect->SetCreator(&pEffect->m_oidCreator);
                    pSubEffect->m_uFlags |= 0x200000;
                    pSubEffect->m_nDurationType = 1;
                    pSubEffect->SetInteger(0, nAmount);
                    pSubEffect->SetInteger(4, pEffect->m_nParam1C);
                    pSubEffect->SetInteger(5, 1);
                    pSubEffect->SetFloat(0, pEffect->GetFloat(0));
                    pCreature->ApplyEffect(pSubEffect, 0, 0);
                }
            }
        }
        nResult = g_nEffectStatusSuccess;
    }

    return nResult;
}
