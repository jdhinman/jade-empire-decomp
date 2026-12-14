// Function: je_render_00630ed0
// Address:  0x00630ed0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:54:35.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630ed0
/*
 * Notes:
 * CAnimRangeController::StepTowardEnd (VA 0x00630ed0, Aurora_Renderer_D3D9.cpp) is a __thiscall (1 stack arg, ret 0x4) animation/emitter keyframe range iterator that steps a discrete frame index one unit toward the end bound of a floating-point range.
 * 
 * Struct Layout:
 * - this+0x9c: float m_fStartFrame (range start bound).
 * - this+0xa0: float m_fEndFrame (range end bound).
 * 
 * Parameters & Return Value:
 * - nFrame (esp+0x4): current integer frame index.
 * - Returns the next integer frame index closer to m_fEndFrame, or -1 if the range is empty (m_fStartFrame == m_fEndFrame) or the stepped index would pass m_fEndFrame.
 * 
 * Algorithm & Edge Cases:
 * 1. If m_fStartFrame == m_fEndFrame, returns -1 immediately (fucompp; test ah, 0x44; jnp).
 * 2. If m_fEndFrame < m_fStartFrame (reverse range), computes nNext = nFrame - 1 and returns nNext if (float)nNext >= m_fEndFrame, else -1.
 * 3. Otherwise (forward range), computes nNext = nFrame + 1 and returns nNext if (float)nNext <= m_fEndFrame, else -1.
 * 
 * Codegen Notes:
 * Computing nNext in a local integer rather than mutating nFrame in-place causes MSVC 7.1 (/O2 /G7) to keep nNext in edx, spill edx to [esp+0x4] for fild, and return via mov eax, edx, matching all 30 instructions with stack_delta=0.
 */

class CAnimRangeController {
public:
    unsigned char m_pad00[0x9c];
    float m_fStartFrame;
    float m_fEndFrame;

    int StepTowardEnd(int nFrame);
};

int CAnimRangeController::StepTowardEnd(int nFrame) {
    if (m_fStartFrame == m_fEndFrame) {
        return -1;
    }
    if (m_fEndFrame < m_fStartFrame) {
        int nNext = nFrame - 1;
        if ((float)nNext >= m_fEndFrame) {
            return nNext;
        }
    } else {
        int nNext = nFrame + 1;
        if ((float)nNext <= m_fEndFrame) {
            return nNext;
        }
    }
    return -1;
}
