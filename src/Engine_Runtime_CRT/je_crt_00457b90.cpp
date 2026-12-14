// Function: je_crt_00457b90
// Address:  0x00457b90 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:54:48.944Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457b90
/*
 * Notes:
 * CAurAreaFogOfWar::SetVisibilityBit (Engine_Runtime_CRT.cpp) is a __thiscall mutator that validates a 0..31 bit index, sets the corresponding bit in a 32-bit bitmask field at offset +0x194, and invokes a member update routine to synchronize dependent state.
 * 
 * Struct layout (this in ECX):
 * - +0x194: unsigned int m_nVisibilityMask — 32-bit state bitmask updated via bitwise OR.
 * 
 * Parameters and behavior:
 * - Takes a single 32-bit signed integer parameter nBitIndex on the stack ([esp+0x4], callee-cleaned via ret 0x4).
 * - Validates that nBitIndex >= 0 (signed) and (unsigned int)nBitIndex < 32 (sizeof(unsigned int) * 8).
 * - When out of range (< 0 or >= 32), leaves the bitmask untouched, skips the state update call, and returns 0.
 * - When in range, sets bit (1u << nBitIndex) in m_nVisibilityMask, calls UpdateVisibilityState() on this, and returns 1.
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Preserves this in EAX while loading nBitIndex into ECX so CL is directly available for shl edx, cl.
 * - Emits test ecx, ecx; jl for the signed lower bound and cmp ecx, 0x20; jae for the unsigned upper bound resulting from comparing against sizeof(m_nVisibilityMask) * 8.
 * - Restores ECX from EAX before the member call and returns via separate ret 0x4 epilogues for the success (mov eax, 1) and failure (xor eax, eax) paths.
 */

#include "je_common.h"

class CAurAreaFogOfWar {
public:
    unsigned char m_pad00[0x194];
    unsigned int m_nVisibilityMask;

    void UpdateVisibilityState();
    int SetVisibilityBit(int nBitIndex);
};

int CAurAreaFogOfWar::SetVisibilityBit(int nBitIndex)
{
    if (nBitIndex >= 0 && (unsigned int)nBitIndex < sizeof(m_nVisibilityMask) * 8) {
        m_nVisibilityMask |= (1u << nBitIndex);
        UpdateVisibilityState();
        return 1;
    }
    return 0;
}
