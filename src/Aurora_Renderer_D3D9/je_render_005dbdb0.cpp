// Function: je_render_005dbdb0
// Address:  0x005dbdb0 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:28:21.479Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbdb0
/*
 * Notes:
 * CAurViewportRect::SetScaledRect populates a four-integer screen-space viewport or scissor rectangle by scaling logical integer coordinates against the renderer's global horizontal and vertical resolution scale factors. The method uses the __thiscall convention with this pointing to a 16-byte rectangle structure containing four 32-bit signed integers: m_nLeft at offset +0x00, m_nTop at offset +0x04, m_nRight at offset +0x08, and m_nBottom at offset +0x0C. It accepts four 32-bit integer parameters (nLeft, nTop, nRight, nBottom) passed on the stack and cleans up 16 bytes on return (ret 0x10).
 * 
 * For each coordinate, the function converts the integer argument to floating point, multiplies horizontal coordinates (nLeft and nRight) by g_fViewportScaleX and vertical coordinates (nTop and nBottom) by g_fViewportScaleY (both defaulting to 1.0f at base 640x480 resolution), and truncates the result back to a 32-bit signed integer stored directly into the corresponding member field. There are no bounds checks, clamping, or side effects outside the target rectangle object.
 * 
 * Under MSVC 7.1 /O2, each (int)((float)n * fScale) conversion inlines the x87 truncation sequence (fnstcw, setting round-toward-zero bits 0x0C00 in the control word, fldcw, fistp directly into [ecx+offset], and restoring the original control word) without calling _ftol2, reusing stack slots [esp+0x8] and [esp+0xc] for the saved and modified FPU control words.
 */

extern float g_fViewportScaleX;
extern float g_fViewportScaleY;

class CAurViewportRect {
public:
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;

    void SetScaledRect(int nLeft, int nTop, int nRight, int nBottom);
};

void CAurViewportRect::SetScaledRect(int nLeft, int nTop, int nRight, int nBottom) {
    m_nLeft = (int)((float)nLeft * g_fViewportScaleX);
    m_nTop = (int)((float)nTop * g_fViewportScaleY);
    m_nRight = (int)((float)nRight * g_fViewportScaleX);
    m_nBottom = (int)((float)nBottom * g_fViewportScaleY);
}
