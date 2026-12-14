// Function: je_game_00474930
// Address:  0x00474930 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:43.649Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474930
/*
 * Notes:
 * Subsystem & Role:
 * Bounds-checked index setter CSelectionRange::SetCurrentIndex in BioWare_GameLogic.cpp. Validates that nIndex lies within [0, m_nCount - 1] before updating m_nCurrentIndex (+0x00), returning 1 on success or 0 if out of range.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CSelectionRange* containing:
 *   - +0x00: int m_nCurrentIndex (updated when nIndex is valid).
 *   - +0x04: int m_nCount (upper exclusive bound).
 * - nIndex ([esp+0x04]): int candidate index.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes return value EAX = 0 and loads nIndex into EDX.
 * 2. Checks nIndex >= 0 and nIndex < m_nCount; if valid, stores m_nCurrentIndex = nIndex and sets EAX = 1.
 * 3. Returns EAX and cleans 4 bytes via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Initializing local int bSuccess = 0 before the bounds check matches the exact xor eax, eax placement and single return epilogue across all 9 instructions.
 */

class CSelectionRange {
public:
    int m_nCurrentIndex;
    int m_nCount;

    int SetCurrentIndex(int nIndex);
};

int CSelectionRange::SetCurrentIndex(int nIndex) {
    int bSuccess = 0;
    if (nIndex >= 0 && nIndex < m_nCount) {
        m_nCurrentIndex = nIndex;
        bSuccess = 1;
    }
    return bSuccess;
}
