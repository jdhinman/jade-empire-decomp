// Function: je_game_004e6b90
// Address:  0x004e6b90 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:26:23.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6b90
/*
 * Notes:
 * CStyleManager::HasMatchingSlotType (0x004e6b90, 203 bytes) checks whether a given combat-style slot (index 0..12) references an attribute/category ID in 2DA table 0x9F (columns 1..3) matching column 8 of 2DA table 0x50 for a specified item/style row.
 * 
 * Parameters & Key Offsets:
 * - Takes int nSlotIndex (valid range [0, 12]) and int nItemRow (row index into 2DA table 0x50).
 * - CStyleManager embeds SStyleSlot m_aSlots[13] at +0xa58, each entry 0x8c (140) bytes wide with int m_nRowId at +0x00.
 * - Queries g_pRules->m_pTwoDimArrays (+0x00)->Get2DA(0x9F) and Get2DA(0x50) (0x0065e030), reading integer entries via C2DA::GetINTEntry (0x00658500).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and returns 0 immediately if nSlotIndex < 0 or nSlotIndex >= 13.
 * 2. Fetches 2DA tables 0x9F (pTableA) and 0x50 (pTableB) and reads column 8 of row nItemRow from pTableB into nExpected (default 0).
 * 3. Loops column i = 1..3, reading pTableA->GetINTEntry(m_aSlots[nSlotIndex].m_nRowId, i, &nVal); if nVal > 0 and nVal == nExpected, sets nResult = 1 and breaks.
 * 4. Returns nResult with no state modifications.
 * 
 * Codegen Notes:
 * Assigning `nResult = 1; break;` (instead of `return 1;`) prevents constant folding of `nResult`, causing MSVC 7.1 to allocate the 8-byte stack frame (`sub esp, 0x8`), spill `nResult` at `[esp+0x10]/[esp+0x14]`, reload it on loop fallthrough, and emit a dedicated `mov eax, 1` epilogue on break while reusing the dead `nSlotIndex` argument slot for `nVal`.
 */

#include "je_common.h"

struct C2DA {
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

struct CTwoDimArrays {
    C2DA* Get2DA(int nTableId);
};

struct CRules {
    CTwoDimArrays* m_pTwoDimArrays; // +0x00
};

extern CRules* g_pRules;

struct SStyleSlot {
    int m_nRowId;
    uint8_t m_pad04[0x88]; // total sizeof = 0x8C (140 bytes)
};

class CStyleManager {
public:
    uint8_t m_pad00[0xA58];
    SStyleSlot m_aSlots[13]; // +0xA58

    int HasMatchingSlotType(int nSlotIndex, int nItemRow);
};

int CStyleManager::HasMatchingSlotType(int nSlotIndex, int nItemRow) {
    int nResult = 0;
    if (nSlotIndex < 0 || nSlotIndex >= 13) {
        return 0;
    }

    C2DA* pTableA = g_pRules->m_pTwoDimArrays->Get2DA(0x9F);
    C2DA* pTableB = g_pRules->m_pTwoDimArrays->Get2DA(0x50);
    int nExpected = 0;
    pTableB->GetINTEntry(nItemRow, 8, &nExpected);

    for (int i = 1; i <= 3; ++i) {
        int nVal = 0;
        pTableA->GetINTEntry(m_aSlots[nSlotIndex].m_nRowId, i, &nVal);
        if (nVal > 0 && nVal == nExpected) {
            nResult = 1;
            break;
        }
    }

    return nResult;
}
