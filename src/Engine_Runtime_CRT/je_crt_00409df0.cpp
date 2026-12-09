// Function: je_crt_00409df0
// Address:  0x00409df0 (229 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:48:54.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00409df0
/*
 * Notes:
 * Processes directional, latch, state-toggle, and reset inputs for a debug animation/model preview viewer mode (Engine_Runtime_CRT.cpp, called from mode dispatcher at 0x0040b560).
 * 
 * Parameters and Struct Layout (CDebugViewerMode::ProcessViewerInput, __thiscall, ret 0x4):
 * - this (CDebugViewerMode*): +0x3c int m_bCurrentState, +0x40 int m_bTargetState, +0x44 int m_bStateChanged; ResetPreview() at 0x004aa760.
 * - pInput (CDebugInputState*, [esp+0x4]): +0x00 int m_bResetPressed, +0x1c int m_nHorizontalDir, +0x38 int m_nVerticalDir, +0x54 int m_bToggleStatePressed, +0x8c int m_nLatchDir.
 * - Global g_pAnimPreview (0x0076c964): CAnimPreviewController* with PlayPreviewAnimation(const char*, int, int) at 0x004a95f0.
 * 
 * Algorithm and Side Effects:
 * - Checks three tri-state (-1 / 0 / +1) input axes in order, invoking g_pAnimPreview->PlayPreviewAnimation(name, 1, 0) and returning immediately on the first non-zero axis:
 *   - m_nHorizontalDir: -1 -> "left", +1 -> "right".
 *   - m_nVerticalDir: -1 -> "down", +1 -> "up".
 *   - m_nLatchDir: -1 -> "closed", +1 -> "open".
 * - If no directional/latch input triggered, checks m_bToggleStatePressed: sets m_bStateChanged = 1 and sets m_bTargetState to 0 if m_bCurrentState != 0, else 1.
 * - Finally, if m_bResetPressed != 0, calls ResetPreview() (0x004aa760).
 * 
 * Compiler Codegen Notes:
 * - Duplicating m_bStateChanged = 1 inside both branches of if (m_bCurrentState != 0) prevents MSVC 7.1 (/O2) from folding the toggle into sete al, instead head-hoisting mov DWORD PTR [ecx+0x44], 1 above je while keeping the explicit branch/jump stores to [ecx+0x40].
 */

struct CDebugInputState {
    int m_bResetPressed;        // +0x00
    unsigned char m_pad04[0x18];
    int m_nHorizontalDir;       // +0x1c
    unsigned char m_pad20[0x18];
    int m_nVerticalDir;         // +0x38
    unsigned char m_pad3C[0x18];
    int m_bToggleStatePressed;  // +0x54
    unsigned char m_pad58[0x34];
    int m_nLatchDir;            // +0x8c
};

struct CAnimPreviewController {
    void PlayPreviewAnimation(const char* szName, int bLoop, int nFlags);
};

extern CAnimPreviewController* g_pAnimPreview;

struct CDebugViewerMode {
    unsigned char m_pad00[0x3c];
    int m_bCurrentState;        // +0x3c
    int m_bTargetState;         // +0x40
    int m_bStateChanged;        // +0x44

    void ResetPreview();
    void ProcessViewerInput(CDebugInputState* pInput);
};

void CDebugViewerMode::ProcessViewerInput(CDebugInputState* pInput)
{
    if (pInput->m_nHorizontalDir == -1) {
        g_pAnimPreview->PlayPreviewAnimation("left", 1, 0);
        return;
    }
    if (pInput->m_nHorizontalDir == 1) {
        g_pAnimPreview->PlayPreviewAnimation("right", 1, 0);
        return;
    }
    if (pInput->m_nVerticalDir == -1) {
        g_pAnimPreview->PlayPreviewAnimation("down", 1, 0);
        return;
    }
    if (pInput->m_nVerticalDir == 1) {
        g_pAnimPreview->PlayPreviewAnimation("up", 1, 0);
        return;
    }
    if (pInput->m_nLatchDir == -1) {
        g_pAnimPreview->PlayPreviewAnimation("closed", 1, 0);
        return;
    }
    if (pInput->m_nLatchDir == 1) {
        g_pAnimPreview->PlayPreviewAnimation("open", 1, 0);
        return;
    }
    if (pInput->m_bToggleStatePressed != 0) {
        if (m_bCurrentState != 0) {
            m_bStateChanged = 1;
            m_bTargetState = 0;
        } else {
            m_bStateChanged = 1;
            m_bTargetState = 1;
        }
    }
    if (pInput->m_bResetPressed != 0) {
        ResetPreview();
    }
}
