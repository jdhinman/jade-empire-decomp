// Function: je_crt_00551220
// Address:  0x00551220 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:16:45.900Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00551220
/*
 * Notes:
 * Subsystem & Role:
 * UI slider/spinner event handler CPanelSlider::OnStepForward in the UI menu subsystem. Guards a forward-step action (0x00550F30) behind two preconditions: a strictly positive delta argument and a non-zero enabled flag at offset +0x2D0.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelSlider* containing int m_bEnabled at +0x2D0.
 * - pSender ([esp+0x04]): void* unused UI event source pointer.
 * - nDelta ([esp+0x08]): int step delta; must be > 0 to trigger StepForward.
 * 
 * Algorithm & Side Effects:
 * 1. Compares nDelta against 0 (jle returns early if <= 0).
 * 2. Checks m_bEnabled (+0x2D0) against 0 (je returns early if 0).
 * 3. Calls StepForward() on this (ECX already holds this) and returns via ret 0x8.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits a compact 6-instruction zero-frame __thiscall function with no callee-saved pushes because ECX is preserved up to the single tail call before ret 0x8.
 */

class CPanelSlider {
public:
    unsigned char m_pad00[0x2d0];
    int m_bEnabled;

    void StepForward();
    void OnStepForward(void* pSender, int nDelta);
};

void CPanelSlider::OnStepForward(void* pSender, int nDelta) {
    if (nDelta > 0 && m_bEnabled != 0) {
        StepForward();
    }
}
