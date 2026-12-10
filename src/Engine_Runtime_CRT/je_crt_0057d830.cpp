// Function: je_crt_0057d830
// Address:  0x0057d830 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:09:18.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057d830
/*
 * Notes:
 * CHudPulseElement::StartPulse queues a two-phase fade-out then fade-in pulse animation on a HUD element when no fade transitions are currently active.
 * 
 * Parameters: float fTotalDuration (total duration of the full pulse cycle in seconds, split evenly between fade-out and fade-in).
 * 
 * Key fields on CHudPulseElement: m_fader (+0xC00, embedded CFadeController) and m_fCurrentAlpha (+0xC50, starting opacity for the fade-out phase).
 * 
 * Algorithm: Calls m_fader.GetActiveCount(); if greater than 0, returns without modifying the active transition queue. Otherwise computes fHalf = fTotalDuration * 0.5f, queues a fade from m_fCurrentAlpha down to 0.0f with step 0.05f, duration fHalf, delay 0.0f, flag 0, and immediately queues a second fade from 0.0f up to 1.0f with step 0.05f, duration fHalf, delay fHalf, flag 1.
 * 
 * Compiler codegen details: MSVC 7.1 multiplies fTotalDuration by 0.5f on the x87 FPU, stores fHalf back into the dead parameter stack slot [esp+0x18], reloads it into esi for raw 32-bit float pushes across both StartFade calls, and shrink-wraps push/pop esi inside the <= 0 branch.
 */

class CFadeController {
public:
    int GetActiveCount();
    void StartFade(float fFrom, float fTo, float fStep, float fDuration, float fDelay, int bFlag);
};

class CHudPulseElement {
public:
    int m_nPad0[768];
    CFadeController m_fader;
    int m_nPadC04[19];
    float m_fCurrentAlpha;

    void StartPulse(float fTotalDuration);
};

void CHudPulseElement::StartPulse(float fTotalDuration) {
    if (m_fader.GetActiveCount() <= 0) {
        float fHalf = fTotalDuration * 0.5f;
        m_fader.StartFade(m_fCurrentAlpha, 0.0f, 0.05f, fHalf, 0.0f, 0);
        m_fader.StartFade(0.0f, 1.0f, 0.05f, fHalf, fHalf, 1);
    }
}
