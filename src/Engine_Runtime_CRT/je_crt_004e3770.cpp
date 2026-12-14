// Function: je_crt_004e3770
// Address:  0x004e3770 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:57.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3770
/*
 * Notes:
 * CTimerBlock::CTimerBlock is the default constructor for a 16-byte timer/state block in the game logic subsystem, clearing all four 32-bit fields to zero.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the uninitialized CTimerBlock object.
 * - this+0x00 (m_nStartTime), +0x04 (m_nElapsed), +0x08 (m_nDuration), +0x0c (m_nFlags): four 32-bit fields all initialized to 0.
 * 
 * Algorithm and side effects:
 * Moves this into eax, clears ecx via xor ecx,ecx, and stores 0 to offsets +0x08, +0x04, +0x0c, and +0x00 in sequence, returning this in eax.
 * 
 * Compiler codegen notes:
 * Ordering the four zero assignments as +0x08, +0x04, +0x0c, +0x00 matches MSVC 7.1's exact 7-instruction store order (16 bytes, zero stack frame).
 */

struct CTimerBlock {
    int m_nStartTime;
    int m_nElapsed;
    int m_nDuration;
    int m_nFlags;

    CTimerBlock();
};

CTimerBlock::CTimerBlock() {
    m_nDuration = 0;
    m_nElapsed = 0;
    m_nFlags = 0;
    m_nStartTime = 0;
}
