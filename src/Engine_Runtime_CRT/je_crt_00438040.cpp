// Function: je_crt_00438040
// Address:  0x00438040 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:59:31.222Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438040
/*
 * Notes:
 * CCombatCalculator::CalculateAttackValue(int32_t nAttackId, int32_t nMoveIndex) (0x00438040, 235 bytes) computes an attack's effective scalar value by combining a 2DA-scaled base creature stat (or fallback combat-rules value) with a difficulty-table additive bonus.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> ebp): CCombatCalculator instance.
 *   - +0x04 (CCombatOwner* m_pOwner): owning creature/actor whose vtable slot +0x13c (GetStats) returns CCreatureStats* with m_fBaseAttack at +0xb4.
 *   - +0x98 (float m_fDefaultValue): returned immediately when nAttackId < 0.
 * - nAttackId (stack +0x4 -> edi), nMoveIndex (stack +0x8 -> ebx): combat attack and move identifiers.
 * - Globals: g_pAppManager (0x0076c924) with m_pCombatRules (+0xac) and m_pGameOptions (+0xb8, difficulty row at +0xb0); g_pResourceManager (0x0076c928) with m_p2DAManager (+0x00).
 * 
 * Algorithm & Side Effects:
 * 1. Returns m_fDefaultValue if nAttackId < 0.
 * 2. Queries g_pAppManager->GetCombatRules()->GetAttackScaleRow(nAttackId, nMoveIndex) (0x00436940).
 * 3. If nRow > 0, fetches m_pOwner->GetStats()->m_fBaseAttack and reads float column 4 of 2DA table 0xd (GetTable 0x0065e030, GetFloat 0x00658410). If the scale > 0.0f, computes fBase * fScale.
 * 4. Otherwise falls back to g_pAppManager->GetCombatRules()->GetFallbackDamage(nAttackId, nMoveIndex) (0x004368b0).
 * 5. Reads float column 0xb of 2DA table 0x5d indexed by m_pGameOptions->m_nDifficultyRow into fBonus and returns fBonus + fResult on x87 ST(0).
 * 
 * Codegen Notes:
 * Using inline accessor getters on CAppManager and CResourceManager, a bool bGotScale flag sharing one fallback call site, and a local nDiff variable before the second 2DA lookup reproduces MSVC 7.1's exact ebp/ebx register coloring, stack-slot reuse of arg0/arg1 for fBonus/fBase, and instruction scheduling.
 */

struct C2DATable {
    void GetFloat(int32_t nRow, int32_t nCol, float* pOut);
};

struct C2DAManager {
    C2DATable* GetTable(int32_t nTableId);
};

struct CResourceManager {
    C2DAManager* m_p2DAManager;
    C2DAManager* Get2DAManager() { return m_p2DAManager; }
};

extern CResourceManager* g_pResourceManager;

struct CCreatureStats {
    uint8_t m_pad00[0xb4];
    float m_fBaseAttack;
};

class CCombatOwner {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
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
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual CCreatureStats* GetStats();
};

class CCombatRules {
public:
    int32_t GetAttackScaleRow(int32_t nAttackId, int32_t nMoveIndex);
    float GetFallbackDamage(int32_t nAttackId, int32_t nMoveIndex);
};

struct CGameOptions {
    uint8_t m_pad00[0xb0];
    int32_t m_nDifficultyRow;
};

struct CAppManager {
    uint8_t m_pad00[0xac];
    CCombatRules* m_pCombatRules;
    uint8_t m_padB0[0x8];
    CGameOptions* m_pGameOptions;
    CCombatRules* GetCombatRules() { return m_pCombatRules; }
    CGameOptions* GetGameOptions() { return m_pGameOptions; }
};

extern CAppManager* g_pAppManager;

class CCombatCalculator {
public:
    uint8_t m_pad00[0x4];
    CCombatOwner* m_pOwner;
    uint8_t m_pad08[0x90];
    float m_fDefaultValue;

    float CalculateAttackValue(int32_t nAttackId, int32_t nMoveIndex);
};

float CCombatCalculator::CalculateAttackValue(int32_t nAttackId, int32_t nMoveIndex) {
    float fResult = 0.0f;
    if (nAttackId < 0) {
        return m_fDefaultValue;
    }

    int32_t nRow = g_pAppManager->GetCombatRules()->GetAttackScaleRow(nAttackId, nMoveIndex);
    bool bGotScale = false;
    if (nRow > 0) {
        float fBase = m_pOwner->GetStats()->m_fBaseAttack;
        g_pResourceManager->Get2DAManager()->GetTable(0xd)->GetFloat(nRow, 4, &fResult);
        if (fResult > 0.0f) {
            fResult = fBase * fResult;
            bGotScale = true;
        }
    }
    if (!bGotScale) {
        fResult = g_pAppManager->GetCombatRules()->GetFallbackDamage(nAttackId, nMoveIndex);
    }

    int32_t nDiff = g_pAppManager->GetGameOptions()->m_nDifficultyRow;
    float fBonus = 0.0f;
    g_pResourceManager->Get2DAManager()->GetTable(0x5d)->GetFloat(nDiff, 0xb, &fBonus);
    return fBonus + fResult;
}
