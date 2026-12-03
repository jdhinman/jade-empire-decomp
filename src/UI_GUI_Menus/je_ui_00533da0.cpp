// Function: je_ui_00533da0
// Address:  0x00533da0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:33:18.486Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00533da0
/*
 * Notes:
 * Purpose: Member function in UI_GUI_Menus.cpp (je_ui_00533da0 / sub_00533da0) that conditionally schedules a 1.0-second double-blink/pulse UI highlight animation when enablePulse is non-zero. Struct Offsets: The owning menu widget (CGuiMenuWidget) contains an embedded animator subobject (CGuiPulseAnimator) at offset +0x798 (computed via lea esi, [ecx+0x798]). The four calls to je_crt_0052a640 (AddPulseSegment) queue consecutive 0.25s fade segments at delays 0.0f, 0.25f, 0.5f, and 0.75f with rate/step 0.1f and queued flag 1, alternating endpoints (1.0f->0.0f, 0.0f->1.0f, 1.0f->0.0f, 0.0f->1.0f). ABI & Codegen Rationale: Compiled under MSVC .NET 2003 (/O2 /Oy), this __thiscall method receives `this` in ecx and cleans its single 4-byte stack argument with ret 0x4. Typing the flag as 32-bit `int` reproduces `cmp DWORD PTR [esp+0x4], 0x0` rather than a byte test; MSVC hoists `&this->m_pulseAnimator` into callee-saved `esi` inside the branch and schedules immediate IEEE-754 float pushes (`0x3f800000`, `0x3dcccccd`, `0x3e800000`, `0x3f000000`, `0x3f400000`) identically to the original binary. Edge Cases: When enablePulse == 0, the function short-circuits directly to ret 0x4 without saving esi or enqueueing any segments; any non-zero 32-bit value enqueues all four segments unconditionally (and does not clear prior queued segments if called repeatedly).
 */

#include "je_common.h"

struct CGuiPulseAnimator {
    void AddPulseSegment(float startAlpha, float endAlpha, float rate, float duration, float delay, int queued);
};

struct CGuiMenuWidget {
    uint8_t m_pad000[0x798];
    CGuiPulseAnimator m_pulseAnimator;

    void sub_00533da0(int enablePulse);
};

void CGuiMenuWidget::sub_00533da0(int enablePulse) {
    if (enablePulse != 0) {
        m_pulseAnimator.AddPulseSegment(1.0f, 0.0f, 0.1f, 0.25f, 0.0f, 1);
        m_pulseAnimator.AddPulseSegment(0.0f, 1.0f, 0.1f, 0.25f, 0.25f, 1);
        m_pulseAnimator.AddPulseSegment(1.0f, 0.0f, 0.1f, 0.25f, 0.5f, 1);
        m_pulseAnimator.AddPulseSegment(0.0f, 1.0f, 0.1f, 0.25f, 0.75f, 1);
    }
}
