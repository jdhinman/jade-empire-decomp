// Function: je_game_004e8570
// Address:  0x004e8570 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:29:32.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8570
/*
 * Notes:
 * LookupTierValueByRange (VA 0x004e8570, 144 bytes, BioWare_GameLogic.cpp) performs a 7-row range lookup in 2DA table 0xA4 (164) to map an integer score/metric into its corresponding tier or bonus value from column 3.
 * 
 * Globals and callees:
 * - g_pRules (0x0076c928): pointer to CRulesSystem; offset +0x00 holds CTwoDimArrays* m_pTwoDimArrays.
 * - CTwoDimArrays::Get2DA (0x0065e030): retrieves the C2DA* pointer for table index 0xA4 (164). Returns NULL if the 2DA table is unavailable.
 * - C2DA::GetINTEntry (0x00658500): reads an integer cell at (nRow, nColumn) into an output int32_t pointer and returns non-zero on success.
 * 
 * Algorithm and side effects:
 * 1. Fetches C2DA* p2DA = g_pRules->m_pTwoDimArrays->Get2DA(0xA4). If NULL, returns 0 immediately.
 * 2. Iterates nRow from 0 to 6 inclusive (7 rows). For each row, reads column 1 (nMin) and column 2 (nMax) via the inline C2DA::GetInt helper (defaulting to 0 if GetINTEntry fails).
 * 3. If nMin <= nScore && nScore <= nMax, reads and returns column 3 via p2DA->GetInt(nRow, 3).
 * 4. If no row range matches nScore, returns 0.
 * 
 * Compiler codegen notes:
 * Inlining C2DA::GetInt(nRow, nCol) (`return GetINTEntry(nRow, nCol, &nValue) ? nValue : 0`) causes MSVC 7.1 (/O2 /G7) to emit the branchless `neg reg; sbb reg, reg; and reg, [esp+...]` idiom for all three calls, reuse the dead nScore parameter slot ([esp+0x18]) for columns 1 and 3 while allocating a single 4-byte local (`push ecx`) for column 2, and save nScore in EBP across the loop (65/65 instructions exact, stack_delta=0).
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

int32_t __stdcall LookupTierValueByRange(int32_t nScore) {
    C2DA* p2DA = g_pRules->m_pTwoDimArrays->Get2DA(0xA4);
    if (!p2DA) {
        return 0;
    }

    for (int32_t nRow = 0; nRow < 7; ++nRow) {
        int32_t nMin = p2DA->GetInt(nRow, 1);
        int32_t nMax = p2DA->GetInt(nRow, 2);
        if (nScore >= nMin && nScore <= nMax) {
            return p2DA->GetInt(nRow, 3);
        }
    }

    return 0;
}
