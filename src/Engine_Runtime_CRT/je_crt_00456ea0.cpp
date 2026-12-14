// Function: je_crt_00456ea0
// Address:  0x00456ea0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:50.614Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456ea0
/*
 * Notes:
 * Subsystem & Role:
 * Bounds-checked fixed string-table accessor CNameTable::GetNameAt. Validates that nIndex lies within [0, 9] and returns m_aszNames[nIndex] from offset +0x68, or a pointer to the empty string literal "" (0x006E1635) if out of range.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CNameTable* containing const char* m_aszNames[10] at +0x68.
 * - nIndex ([esp+0x04]): int zero-based entry index (valid range 0..9).
 * 
 * Algorithm & Side Effects:
 * 1. Checks nIndex < 0 (jl) and nIndex >= 10 (jge); returns "" on bounds failure.
 * 2. Returns m_aszNames[nIndex] via mov eax, [ecx + eax*4 + 0x68] (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 bounds-checked string pointer lookup with zero stack delta.
 */

class CNameTable {
public:
    unsigned char m_pad00[0x68];
    const char* m_aszNames[10];

    const char* GetNameAt(int nIndex) const;
};

const char* CNameTable::GetNameAt(int nIndex) const {
    if (nIndex < 0 || nIndex >= 10) {
        return "";
    }
    return m_aszNames[nIndex];
}
