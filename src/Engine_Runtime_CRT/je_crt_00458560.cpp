// Function: je_crt_00458560
// Address:  0x00458560 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:43:52.230Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458560
/*
 * Notes:
 * MarkAnimationCompleted is a 3-argument __cdecl animation event callback in the Jade Empire animation subsystem that marks a CAnimationState instance as completed.
 * 
 * Parameters and key fields:
 * - nEventId ([esp+0x04]): animation event identifier (unused by this callback).
 * - nParam ([esp+0x08]): auxiliary event argument (unused by this callback).
 * - pState ([esp+0x0c]): pointer to the target CAnimationState object.
 * - pState+0x74 (m_bCompleted): 32-bit boolean completion flag set to 1.
 * 
 * Algorithm and side effects:
 * Loads the third stack parameter pState into eax and writes the immediate constant 1 to offset +0x74, signaling to the animation controller that the current track or transition has finished. No null check is performed; callers guarantee pState is valid.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy with zero stack frame and no callee-saved registers to three instructions (mov eax,[esp+0xc]; mov DWORD PTR [eax+0x74],1; ret), totaling 12 bytes.
 */

struct CAnimationState {
    unsigned char m_pad00[0x74];
    int m_bCompleted;
};

extern "C" void __cdecl MarkAnimationCompleted(int nEventId, int nParam, CAnimationState* pState) {
    pState->m_bCompleted = 1;
}
