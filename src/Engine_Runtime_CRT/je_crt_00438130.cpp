// Function: je_crt_00438130
// Address:  0x00438130 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:22:34.340Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438130
/*
 * Notes:
 * CCombatEvaluator::CheckCounterMove determines whether a creature can execute a counter or special combat move (move type 0x101) based on its current stamina, active fighting style, move index, and rank-derived probability stat. It takes a CCreature* pointer and an integer nMoveIndex via two stack arguments (ret 0x8) and returns 1 if the check succeeds or 0 otherwise.
 * 
 * First, it reads m_fStamina at pCreature->m_pStats (+0x620)->+0x14 and verifies that stamina is strictly greater than 5.0f. Next, it fetches the combat style table at g_pGameApp->m_pCombatManager (+0xac)->m_pData (+0xc)->m_StyleTable (+0x4c) and queries the creature's active style via virtual CCreature::GetActiveStyle() (vtable slot 71, offset +0x11c). It bounds-checks the unsigned style ID against m_nStyleCount (+0x4) and confirms the 0xbc-byte style slot's data pointer at m_pStyles[nStyle].m_pData (+0x0) is non-null.
 * 
 * When nMoveIndex is within [0, GetStyleEntry(nStyle)->m_nMoveCount) and GetMove(nMoveIndex)->m_nMoveType (+0x10) equals 0x101, it loads the rank stat integer from CCreatureStats+0x170 into a local int, multiplies it by 0.01f, and invokes CCreatureStats::RollChance(float). Under MSVC 7.1 (/O2), binding nPct to a local integer (or reading it through an inline getter) causes the compiler to spill eax into the dead pCreature parameter slot [esp+0x14] before fild instead of folding fild directly from [ecx+0x170], matching all 67 instructions identically.
 */

struct CCreatureStats {
    unsigned char m_pad00[0x14];
    float m_fStamina;
    unsigned char m_pad18[0x158];
    int m_nRankStat7;

    int RollChance(float fProbability);
};

class CCreature {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70();
    virtual unsigned int GetActiveStyle();

    unsigned char m_pad04[0x61c];
    CCreatureStats* m_pStats;
};

struct CMoveEntry {
    unsigned char m_pad00[0x10];
    int m_nMoveType;
};

struct CStyleEntry {
    void* m_pData;
    int m_nMoveCount;
    unsigned char m_pad08[0xb4];

    CMoveEntry* GetMove(int nIndex);
};

struct CCombatStyleTable {
    CStyleEntry* m_pStyles;
    unsigned int m_nStyleCount;

    CStyleEntry* GetStyleEntry(unsigned int nStyle);
};

struct CCombatData {
    unsigned char m_pad00[0x4c];
    CCombatStyleTable m_StyleTable;

    CCombatStyleTable* GetStyleTable() { return &m_StyleTable; }
};

struct CCombatManager {
    unsigned char m_pad00[0xc];
    CCombatData* m_pData;
};

struct CGameApp {
    unsigned char m_pad00[0xac];
    CCombatManager* m_pCombatManager;
};

extern CGameApp* g_pGameApp;

class CCombatEvaluator {
public:
    int CheckCounterMove(CCreature* pCreature, int nMoveIndex);
};

int CCombatEvaluator::CheckCounterMove(CCreature* pCreature, int nMoveIndex) {
    int bResult = 0;
    if (pCreature->m_pStats->m_fStamina > 5.0f) {
        CCombatStyleTable* pTable = g_pGameApp->m_pCombatManager->m_pData->GetStyleTable();
        if (pTable) {
            unsigned int nStyle = pCreature->GetActiveStyle();
            if (nStyle < pTable->m_nStyleCount && pTable->m_pStyles[nStyle].m_pData != 0) {
                if (nMoveIndex >= 0 && nMoveIndex < pTable->GetStyleEntry(pCreature->GetActiveStyle())->m_nMoveCount) {
                    if (pTable->GetStyleEntry(pCreature->GetActiveStyle())->GetMove(nMoveIndex)->m_nMoveType == 0x101) {
                        int nPct = pCreature->m_pStats->m_nRankStat7;
                        if (pCreature->m_pStats->RollChance((float)nPct * 0.01f)) {
                            bResult = 1;
                        }
                    }
                }
            }
        }
    }
    return bResult;
}
