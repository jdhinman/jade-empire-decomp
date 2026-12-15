// Function: je_game_004b7ea0
// Address:  0x004b7ea0 (399 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:08:58.854Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7ea0
/*
 * Notes:
 * Looks up a combat style's resource-cost condition and optional no-stat flag from the BioWare Aurora 2DA rules tables (`BioWare_GameLogic.cpp`).
 * 
 * Parameters & Key Offsets:
 * - `nStyleId` ([esp+0x38]): style row index in 2DA table `0x12` (styles table).
 * - `nExpectedStat` ([esp+0x3C]): expected resource stat ID (e.g., Chi/Focus/Health) to match against the cost entry's `Stat` column.
 * - `pOutNoStat` ([esp+0x40]): optional `int*` receiving the `NoStat` column value when non-null.
 * - `g_pRules` (`CRules*`, `+0x00 m_p2DAs`): provides `CTwoDimArrays*` via inline `Get2DAs()`, queried with `Get2DA(0x12)` and `Get2DA(0x41)`.
 * 
 * Algorithm & Side Effects:
 * - Reads `"StyleCost"` from 2DA `0x12` at row `nStyleId` into `nCostRow`; returns 0 if `nCostRow <= 0`.
 * - Fetches 2DA `0x41` (style costs table) and reads `"Stat"` at row `nCostRow` into `nStat` (reusing the dead `nStyleId` stack slot).
 * - If `nStat == nExpectedStat`, reads `"Condition"` into `nCondition`, and if `pOutNoStat != NULL`, reads `"NoStat"` directly into `*pOutNoStat`. Returns `nCondition`.
 * 
 * Codegen Notes:
 * - Implicit `const char*` -> `CExoStringEx` temporaries under SEH states 0..3 and inline `CRules::Get2DAs()` match all 115 instructions and exact scratch register phases.
 */

#include "je_common.h"

class CExoStringEx {
public:
    CExoStringEx(const char* pStr);
    ~CExoStringEx();

    char* m_sString;
    uint32_t m_nBufferLength;
    int m_nAllocId;
};

class C2DA {
public:
    void GetINTEntry(int nRow, const CExoStringEx& sColumn, int* pOutVal);
};

class CTwoDimArrays {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    CTwoDimArrays* Get2DAs() { return m_p2DAs; }
    CTwoDimArrays* m_p2DAs;
};

extern CRules* g_pRules;

int __stdcall GetStyleCostCondition(int nStyleId, int nExpectedStat, int* pOutNoStat) {
    int nCondition = 0;
    int nCostRow = 0;

    g_pRules->Get2DAs()->Get2DA(0x12)->GetINTEntry(nStyleId, "StyleCost", &nCostRow);
    if (nCostRow > 0) {
        C2DA* pCost2DA = g_pRules->Get2DAs()->Get2DA(0x41);
        int nStat = 0;
        pCost2DA->GetINTEntry(nCostRow, "Stat", &nStat);
        if (nStat == nExpectedStat) {
            pCost2DA->GetINTEntry(nCostRow, "Condition", &nCondition);
            if (pOutNoStat) {
                pCost2DA->GetINTEntry(nCostRow, "NoStat", pOutNoStat);
            }
        }
    }
    return nCondition;
}
