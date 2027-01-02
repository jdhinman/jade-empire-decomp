// Function: je_ai_00445390
// Address:  0x00445390 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T11:23:26.634Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00445390
/*
 * Notes:
 * Applies an on-hit effect whose size comes from a combat style's attack entry. Cdecl, four stack arguments: attacker, target, attack index, style id. The style table is reached through a global pointer and its +0xc member, and has 0xbc-byte slots at +0x4c with a count at +0x50. The amount is read from +0xc8 of the attack entry, or is zero when the style is missing. Nothing happens unless the amount is above zero. Otherwise a flag is set when a rules query on the attack and style succeeds or the attacker passes a check with id 0x3d. An effect of type 5 is created with the amount, its creator is taken from attacker+8, the style id goes to effect+0x1c, and bits 3 and 5 are set and bit 4 cleared in the word at +0xa. Integer 1 is set to 0 and integer 2 to the inverse of the flag, then the effect is applied to the target. Names are guesses from usage. Compiler quirk: the redundant test of a constant zero survives in the binary, as in the related function at 0042b800.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
};

struct CStyleAttack {
    uint8_t m_pad00[0xC8];
    int32_t m_nEffectAmount;
};

class CAttackTable {
public:
    CStyleAttack* GetAttack(int32_t nAttackIndex);
};

class CCombatStyle {
public:
    uint8_t m_pad00[0xC];
    CAttackTable* m_pAttackTable;
};

struct CCombatStyleSlot {
    CCombatStyle* m_pStyle;
    uint8_t m_pad04[0xB8];
};

class CStyleManager {
public:
    uint8_t m_pad00[0x4C];
    CCombatStyleSlot* m_pStyles;
    uint32_t m_nStyleCount;

    bool HasStyle(uint32_t nStyleId) {
        return nStyleId < m_nStyleCount && m_pStyles[nStyleId].m_pStyle != 0;
    }

    CCombatStyle* GetStyle(uint32_t nStyleId) {
        if (nStyleId < m_nStyleCount) {
            return m_pStyles[nStyleId].m_pStyle;
        }
        return 0;
    }
};

class CRules {
public:
    uint8_t m_pad00[0xC];
    CStyleManager* m_pStyleManager;
};

extern CRules* g_pRules;

class CGameEffect {
public:
    void SetCreator(const CObjectId& oidCreator);
    void SetInteger(int32_t nIndex, int32_t nValue);

    uint8_t m_pad00[0xA];
    uint16_t m_nDurationType : 3;
    uint16_t m_bBit3 : 1;
    uint16_t m_bBit4 : 1;
    uint16_t m_bBit5 : 1;
    uint8_t m_pad0C[0x10];
    uint32_t m_nStyleId;
};

class CServerExoApp {
public:
    CGameEffect* CreateEffect(int32_t nEffectType, int32_t nAmount);
};

class CCombatRules {
public:
    int32_t CheckStyleAttackFlag(int32_t nAttackIndex, uint32_t nStyleId);
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
    uint8_t m_padA4[0x8];
    CCombatRules* m_pCombatRules;
};

extern CAppManager* g_pAppManager;

class CServerCreature {
public:
    int32_t HasSpecialProperty(int32_t nPropertyId);
    void ApplyEffect(CGameEffect* pEffect, int32_t nArg1, int32_t nArg2);

    uint8_t m_pad00[0x8];
    CObjectId m_oidSelf;
};

void ApplyStyleHitEffect(CServerCreature* pAttacker, CServerCreature* pTarget, int32_t nAttackIndex, uint32_t nStyleId) {
    int32_t nAmount;
    if (g_pRules->m_pStyleManager->HasStyle(nStyleId)) {
        nAmount = g_pRules->m_pStyleManager->GetStyle(nStyleId)->m_pAttackTable->GetAttack(nAttackIndex)->m_nEffectAmount;
    } else {
        nAmount = 0;
    }

    CCombatRules*& pRules = g_pAppManager->m_pCombatRules;
    if (nAmount > 0) {
        int32_t bFlag = (pRules->CheckStyleAttackFlag(nAttackIndex, nStyleId) || pAttacker->HasSpecialProperty(0x3D)) ? 1 : 0;
        CGameEffect* pEffect = g_pAppManager->m_pServerExoApp->CreateEffect(5, nAmount);
        pEffect->SetCreator(pAttacker->m_oidSelf);
        pEffect->m_nStyleId = nStyleId;
        pEffect->m_bBit4 = 0;
        pEffect->m_bBit3 = 1;
        pEffect->SetInteger(1, 0);
        pEffect->m_bBit5 = 1;
        pEffect->SetInteger(2, bFlag == 0);
        pTarget->ApplyEffect(pEffect, 0, 0);
    }
}
