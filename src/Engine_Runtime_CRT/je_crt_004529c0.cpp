// Function: je_crt_004529c0
// Address:  0x004529c0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:45:19.594Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004529c0
/*
 * Notes:
 * CAnimationTrack::CAnimationTrack is the default constructor for a 12-byte animation track/array container in the Jade Empire animation subsystem, zero-initializing its pointer, count, and capacity fields.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the uninitialized CAnimationTrack object.
 * - this+0x00 (m_pFrames): pointer to the dynamically allocated frame array (initialized to NULL).
 * - this+0x04 (m_nFrameCount): active number of frames (initialized to 0).
 * - this+0x08 (m_nCapacity): allocated element capacity (initialized to 0).
 * 
 * Algorithm and side effects:
 * Copies this into eax (the required __thiscall constructor return value), clears ecx via xor ecx,ecx, and stores 0 to +0x04, +0x08, and +0x00 in that order, leaving the container in a valid empty state.
 * 
 * Compiler codegen notes:
 * Writing the member initializations in the order m_nFrameCount, m_nCapacity, m_pFrames matches MSVC 7.1's exact 6-instruction store sequence (13 bytes, zero stack frame).
 */

struct CAnimationTrack {
    void* m_pFrames;
    int m_nFrameCount;
    int m_nCapacity;

    CAnimationTrack();
};

CAnimationTrack::CAnimationTrack() {
    m_nFrameCount = 0;
    m_nCapacity = 0;
    m_pFrames = 0;
}
