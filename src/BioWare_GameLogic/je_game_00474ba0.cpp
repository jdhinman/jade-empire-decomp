// Function: je_game_00474ba0
// Address:  0x00474ba0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:24:31.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474ba0
/*
 * Notes:
 * Subsystem & Role:
 * Bounds-checked byte array getter CByteFlagArray::GetFlagAt in BioWare_GameLogic.cpp. Validates that nIndex lies in [0, m_nCount - 1] and returns the byte element at m_pFlags[nIndex], or 0 if out of range.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CByteFlagArray* containing int m_nCount at +0x04 and uint8_t* m_pFlags at +0x1C.
 * - nIndex ([esp+0x04]): int zero-based array index.
 * 
 * Algorithm & Side Effects:
 * 1. Checks nIndex < 0 (jl) and nIndex >= m_nCount (jge); returns 0 (xor al, al; ret 0x4) on bounds violation.
 * 2. Loads m_pFlags (+0x1C) into ECX, reads m_pFlags[nIndex] into AL, and returns (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 8-bit bounds-checked accessor cleanly with zero stack delta.
 */

class CByteFlagArray {
public:
    unsigned char m_pad00[0x4];
    int m_nCount;
    unsigned char m_pad08[0x14];
    uint8_t* m_pFlags;

    uint8_t GetFlagAt(int nIndex) const;
};

uint8_t CByteFlagArray::GetFlagAt(int nIndex) const {
    if (nIndex < 0 || nIndex >= m_nCount) {
        return 0;
    }
    return m_pFlags[nIndex];
}
