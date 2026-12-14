// Function: je_crt_00459390
// Address:  0x00459390 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:56.313Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459390
/*
 * Notes:
 * CAnimBlendPair::CAnimBlendPair is the default constructor for an 8-byte animation blend pair/link struct, zero-initializing both pointer fields to NULL.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the uninitialized CAnimBlendPair object.
 * - this+0x00 (m_pFirst): first 32-bit pointer/slot initialized to 0.
 * - this+0x04 (m_pSecond): second 32-bit pointer/slot initialized to 0.
 * 
 * Algorithm and side effects:
 * Copies this into eax, writes immediate 0 to [eax+0x00] and [eax+0x04], and returns this in eax.
 * 
 * Compiler codegen notes:
 * For exactly two zero-initialized DWORDs, MSVC 7.1 /O2 emits two immediate mov DWORD PTR instructions rather than xor reg,reg, producing 4 instructions totaling 16 bytes.
 */

struct CAnimBlendPair {
    void* m_pFirst;
    void* m_pSecond;

    CAnimBlendPair();
};

CAnimBlendPair::CAnimBlendPair() {
    m_pFirst = 0;
    m_pSecond = 0;
}
