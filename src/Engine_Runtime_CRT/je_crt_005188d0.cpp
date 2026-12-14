// Function: je_crt_005188d0
// Address:  0x005188d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:06:45.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005188d0
/*
 * Notes:
 * CGuiExtentRect::HasNonZeroExtent (0x005188d0, 17 B) tests whether either of the two 32-bit fields at offsets +0x10 and +0x14 (typically width/height or 64-bit counter low/high) is non-zero, returning 1 if non-zero and 0 if both are zero.
 * 
 * Parameters & Layout:
 * - this (ecx): CGuiExtentRect instance storing m_nWidth (+0x10) and m_nHeight (+0x14).
 * - No stack parameters; returns int (0 or 1) in eax.
 * 
 * Behavior & Invariants:
 * 1. Bitwise-ORs [ecx+0x10] and [ecx+0x14] to check if any bit across both fields is set.
 * 2. Returns 1 if non-zero, otherwise clears eax and returns 0.
 * 3. Read-only query with no side effects.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 7-instruction __thiscall leaf predicate (mov eax,[ecx+0x10]; or eax,[ecx+0x14]; je; mov eax,1; ret; xor eax,eax; ret) in 17 bytes.
 */

struct CGuiExtentRect {
    unsigned char m_pad00[0x10];
    __int64 m_nExtent64;

    int HasNonZeroExtent();
};

int CGuiExtentRect::HasNonZeroExtent() {
    if (m_nExtent64 != 0) {
        return 1;
    }
    return 0;
}
