// Function: je_crt_004724d0
// Address:  0x004724d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:02:12.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004724d0
/*
 * Notes:
 * CBitFlagFilter::TestCombinedFlags (0x004724d0, 17 B) combines two 32-bit bitmask arguments using bitwise OR and forwards the combined mask to TestFlagMask (0x00471b00) on the same object.
 * 
 * Parameters & Calling Convention:
 * - this (ecx): CBitFlagFilter instance passed unchanged in ecx to TestFlagMask (0x00471b00).
 * - nMaskA (unsigned int, [esp+0x04]): first bitmask operand.
 * - nMaskB (unsigned int, [esp+0x08]): second bitmask operand.
 * - Returns int in eax from TestFlagMask; cleans 8 bytes of stack arguments (ret 0x8).
 * 
 * Behavior & Invariants:
 * 1. Computes (nMaskA | nMaskB) in eax.
 * 2. Calls this->TestFlagMask(nMaskA | nMaskB) and returns its result directly.
 * 3. No local stack frame or member mutations occur inside this wrapper.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 5-instruction __thiscall forwarding wrapper (mov eax,[esp+4]; or eax,[esp+8]; push eax; call; ret 8) with zero frame overhead.
 */

struct CBitFlagFilter {
    int TestFlagMask(unsigned int nMask);
    int TestCombinedFlags(unsigned int nMaskA, unsigned int nMaskB);
};

int CBitFlagFilter::TestCombinedFlags(unsigned int nMaskA, unsigned int nMaskB) {
    return TestFlagMask(nMaskA | nMaskB);
}
