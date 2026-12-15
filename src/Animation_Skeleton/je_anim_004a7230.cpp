// Function: je_anim_004a7230
// Address:  0x004a7230 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:56:48.566Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7230
/*
 * Notes:
 * CSkeletonChannelTable::CSkeletonChannelTable() is the default constructor for a fixed-size 30-entry (120-byte / 0x78-byte) skeleton/animation channel slot table embedded inside higher-level animation controller and skeleton objects (constructed by callers such as 0x4a6df0, 0x4a78f0, 0x4a7cd0, 0x4b0370, and 0x4fa090 in Animation_Skeleton.cpp).
 * 
 * Parameters & Layout:
 * - Calling convention: __thiscall (`this` in `ecx`, returns `this` in `eax`, 0 stack arguments).
 * - Member layout: `m_anChannelSlots[30]` at offsets `+0x00` through `+0x74` (30 contiguous 32-bit integers/pointers totaling 120 bytes).
 * 
 * Algorithm & Side Effects:
 * - Zero-initializes all 30 channel slots via a 30-iteration loop over a local pointer `pSlots = m_anChannelSlots`, clearing every entry to 0 with no heap allocation, external calls, or exception-handling state.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Copies `this` from `ecx` into `eax` (the constructor return register), zeroes `ecx` (`xor ecx, ecx`), and aliases the loop base pointer into `edx` (`mov edx, eax`).
 * - MSVC 7.1 fully unrolls the 30-iteration pointer-indexed loop into 30 sequential `mov DWORD PTR [edx+0x00..0x74], ecx` stores instead of emitting `rep stosd` (which `memset` would generate) or using `eax` directly (which direct field assignments generate).
 */

class CSkeletonChannelTable {
public:
    int m_anChannelSlots[30];

    CSkeletonChannelTable();
};

CSkeletonChannelTable::CSkeletonChannelTable() {
    int* pSlots = m_anChannelSlots;
    for (int i = 0; i < 30; ++i) {
        pSlots[i] = 0;
    }
}
