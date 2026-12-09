// Function: je_crt_0056f810
// Address:  0x0056f810 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:08:22.387Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f810
/*
 * Notes:
 * Member function CGuiBrightnessPanel::OnSliderStep(int nDelta, CGuiSliderControl* pControl) in the graphics options GUI subsystem (0x0056f810, 172 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Handles brightness/gamma slider adjustments and maps the discrete slider position to a piecewise-linear display gamma curve.
 * 1. Increments the global throttle counter g_nSliderTickCounter (0x0076cc84); when it reaches 5 and nDelta != 0, advances pControl->SetValue(pControl->m_nCurrentValue + nDelta) (m_nCurrentValue at offset 0xAC, method 0x0051f5e0) and resets the counter to 0.
 * 2. Queries the current gamma via GetDisplayGamma() (0x005d4e50) and computes fValue = (float)m_nMaxSteps - (float)m_nCurrentStep (offsets 0xE04 and 0xE08) and midpoint fHalf = (float)m_nMaxSteps * 0.5f.
 * 3. Maps the lower half (fValue < fHalf) linearly onto [0.1, 1.0] as (fValue / fHalf) * 0.9f + 0.1f, and the upper half onto [1.0, 3.0] as ((fValue - fHalf) / fHalf) * 2.0f + 1.0f, then applies it via SetDisplayGamma(fGamma) (0x005d4e40).
 * 
 * Compiler Codegen Notes:
 * Keeping a single SetDisplayGamma(fGamma) call after the if/else causes MSVC 7.1 to tail-duplicate the call into both branches while spilling fGamma through the dead argument slot [esp+0x4] (fstp / mov eax / push eax / fstp st(0) / call / pop ecx) rather than hoisting push ecx.
 */

extern int g_nSliderTickCounter;
extern float GetDisplayGamma();
extern void SetDisplayGamma(float fGamma);

class CGuiSliderControl {
public:
    unsigned char m_pad00[0xac];
    int m_nCurrentValue;

    void SetValue(int nValue);
};

class CGuiBrightnessPanel {
public:
    unsigned char m_pad00[0xe04];
    int m_nMaxSteps;
    int m_nCurrentStep;

    void OnSliderStep(int nDelta, CGuiSliderControl* pControl);
};

void CGuiBrightnessPanel::OnSliderStep(int nDelta, CGuiSliderControl* pControl) {
    g_nSliderTickCounter++;
    if (g_nSliderTickCounter >= 5 && nDelta != 0) {
        pControl->SetValue(pControl->m_nCurrentValue + nDelta);
        g_nSliderTickCounter = 0;
    }

    float fGamma = GetDisplayGamma();

    float fValue = (float)m_nMaxSteps - (float)m_nCurrentStep;
    float fHalf = (float)m_nMaxSteps * 0.5f;
    if (fValue < fHalf) {
        fGamma = (fValue / fHalf) * 0.9f + 0.1f;
    } else {
        fGamma = ((fValue - fHalf) / fHalf) * 2.0f + 1.0f;
    }
    SetDisplayGamma(fGamma);
}
