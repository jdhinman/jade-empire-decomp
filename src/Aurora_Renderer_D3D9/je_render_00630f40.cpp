// Function: je_render_00630f40
// Address:  0x00630f40 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:54:46.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630f40
/*
 * Notes:
 * CAnimRangeController::StepTowardStart (VA 0x00630f40, Aurora_Renderer_D3D9.cpp) is the twin __thiscall (1 stack arg, ret 0x4) companion to StepTowardEnd (VA 0x00630ed0), stepping a discrete animation/emitter frame index one unit back toward the start bound of a floating-point range.
 * 
 * Struct Layout:
 * - this+0x9c: float m_fStartFrame (range start bound).
 * - this+0xa0: float m_fEndFrame (range end bound).
 * 
 * Parameters & Return Value:
 * - nFrame (esp+0x4): current integer frame index.
 * - Returns the next integer frame index closer to m_fStartFrame, or -1 if the range is empty (m_fStartFrame == m_fEndFrame) or the stepped index would pass m_fStartFrame.
 * 
 * Algorithm & Edge Cases:
 * 1. If m_fStartFrame == m_fEndFrame, returns -1 immediately (fucompp; test ah, 0x44; jnp).
 * 2. If m_fEndFrame < m_fStartFrame (reverse range), computes nNext = nFrame + 1 and returns nNext if (float)nNext <= m_fStartFrame, else -1.
 * 3. Otherwise (forward range), computes nNext = nFrame - 1 and returns nNext if (float)nNext >= m_fStartFrame, else -1.
 * 
 * Codegen Notes:
 * Using local int nNext = nFrame +/- 1 with a shared tail return -1 reproduces MSVC 7.1 (/O2 /G7) codegen identically (30/30 instructions, stack_delta=0), keeping nNext in edx and spilling to [esp+0x4] for fild comparison against [ecx+0x9c].
 */

class CAnimRangeController {
public:
    unsigned char m_pad00[0x9c];
    float m_fStartFrame;
    float m_fEndFrame;

    int StepTowardStart(int nFrame);
};

int CAnimRangeController::StepTowardStart(int nFrame) {
    if (m_fStartFrame == m_fEndFrame) {
        return -1;
    }
    if (m_fEndFrame < m_fStartFrame) {
        int nNext = nFrame + 1;
        if ((float)nNext <= m_fStartFrame) {
            return nNext;
        }
    } else {
        int nNext = nFrame - 1;
        if ((float)nNext >= m_fStartFrame) {
            return nNext;
        }
    }
    return -1;
}
