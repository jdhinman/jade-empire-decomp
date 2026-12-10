// Function: je_crt_00437fc0
// Address:  0x00437fc0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:10:56.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437fc0
/*
 * Notes:
 * Subsystem: Combat rules and 2DA modifier lookup (Engine_Runtime_CRT / CCombatModifier).
 * Role: CCombatModifier::GetStyleDamageBonus(int nStyleId, int nParam) computes the total floating-point combat style modifier by summing the base style table bonus with a global configuration bonus retrieved from 2DA table 0x5D.
 * Parameters and struct layout:
 * - this (ecx): CCombatModifier instance (unused in body; __thiscall ret 0x8).
 * - nStyleId ([esp+0x04]): style identifier validated to [0, 0xFFFF).
 * - nParam ([esp+0x08]): modifier parameter forwarded to CStyleTable::GetBaseStyleBonus.
 * - Globals: g_pRules (+0xAC m_pStyleTable, +0xB8 m_pConfig -> +0xB0 m_nBonusRow); g_p2DAManager (+0x00 m_pList -> Get2DA(0x5D) -> GetFloatEntry(nRow, 0x0B, &fExtra)).
 * Algorithm and edge cases:
 * If nStyleId < 0 or nStyleId >= 0xFFFF, returns 0.0f immediately. Otherwise calls g_pRules->m_pStyleTable->GetBaseStyleBonus(nStyleId, nParam) to obtain fBase, initializes fExtra = 0.0f, reads nRow from g_pRules->m_pConfig->m_nBonusRow, queries column 11 (0x0B) of 2DA ID 93 (0x5D) for that row into fExtra, and returns fExtra + fBase on x87 ST(0).
 * Modding hooks and codegen details:
 * Modders can rebalance global style damage scaling by editing column 11 of 2DA index 93 (0x5D) or modifying style-table entries. MSVC 7.1 reuses the two dead parameter stack slots [esp+0x04] and [esp+0x08] for fExtra and fBase, needing zero local stack allocation.
 */

#include "je_common.h"

class C2DATable {
public:
    void GetFloatEntry(int nRow, int nCol, float* pOutValue);
};

class C2DAList {
public:
    C2DATable* Get2DA(int nTableId);
};

class C2DAManager {
public:
    C2DAList* m_pList;
};

class CStyleTable {
public:
    float GetBaseStyleBonus(int nStyleId, int nParam);
};

class CRulesConfig {
public:
    unsigned char m_pad00[0xb0];
    int m_nBonusRow;
};

class CRules {
public:
    unsigned char m_pad00[0xac];
    CStyleTable* m_pStyleTable;
    unsigned char m_padb0[0x8];
    CRulesConfig* m_pConfig;
};

extern CRules* g_pRules;
extern C2DAManager* g_p2DAManager;

class CCombatModifier {
public:
    float GetStyleDamageBonus(int nStyleId, int nParam);
};

float CCombatModifier::GetStyleDamageBonus(int nStyleId, int nParam) {
    if (nStyleId < 0 || nStyleId >= 0xffff) {
        return 0.0f;
    }
    CStyleTable* pStyleTable = g_pRules->m_pStyleTable;
    float fBase = pStyleTable->GetBaseStyleBonus(nStyleId, nParam);
    int nRow = g_pRules->m_pConfig->m_nBonusRow;
    float fExtra = 0.0f;
    C2DAList* pList = g_p2DAManager->m_pList;
    pList->Get2DA(0x5d)->GetFloatEntry(nRow, 0xb, &fExtra);
    return fExtra + fBase;
}
