// Function: je_crt_0051e860
// Address:  0x0051e860 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:32:16.847Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e860
/*
 * Notes:
 * Subsystem & Role:
 * Bounds-checked 4-element UI texture accessor CUIControl::GetStateTexture. Validates that nStateIndex lies within [0, 3] and returns m_apStateTextures[nStateIndex] from offset +0x98, or NULL if out of range.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CUIControl* with void* m_apStateTextures[4] at +0x98.
 * - nStateIndex ([esp+0x04]): int zero-based state index (valid range 0..3).
 * 
 * Algorithm & Side Effects:
 * 1. Checks nStateIndex < 0 (jl) and nStateIndex >= 4 (jge); returns NULL on bounds failure.
 * 2. Loads and returns [ecx + eax*4 + 0x98] (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 bounds-checked array getter cleanly.
 */

class CUIControl {
public:
    unsigned char m_pad00[0x98];
    void* m_apStateTextures[4];

    void* GetStateTexture(int nStateIndex) const;
};

void* CUIControl::GetStateTexture(int nStateIndex) const {
    if (nStateIndex < 0 || nStateIndex >= 4) {
        return 0;
    }
    return m_apStateTextures[nStateIndex];
}
