// Function: je_crt_004bcc00
// Address:  0x004bcc00 (389 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:06:06.376Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bcc00
/*
 * Notes:
 * CCreatureObject::ComputeScaledDamage applies a sequence of multiplicative and additive damage modifiers to a base hit value before clamping positive combat damage to at least 1. Parameters: implicit this pointer in ecx and integer nBaseDamage (__thiscall, ret 0x4). First it scales nBaseDamage by virtual GetDamageMultiplierInfo() (+0x13c)->m_fBaseMultiplier (+0x28) using inline x87 truncation. If m_cEffectBonuses (+0x678) contains effect 0x5b (HasBonus 0x58b910), it adds FindBonus(0x5b)->m_nBonusValue (+0x8, or -1 if null). Next it compares m_nObjectId (+0x8) against g_pAppManager->m_cPlayerObjectId (+0xeb88) via CObjectId copy semantics and multiplies by m_fPlayerDamageScale (+0x4a0) if matching. Finally, if GetCombatStats() (+0x28) is non-null and nDamage > 0, it scales by g_pAppManager->m_pDifficultySettings (+0xb8)->m_afDamageScaleByLevel[m_nCurrentDifficulty], optionally applies m_fCategoryMultiplier (+0x1218) when the appearance entry's category (+0x74) matches m_nVulnerableCategory (+0x1214), and clamps nDamage to at least 1.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }
    CObjectId& operator=(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
        return *this;
    }
};

struct SAppearanceEntry {
    unsigned int m_pad00[29];
    int m_nCreatureCategory;
    unsigned int m_pad78[17];
};

struct CAppearanceArray {
    SAppearanceEntry* m_pElement;
    unsigned int m_nNum;

    __forceinline SAppearanceEntry* GetEntry(unsigned int nIndex) {
        if (nIndex < m_nNum) {
            return &m_pElement[nIndex];
        }
        return 0;
    }
};

struct CClientRules {
    unsigned int m_pad00[19];
    CAppearanceArray m_aAppearances;
};

struct CClientExoApp {
    unsigned int m_pad00[3];
    CClientRules* m_pRules;
};

struct CDifficultySettings {
    unsigned int m_pad00[16];
    float m_afDamageScaleByLevel[28];
    int m_nCurrentDifficulty;
};

struct CAppManager {
    unsigned int m_pad00[43];
    CClientExoApp* m_pClientExoApp;
    unsigned int m_padB0[2];
    CDifficultySettings* m_pDifficultySettings;
    unsigned int m_padBC[15027];
    CObjectId m_cPlayerObjectId;
};

extern CAppManager* g_pAppManager;

struct CEffectBonusRecord {
    unsigned int m_pad00[2];
    int m_nBonusValue;
};

struct CEffectBonusMap {
    int m_nDummy;
    int HasBonus(int nEffectId);
    CEffectBonusRecord* FindBonus(int nEffectId);
};

struct CDamageMultiplierInfo {
    unsigned int m_pad00[10];
    float m_fBaseMultiplier;
};

struct CCreatureCombatStats {
    unsigned int m_pad00[1157];
    int m_nVulnerableCategory;
    float m_fCategoryMultiplier;
};

struct CCreatureObject {
    virtual void VFunc00() = 0; virtual void VFunc04() = 0; virtual void VFunc08() = 0; virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0; virtual void VFunc14() = 0; virtual void VFunc18() = 0; virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0; virtual void VFunc24() = 0;
    virtual CCreatureCombatStats* GetCombatStats() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0; virtual void VFunc34() = 0; virtual void VFunc38() = 0; virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0; virtual void VFunc44() = 0; virtual void VFunc48() = 0; virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0; virtual void VFunc54() = 0; virtual void VFunc58() = 0; virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0; virtual void VFunc64() = 0; virtual void VFunc68() = 0; virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0; virtual void VFunc74() = 0; virtual void VFunc78() = 0; virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0; virtual void VFunc84() = 0; virtual void VFunc88() = 0; virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0; virtual void VFunc94() = 0; virtual void VFunc98() = 0; virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0; virtual void VFuncA4() = 0; virtual void VFuncA8() = 0; virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0; virtual void VFuncB4() = 0; virtual void VFuncB8() = 0; virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0; virtual void VFuncC4() = 0; virtual void VFuncC8() = 0; virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0; virtual void VFuncD4() = 0; virtual void VFuncD8() = 0; virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0; virtual void VFuncE4() = 0; virtual void VFuncE8() = 0; virtual void VFuncEC() = 0;
    virtual void VFuncF0() = 0; virtual void VFuncF4() = 0; virtual void VFuncF8() = 0; virtual void VFuncFC() = 0;
    virtual void VFunc100() = 0; virtual void VFunc104() = 0; virtual void VFunc108() = 0; virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0; virtual void VFunc114() = 0; virtual void VFunc118() = 0;
    virtual unsigned int GetAppearanceId() = 0;
    virtual void VFunc120() = 0; virtual void VFunc124() = 0; virtual void VFunc128() = 0; virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0; virtual void VFunc134() = 0; virtual void VFunc138() = 0;
    virtual CDamageMultiplierInfo* GetDamageMultiplierInfo() = 0;

    unsigned int m_pad04;
    unsigned int m_nObjectId;
    unsigned int m_pad0C[293];
    float m_fPlayerDamageScale;
    unsigned int m_pad4A4[117];
    CEffectBonusMap m_cEffectBonuses;

    int ComputeScaledDamage(int nBaseDamage);
};

int CCreatureObject::ComputeScaledDamage(int nBaseDamage) {
    int nDamage = (int)(nBaseDamage * GetDamageMultiplierInfo()->m_fBaseMultiplier);
    if (m_cEffectBonuses.HasBonus(0x5b) != 0) {
        int nBonus = -1;
        CEffectBonusRecord* pRec = m_cEffectBonuses.FindBonus(0x5b);
        if (pRec != 0) {
            nBonus = pRec->m_nBonusValue;
        }
        nDamage += nBonus;
    }
    CObjectId cPlayerId = g_pAppManager->m_cPlayerObjectId;
    if (cPlayerId.m_nId == m_nObjectId) {
        nDamage = (int)(nDamage * m_fPlayerDamageScale);
    }
    if (GetCombatStats() != 0 && nDamage > 0) {
        CDifficultySettings* pDiff = g_pAppManager->m_pDifficultySettings;
        nDamage = (int)(nDamage * pDiff->m_afDamageScaleByLevel[pDiff->m_nCurrentDifficulty]);
        if (GetCombatStats()->m_nVulnerableCategory != -1) {
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
            SAppearanceEntry* pApp = pClient->m_pRules->m_aAppearances.GetEntry(GetAppearanceId());
            if (pApp != 0) {
                int nCategory = pApp->m_nCreatureCategory;
                if (nCategory == GetCombatStats()->m_nVulnerableCategory) {
                    nDamage = (int)(nDamage * GetCombatStats()->m_fCategoryMultiplier);
                }
            }
        }
        if (nDamage <= 1) {
            nDamage = 1;
        }
    }
    return nDamage;
}
