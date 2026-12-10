// Function: je_game_004c9040
// Address:  0x004c9040 (377 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:12:37.275Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c9040
/*
 * Notes:
 * CChiHealController::UpdateChiHeal updates passive or active Chi healing on the currently controlled party member and manages the associated visual effect (ID 0xa). Parameters: implicit this pointer in ecx (CChiHealController*) and float fHealAmount. It obtains the active CPartyManager via virtual slot 0x28 and resolves the controlled creature from m_nActivePartySlot (+0x1144), exiting early if either pointer is null. It also aborts if the creature has blocking status effects 9 or 8 in m_cStatusEffects (+0x678), or if the truncated integer Chi pool (float)(int)m_fChiPool (+0x470) is less than 1.0f. When fHealAmount > 0.0f and current health is below virtual GetMaxHealth (slot 0xe0), it asserts combat state flag 5, applies SetHealthFloat(current + fHealAmount, 1), and triggers visual effect 0xa via ApplyVisualEffect if not already active. Otherwise, if effect 0xa is active, it removes it via RemoveVisualEffect. Passing CObjectId with a self-assignment-guarded copy constructor reproduces the inline cmp eax, esi / mov copy sequence.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(const CObjectId& cOther) {
        if (this != &cOther) {
            m_nId = cOther.m_nId;
        }
    }
};

struct CStatusEffectList {
    int m_nDummy;
    int HasEffect(int nEffectId);
};

struct CCreatureObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncDC() = 0;
    virtual int GetMaxHealth() = 0;

    unsigned int m_pad04;
    CObjectId m_cObjectId;
    unsigned int m_pad0C[411];
    CStatusEffectList m_cStatusEffects;

    int GetCurrentHealth();
    void SetCombatStateFlag(int nFlagId, int bDisable, int nDuration, unsigned int nFlags);
    void SetHealthFloat(float fNewHealth, int bClamp);
};

struct CPartyManager {
    unsigned int m_pad00[1105];
    unsigned char m_nActivePartySlot;

    CCreatureObject* GetPartyMember(int nSlotIndex);
};

int __cdecl HasVisualEffect(CObjectId cObjId, int nEffectId, int bActiveOnly);
void __cdecl ApplyVisualEffect(int nEffectId, CObjectId cObjId, int nType, int nDuration, int bFlagA, int nZero, int bFlagB);
void __cdecl RemoveVisualEffect(CObjectId cObjId, int nEffectId, int bImmediate);

struct CChiHealController {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual CPartyManager* GetPartyManager() = 0;

    unsigned int m_pad04[283];
    float m_fChiPool;

    void UpdateChiHeal(float fHealAmount);
};

void CChiHealController::UpdateChiHeal(float fHealAmount) {
    CPartyManager* pParty = GetPartyManager();
    if (pParty == 0) {
        return;
    }
    CCreatureObject* pLeader = pParty->GetPartyMember(pParty->m_nActivePartySlot);
    if (pLeader == 0) {
        return;
    }
    if (pLeader->m_cStatusEffects.HasEffect(9) != 0 || pLeader->m_cStatusEffects.HasEffect(8) != 0) {
        return;
    }
    if ((float)(int)m_fChiPool >= 1.0f) {
        if (fHealAmount > 0.0f && pLeader->GetCurrentHealth() < pLeader->GetMaxHealth()) {
            pLeader->SetCombatStateFlag(5, 0, -1, 0x40000000);
            pLeader->SetHealthFloat((float)pLeader->GetCurrentHealth() + fHealAmount, 1);
            if (HasVisualEffect(pLeader->m_cObjectId, 0xa, 1) == 0) {
                ApplyVisualEffect(0xa, pLeader->m_cObjectId, 3, 0xffff, 1, 0, 1);
            }
        } else {
            if (HasVisualEffect(pLeader->m_cObjectId, 0xa, 1) != 0) {
                RemoveVisualEffect(pLeader->m_cObjectId, 0xa, 0);
            }
        }
    }
}
