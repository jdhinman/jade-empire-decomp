// Function: je_game_00445f70
// Address:  0x00445f70 (3163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:55:52.991Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00445f70
/*
 * Notes:
 * ProcessCombatHit (0x00445f70, 3163 bytes) is the central combat impact resolution function in Jade Empire, taking 12 cdecl parameters (attacker/target CObjectId pointers, style ID, attack index, hit type, damage enable flag, impact position, hit parameters, damage flags, and counter-suppression flag) and applying all reactions, visual effects, scripts, status effects, reflections, contagions, chi-drain bonuses, and stat damage.
 * 
 * Resolution & VFX/Script Dispatch:
 * The function resolves attacker and target CCreature instances via g_pClientExoApp->GetObjectManager()->GetGameObject and virtual AsCreature (vtable +0x18), validates the hit via ValidateCombatHit, records initial immunity state (combat flag 0x3a), and notifies the attacker via virtual OnAttackConnected (vtable +0x28). It queries five combat-rule damage values (health, chi, spirit, focus drain, focus damage), records boolean flags for each > 0, and either zeroes all five if bApplyDamage is false or notifies the target with NotifyHitEvent(4). It computes bGuardBreak (IsGuardBreakAttack || attacker flag 0x3d), runs ApplyHitReaction, spawns the impact visual effect (falling back to attacker GetCreatureStats()->m_nDefaultImpactVfx at +0x60), applies any impact crust effect (passing target CObjectId by value), and executes any non-empty hit script via GetScriptEngine()->RunScript.
 * 
 * Special Effects, Reflection Switch, & Contagion:
 * Attack effects from g_pCombatRules->GetAttackEffectId may be overridden by the attacker's active weapon buff (m_nWeaponBuffId at +0x664 via m_pWeaponBuffTable), scaling duration by pBuff->m_fDuration / (m_fTimeScale * 1000.0f) and setting m_bFromWeaponBuff (+0xec); non-overridden attacks use CreateAttackEffect and add m_fEffectDurationBonus (+0xb0). After abort check and secondary triggers, targets with reflection flag 0x23 (without 0x11 or bSuppressCounter) loop 4 columns of 2DA 0x33 using a 4-case jump-table switch mapping i=0..3 to effect types 0x15, 0x17, 0x18, 0x19, applying reflected damage, ImpactVisualEffect, and ImpactCrustEffect to the attacker. Attackers with flag 0x2b propagate ContagiousEffect/ContagiousParameter from 2DA 0x45.
 * 
 * Damage Application & Compiler Codegen:
 * Surrounding the health (0x16), chi-drain bonus (flag 0x17, effects 0xa and 0x16 using m_fChiDrainMultiplier at +0x74), chi (0x17), spirit (0x18), and focus-drain (0x19) damage blocks, newly flagged 0x3a targets toggle combat state 0x3b with 2.0f duration. Under MSVC 7.1 /O2 /EHsc, inline CClientExoApp getters, explicit CGameEffect::GetDuration/SetDuration helpers (preserving float spills across virtual GetCreatureStats), CObjectId copy constructor with self-check, and double-promoted division reproduce all 871/871 instructions and 5 EH states identically.
 */

#include <string.h>

struct Vector3 {
    float x, y, z;
};

struct CObjectId {
    unsigned long m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    CExoString(const char* szText);
    ~CExoString();
};

class C2DA {
public:
    void GetIntEntry(int nRow, int nCol, int* pOut);
    void GetIntEntryByName(int nRow, const CExoString& sColName, int* pOut);
};

class C2DATableList {
public:
    C2DA* Get2DA(int nTableId);
};

class C2DAManager {
public:
    C2DATableList* m_pTableList;
};

extern C2DAManager* g_p2DAManager;

class CGameEffect {
public:
    int m_aPadLead[2];                  // +0x00..+0x07
    unsigned short m_nType;             // +0x08
    unsigned short m_nFlags;            // +0x0a
    float m_fDuration;                  // +0x0c
    int m_aPadMid[3];                   // +0x10..+0x1b
    int m_nAttackIndex;                 // +0x1c
    int m_nBonusValue;                  // +0x20
    int m_aPadTail[50];                 // +0x24..+0xeb
    int m_bFromWeaponBuff;              // +0xec

    void SetCreator(const CObjectId* pCreatorId);
    void SetInteger(int nIndex, int nValue);
    void SetFloat(int nIndex, float fValue);
    void SetObject(int nIndex, const CObjectId* pObjId);

    float GetDuration() const { return m_fDuration; }
    void SetDuration(float fDur) { m_fDuration = fDur; }
    unsigned short GetDurationType() const { return m_nFlags & 7; }
    void SetSubTypeA() { m_nFlags = (m_nFlags & ~0x10) | 0x08; }
    void SetSubTypeB() { m_nFlags = (m_nFlags & ~0x08) | 0x10; }
    void SetGuardBreak(int bBreak) {
        if (bBreak) m_nFlags |= 0x20;
        else m_nFlags &= ~0x20;
    }
};

class CVisualEffect {
public:
    void Play();
};

class CCreatureStats {
public:
    int m_aPadLead[24];            // +0x00..+0x5f
    int m_nDefaultImpactVfx;       // +0x60
    int m_aPadMidA[4];             // +0x64..+0x73
    float m_fChiDrainMultiplier;   // +0x74
    int m_aPadMidB[14];            // +0x78..+0xaf
    float m_fEffectDurationBonus;  // +0xb0
};

class CCreature;

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual CCreature* AsCreature(); // +0x18 (slot 6)
};

class CCreature : public CGameObject {
public:
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void OnAttackConnected(); // +0x28 (slot 10)
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual int GetActiveStyle(); // +0x11c (slot 71)
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual CCreatureStats* GetCreatureStats(); // +0x13c (slot 79)

    int m_nPadBeforeId;                   // +0x04
    CObjectId m_oid;                // +0x08
    int m_aPadBeforeAttacker[9];                // +0x0c..+0x2f
    unsigned long m_nLastAttackerId;// +0x30
    int m_aPadBeforeWeaponBuff[396];              // +0x34..+0x663
    int m_nWeaponBuffId;            // +0x664
    int m_aPadBeforeLastStyle[68];              // +0x668..+0x777
    int m_nLastAttackStyle;         // +0x778

    int HasCombatFlag(int nFlag);
    int GetCombatFlagParam(int nFlag);
    void NotifyHitEvent(int nEvent);
    void SetLastHitPos(const Vector3* pPos);
    int ComputeFocusModifier(int nBase);
    int ComputeHealthDamage(int nBase);
    int ComputeChiDamage(int nBase);
    int ComputeSpiritDamage(int nBase);
    int ComputeFocusDrain(int nBase);
    void ApplyEffect(CGameEffect* pEffect, int nFlagA, int nFlagB);
    int CheckAttackAborted(const CObjectId* pTargetId, int nStyleId, int nAttackIndex);
    void SetCombatState(int nState, int nValue, int nParam, float fDuration);
    int GetCurrentChi();
    unsigned long GetObjectId() { return m_oid.m_nId; }
};

struct SWeaponBuff {
    int m_aPadLead[4];
    int m_nEffectId;    // +0x10
    int m_nEffectParam; // +0x14
    float m_fDuration;  // +0x18
};

class CWeaponBuffTable {
public:
    SWeaponBuff* GetEntry(int nId);
};

struct SStyleRange {
    int m_nPadBeforeMinId;
    int m_nMinId; // +0x04
};

struct SAttackEntry {
    int m_aPadLead[26];
    int m_nChiDrain; // +0x68
};

class CAttackEntryArray {
public:
    int m_nPad[2]; // +0x4c..+0x53

    SAttackEntry* GetEntry(int nAttackIndex);
};

class CStyleTable {
public:
    int m_aPadLead[19];                // +0x00..+0x4b
    CAttackEntryArray m_aAttackEntries;// +0x4c..+0x53
    SStyleRange* m_pStyleRange;        // +0x54
};

class CCombatRules {
public:
    int m_aPadLead[3];
    CStyleTable* m_pStyleTable;           // +0x0c
    int m_nPadBeforeBuffTable;                         // +0x10
    CWeaponBuffTable* m_pWeaponBuffTable; // +0x14

    int GetAttackHealthDamage(int nStyleId, int nAttackIndex);
    int GetAttackChiDamage(int nStyleId, int nAttackIndex);
    int GetAttackSpiritDamage(int nStyleId, int nAttackIndex);
    int GetAttackFocusDrain(int nStyleId, int nAttackIndex);
    int GetAttackFocusDamage(int nStyleId, int nAttackIndex);
    int IsGuardBreakAttack(int nStyleId, int nAttackIndex);
    int GetImpactVisualEffect(int nStyleId, int nAttackIndex);
    int GetImpactCrustEffect(int nStyleId, int nAttackIndex);
    const char* GetAttackScript(int nStyleId, int nAttackIndex);
    int GetAttackEffectId(int nStyleId, int nAttackIndex);
};

extern CCombatRules* g_pCombatRules;

class CObjectManager {
public:
    CGameObject* GetGameObject(const CObjectId* pObjId);
    CVisualEffect* CreateVisualEffect(int nVfxId, int nA, int nB, const Vector3* pPos, int nC, int nD);
    CGameEffect* CreateEffect(int nEffectId, int nParam);
    CGameEffect* CreateAttackEffect(int nStyleId, int nAttackIndex);
};

class CScriptEngine {
public:
    void RunScript(const CExoString& sScript, unsigned long nTargetId, int nFlag);
};

class CClientExoApp {
public:
    int m_aPadLead[8];
    float m_fTimeScale;             // +0x20
    int m_aPadMid[30];              // +0x24..+0x9b
    CScriptEngine* m_pScriptEngine; // +0x9c
    CObjectManager* m_pObjectManager; // +0xa0
    int m_aPadBeforeRules[2];                // +0xa4..+0xab
    CCombatRules* m_pRules;         // +0xac
    CScriptEngine* GetScriptEngine() { return m_pScriptEngine; }
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
    CCombatRules* GetRules() { return m_pRules; }
    float GetTimeScale() { return m_fTimeScale; }
};

extern CClientExoApp* g_pClientExoApp;

int ValidateCombatHit(CCreature* pAttacker, CCreature* pTarget, int nStyleId, int nAttackIndex, int nHitType);
void ApplyHitReaction(CCreature* pTarget, CCreature* pAttacker, int nStyleId, int nAttackIndex, int bGuardBreak);
void ApplyCrustEffect(int nCrustId, CObjectId oidTarget, int nA, int nB, int nC, int nD, int nE);
void ApplySecondaryAttackTrigger(CCreature* pAttacker, CCreature* pTarget, int nStyleId, int nAttackIndex);

void ProcessCombatHit(
    const CObjectId* pAttackerId,
    const CObjectId* pTargetId,
    int nStyleId,
    int nAttackIndex,
    int nHitType,
    int bApplyDamage,
    const Vector3* pImpactPos,
    int nParamA,
    int nParamB,
    int nDamageFlags,
    int nUnused,
    int bSuppressCounter)
{
    int bHadImmune = 0;
    CCreature* pTarget = 0;
    CCreature* pAttacker = 0;

    CGameObject* pObjA = g_pClientExoApp->GetObjectManager()->GetGameObject(pAttackerId);
    if (pObjA) {
        pAttacker = pObjA->AsCreature();
    }
    CGameObject* pObjB = g_pClientExoApp->GetObjectManager()->GetGameObject(pTargetId);
    if (pObjB) {
        pTarget = pObjB->AsCreature();
    }

    if (!pAttacker || !pTarget) {
        return;
    }

    if (!ValidateCombatHit(pAttacker, pTarget, nStyleId, nAttackIndex, nHitType)) {
        return;
    }

    if (pTarget->HasCombatFlag(0x3a)) {
        bHadImmune = 1;
    }

    pAttacker->OnAttackConnected();

    int nHealthDamage = g_pClientExoApp->GetRules()->GetAttackHealthDamage(nStyleId, nAttackIndex);
    int nChiDamage = g_pClientExoApp->GetRules()->GetAttackChiDamage(nStyleId, nAttackIndex);
    int nSpiritDamage = g_pClientExoApp->GetRules()->GetAttackSpiritDamage(nStyleId, nAttackIndex);
    int nFocusDrain = g_pClientExoApp->GetRules()->GetAttackFocusDrain(nStyleId, nAttackIndex);
    int nFocusDamage = g_pClientExoApp->GetRules()->GetAttackFocusDamage(nStyleId, nAttackIndex);

    int bHasHealthDamage = (nHealthDamage > 0);
    int bHasChiDamage = (nChiDamage > 0);
    int bHasSpiritDamage = (nSpiritDamage > 0);
    int bHasFocusDrain = (nFocusDrain > 0);

    if (!bApplyDamage) {
        nHealthDamage = 0;
        nChiDamage = 0;
        nSpiritDamage = 0;
        nFocusDrain = 0;
        nFocusDamage = 0;
    } else {
        pTarget->NotifyHitEvent(4);
    }

    int bGuardBreak = (g_pClientExoApp->GetRules()->IsGuardBreakAttack(nStyleId, nAttackIndex) || pAttacker->HasCombatFlag(0x3d));
    ApplyHitReaction(pTarget, pAttacker, nStyleId, nAttackIndex, bGuardBreak);

    int nImpactVfx = g_pClientExoApp->GetRules()->GetImpactVisualEffect(nStyleId, nAttackIndex);
    if (nImpactVfx == -1) {
        nImpactVfx = pAttacker->GetCreatureStats()->m_nDefaultImpactVfx;
    }
    if (nImpactVfx != -1) {
        g_pClientExoApp->GetObjectManager()->CreateVisualEffect(nImpactVfx, 1, 1, pImpactPos, 0, 0)->Play();
    }

    int nCrustVfx = g_pClientExoApp->GetRules()->GetImpactCrustEffect(nStyleId, nAttackIndex);
    if (nCrustVfx != -1) {
        ApplyCrustEffect(nCrustVfx, pTarget->m_oid, 1, -1, 1, 0, 0);
    }

    const char* szScript = g_pCombatRules->GetAttackScript(nStyleId, nAttackIndex);
    if (szScript && _stricmp(szScript, "") != 0) {
        pTarget->SetLastHitPos(pImpactPos);
        g_pClientExoApp->GetScriptEngine()->RunScript(szScript, pTarget->GetObjectId(), 1);
    }

    int nEffectId = g_pCombatRules->GetAttackEffectId(nStyleId, nAttackIndex);
    int nOverrideParam = 0;
    int bOverrideEffect = 0;

    if (pAttacker->m_nWeaponBuffId != -1) {
        SWeaponBuff* pBuff = g_pClientExoApp->GetRules()->m_pWeaponBuffTable->GetEntry(pAttacker->m_nWeaponBuffId);
        if (pBuff && pBuff->m_nEffectId >= 0) {
            nEffectId = pBuff->m_nEffectId;
            nOverrideParam = pBuff->m_nEffectParam;
            bOverrideEffect = 1;
        }
    }

    if (nEffectId > 0) {
        CGameEffect* pEffect;
        if (bOverrideEffect) {
            pEffect = g_pClientExoApp->GetObjectManager()->CreateEffect(nEffectId, nOverrideParam);
            if (pEffect->GetDurationType() != 0) {
                int nBuffId = pAttacker->m_nWeaponBuffId;
                SWeaponBuff* pBuff = g_pClientExoApp->GetRules()->m_pWeaponBuffTable->GetEntry(nBuffId);
                pEffect->m_fDuration = (float)(pBuff->m_fDuration / (double)(g_pClientExoApp->m_fTimeScale * 1000.0f));
            }
            pEffect->m_bFromWeaponBuff = 1;
        } else {
            pEffect = g_pClientExoApp->GetObjectManager()->CreateAttackEffect(nStyleId, nAttackIndex);
            pEffect->SetDuration(pEffect->GetDuration() + pAttacker->GetCreatureStats()->m_fEffectDurationBonus);
        }
        pEffect->SetCreator(pAttackerId);
        pEffect->m_nBonusValue = pAttacker->ComputeFocusModifier(nFocusDamage);
        pEffect->SetSubTypeA();
        pEffect->SetGuardBreak(bGuardBreak);
        pEffect->m_nAttackIndex = nAttackIndex;
        if (pEffect->m_nType == 1) {
            pEffect->SetInteger(1, nParamB);
            pEffect->SetInteger(2, nParamA);
        }
        pEffect->SetObject(0, &pTarget->m_oid);
        pEffect->SetObject(1, &pAttacker->m_oid);
        pTarget->ApplyEffect(pEffect, 0, 0);
    }

    if (pAttacker->CheckAttackAborted(&pTarget->m_oid, nStyleId, nAttackIndex)) {
        return;
    }

    if (!bOverrideEffect) {
        ApplySecondaryAttackTrigger(pAttacker, pTarget, nStyleId, nAttackIndex);
    }

    if (pTarget->HasCombatFlag(0x23) && !pTarget->HasCombatFlag(0x11) && !bSuppressCounter) {
        int nShieldRow = pTarget->GetCombatFlagParam(0x23);
        C2DA* pShield2DA = g_p2DAManager->m_pTableList->Get2DA(0x33);
        for (int i = 0; i < 4; i++) {
            int nShieldDmg = 0;
            pShield2DA->GetIntEntry(nShieldRow, i + 2, &nShieldDmg);
            if (nShieldDmg > 0) {
                int nEffectType = 0;
                switch (i) {
                case 0: nEffectType = 0x15; break;
                case 1: nEffectType = 0x17; break;
                case 2: nEffectType = 0x18; break;
                case 3: nEffectType = 0x19; break;
                }
                CGameEffect* pRefl = g_pClientExoApp->GetObjectManager()->CreateEffect(nEffectType, 0);
                pRefl->SetCreator(&pTarget->m_oid);
                pRefl->m_nFlags |= 0x20;
                pRefl->SetInteger(0, nShieldDmg);
                pRefl->SetDuration(pRefl->GetDuration() + pTarget->GetCreatureStats()->m_fEffectDurationBonus);
                pAttacker->ApplyEffect(pRefl, 0, 0);

                int nShieldVfx = 0;
                pShield2DA->GetIntEntryByName(nShieldRow, "ImpactVisualEffect", &nShieldVfx);
                if (nShieldVfx > 0) {
                    g_pClientExoApp->GetObjectManager()->CreateVisualEffect(nShieldVfx, 1, 1, pImpactPos, 0, 0)->Play();
                }

                int nShieldCrust = 0;
                pShield2DA->GetIntEntryByName(nShieldRow, "ImpactCrustEffect", &nShieldCrust);
                if (nShieldCrust > 0) {
                    ApplyCrustEffect(nShieldCrust, pAttacker->m_oid, 1, -1, 1, 0, 1);
                }
            }
        }
    }

    if (pAttacker->HasCombatFlag(0x2b)) {
        int nContagiousRow = pAttacker->GetCombatFlagParam(0x2b);
        if (nContagiousRow > 0) {
            C2DA* pContagious2DA = g_p2DAManager->m_pTableList->Get2DA(0x45);
            int nContagiousEff = 0;
            pContagious2DA->GetIntEntryByName(nContagiousRow, "ContagiousEffect", &nContagiousEff);
            if (nContagiousEff > 0) {
                int nContagiousParam = 0;
                pContagious2DA->GetIntEntryByName(nContagiousRow, "ContagiousParameter", &nContagiousParam);
                CGameEffect* pContag = g_pClientExoApp->GetObjectManager()->CreateEffect(nContagiousEff, nContagiousParam);
                pContag->SetCreator(&pAttacker->m_oid);
                pContag->SetDuration(pContag->GetDuration() + pAttacker->GetCreatureStats()->m_fEffectDurationBonus);
                pTarget->ApplyEffect(pContag, 0, 0);
            }
        }
    }

    if (!bHadImmune && pTarget->HasCombatFlag(0x3a)) {
        pTarget->SetCombatState(0x3b, 1, -1, 2.0f);
    }

    if (bHasHealthDamage) {
        pTarget->m_nLastAttackerId = pAttacker->m_oid.m_nId;
        pTarget->m_nLastAttackStyle = pAttacker->GetActiveStyle();
        CGameEffect* pDmg = g_pClientExoApp->GetObjectManager()->CreateEffect(0x16, 0);
        pDmg->SetCreator(pAttackerId);
        pDmg->SetSubTypeB();
        pDmg->SetInteger(0, pAttacker->ComputeHealthDamage(nHealthDamage));
        pDmg->SetInteger(1, nParamB);
        pDmg->SetInteger(2, nParamA);
        pDmg->SetInteger(3, nDamageFlags);
        pDmg->SetInteger(4, pAttacker->GetActiveStyle());
        pDmg->SetGuardBreak(bGuardBreak);
        pDmg->m_nAttackIndex = nAttackIndex;
        pTarget->ApplyEffect(pDmg, 0, 0);
    }

    if (pAttacker->HasCombatFlag(0x17)) {
        CClientExoApp* pApp = g_pClientExoApp;
        CStyleTable* pStyleTable = pApp->m_pRules->m_pStyleTable;
        if (nStyleId >= pStyleTable->m_pStyleRange->m_nMinId) {
            int nDrainAmt = pStyleTable->m_aAttackEntries.GetEntry(nAttackIndex)->m_nChiDrain;
            if (nDrainAmt > 0 && pAttacker->GetCurrentChi() > 0) {
                CGameEffect* pCost = pApp->m_pObjectManager->CreateEffect(0xa, -nDrainAmt);
                pCost->SetCreator(&pAttacker->m_oid);
                pCost->m_nFlags |= 0x20;
                pCost->SetFloat(0, pAttacker->GetCreatureStats()->m_fChiDrainMultiplier);
                pAttacker->ApplyEffect(pCost, 0, 0);

                CGameEffect* pBonusDmg = g_pClientExoApp->GetObjectManager()->CreateEffect(0x16, nDrainAmt);
                pBonusDmg->SetCreator(&pAttacker->m_oid);
                pBonusDmg->m_nAttackIndex = pAttacker->GetActiveStyle();
                pBonusDmg->SetFloat(0, pAttacker->GetCreatureStats()->m_fChiDrainMultiplier);
                pBonusDmg->SetInteger(4, pAttacker->GetActiveStyle());
                pTarget->ApplyEffect(pBonusDmg, 0, 0);
            }
        }
    }

    if (bHasChiDamage) {
        CGameEffect* pChiDmg = g_pClientExoApp->GetObjectManager()->CreateEffect(0x17, 0);
        pChiDmg->SetCreator(pAttackerId);
        pChiDmg->SetSubTypeB();
        pChiDmg->SetInteger(0, pAttacker->ComputeChiDamage(nChiDamage));
        pChiDmg->SetInteger(3, nDamageFlags);
        pChiDmg->SetGuardBreak(bGuardBreak);
        pChiDmg->m_nAttackIndex = nAttackIndex;
        pTarget->ApplyEffect(pChiDmg, 0, 0);
    }

    if (bHasSpiritDamage) {
        CGameEffect* pSpiritDmg = g_pClientExoApp->GetObjectManager()->CreateEffect(0x18, 0);
        pSpiritDmg->SetCreator(pAttackerId);
        pSpiritDmg->SetSubTypeB();
        pSpiritDmg->SetInteger(0, pAttacker->ComputeSpiritDamage(nSpiritDamage));
        pSpiritDmg->SetInteger(3, nDamageFlags);
        pSpiritDmg->SetGuardBreak(bGuardBreak);
        pSpiritDmg->m_nAttackIndex = nAttackIndex;
        pTarget->ApplyEffect(pSpiritDmg, 0, 0);
    }

    if (bHasFocusDrain) {
        CGameEffect* pFocusDmg = g_pClientExoApp->GetObjectManager()->CreateEffect(0x19, 0);
        pFocusDmg->SetCreator(pAttackerId);
        pFocusDmg->SetSubTypeB();
        pFocusDmg->SetInteger(0, pAttacker->ComputeFocusDrain(nFocusDrain));
        pFocusDmg->SetInteger(3, nDamageFlags);
        pFocusDmg->SetGuardBreak(bGuardBreak);
        pFocusDmg->m_nAttackIndex = nAttackIndex;
        pTarget->ApplyEffect(pFocusDmg, 0, 0);
    }

    if (!bHadImmune && pTarget->HasCombatFlag(0x3a)) {
        pTarget->SetCombatState(0x3b, 0, -1, 2.0f);
    }
}
