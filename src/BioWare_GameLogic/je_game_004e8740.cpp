// Function: je_game_004e8740
// Address:  0x004e8740 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:30:31.185Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8740
/*
 * Notes:
 * LookupTierColumn6ByRange (VA 0x004e8740, 144 bytes, BioWare_GameLogic.cpp) performs a 7-row range lookup in 2DA table 0xA4 (164) to map an integer score/metric into its corresponding column-6 tier attribute. It is a direct sibling to LookupTierValueByRange (VA 0x004e8570), querying column 6 instead of column 3.
 * 
 * Globals and callees:
 * - g_pRules (0x0076c928): pointer to CRulesSystem; offset +0x00 holds CTwoDimArrays* m_pTwoDimArrays.
 * - CTwoDimArrays::Get2DA (0x0065e030): fetches the C2DA* table for index 0xA4 (164), returning NULL if unavailable.
 * - C2DA::GetINTEntry (0x00658500): reads an integer cell at (nRow, nColumn) into an output int32_t pointer and returns non-zero on success.
 * 
 * Algorithm and side effects:
 * 1. Retrieves C2DA* p2DA = g_pRules->m_pTwoDimArrays->Get2DA(0xA4); returns 0 immediately if NULL.
 * 2. Iterates nRow from 0 to 6 inclusive (7 rows), reading lower bound column 1 (nMin) and upper bound column 2 (nMax) via the inline C2DA::GetInt helper (defaulting to 0 on read failure).
 * 3. When nMin <= nScore && nScore <= nMax, reads and returns column 6 via p2DA->GetInt(nRow, 6).
 * 4. Returns 0 if nScore falls outside all 7 row ranges.
 * 
 * Compiler codegen notes:
 * Inlining C2DA::GetInt (`return GetINTEntry(nRow, nCol, &nValue) ? nValue : 0`) causes MSVC 7.1 (/O2 /G7) to emit the branchless `neg reg; sbb reg, reg; and reg, [esp+...]` pattern for all three lookups, reuse the dead nScore parameter slot ([esp+0x18]) for columns 1 and 6 while keeping a single 4-byte local (`push ecx`) for column 2, and preserve nScore in EBP across the loop (65/65 instructions exact, stack_delta=0).
 */

#include "je_common.h"

class C2DA {
public:
    int32_t GetINTEntry(int32_t nRow, int32_t nColumn, int32_t* pnValue);

    inline int32_t GetInt(int32_t nRow, int32_t nColumn) {
        int32_t nValue;
        return GetINTEntry(nRow, nColumn, &nValue) ? nValue : 0;
    }
};

class CTwoDimArrays {
public:
    C2DA* Get2DA(int32_t nTableId);
};

class CRulesSystem {
public:
    CTwoDimArrays* m_pTwoDimArrays;
};

extern CRulesSystem* g_pRules;

int32_t __stdcall LookupTierColumn6ByRange(int32_t nScore) {
    C2DA* p2DA = g_pRules->m_pTwoDimArrays->Get2DA(0xA4);
    if (!p2DA) {
        return 0;
    }

    for (int32_t nRow = 0; nRow < 7; ++nRow) {
        int32_t nMin = p2DA->GetInt(nRow, 1);
        int32_t nMax = p2DA->GetInt(nRow, 2);
        if (nScore >= nMin && nScore <= nMax) {
            return p2DA->GetInt(nRow, 6);
        }
    }

    return 0;
}
