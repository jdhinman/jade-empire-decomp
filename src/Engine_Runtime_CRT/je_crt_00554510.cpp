// Function: je_crt_00554510
// Address:  0x00554510 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:04:42.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554510
/*
 * Notes:
 * Subsystem: GUI HUD Panel Alpha Fade Animation (`CGuiHudPanel`, `CGuiFadeElement`).
 * 
 * Role: `CGuiHudPanel::SetElementsVisible(int bVisible, float fDelay)` (`__thiscall`, 2 stack parameters) initiates a 0.05-second alpha fade-in (`0.0f -> 1.0f`) or fade-out (`1.0f -> 0.0f`) across all four embedded HUD elements (`m_aElements[0..3]`) after `fDelay` seconds.
 * 
 * Parameters & Key Struct Offsets (`CGuiHudPanel`):
 * - `this` (`ecx`, preserved in `esi`): HUD panel instance.
 *   - `+0x128`: `CGuiFadeElement m_aElements[4]` (stride `0x1f0`: elements at `+0x128`, `+0x318`, `+0x508`, `+0x6f8`), each exposing `AnimateAlpha(float fStart, float fEnd, float fDuration, float fDelay, int nCurve, int bReset)` (`0x52a640`).
 * - `bVisible` (`[esp+0x8]` after `push ecx`): Non-zero fades in (`0.0f -> 1.0f`); zero fades out (`1.0f -> 0.0f`).
 * - `fDelay` (`[esp+0x1c]` after callee-saved pushes, cached in `edi`): Delay before fade starts.
 * 
 * Algorithm & Side Effects:
 * 1. Selects `(fStart, fEnd) = (0.0f, 1.0f)` if `bVisible != 0`, else `(1.0f, 0.0f)` (`0x3f800000` = `1.0f`).
 * 2. Calls `AnimateAlpha(fStart, fEnd, 0.05f, fDelay, 0, 1)` (`0x3d4ccccd` = `0.05f`) on `m_aElements[1]`, `m_aElements[2]`, `m_aElements[3]`, and `m_aElements[0]` in that order.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates `fStart` via `push ecx` (`[esp+0x10]`), reuses the dead `bVisible` parameter slot (`[esp+0x18]`) for `fEnd`, and loads `(fStart, fEnd, fDelay)` into `(ebp, ebx, edi)` once before the four sequential `AnimateAlpha` calls.
 */

struct CGuiFadeElement {
    unsigned char m_pad00[0x1f0];

    void AnimateAlpha(float fStart, float fEnd, float fDuration, float fDelay, int nCurve, int bReset);
};

class CGuiHudPanel {
public:
    unsigned char m_pad00[0x128];
    CGuiFadeElement m_aElements[4];

    void SetElementsVisible(int bVisible, float fDelay);
};

void CGuiHudPanel::SetElementsVisible(int bVisible, float fDelay) {
    float fStart;
    float fEnd;
    if (bVisible) {
        fStart = 0.0f;
        fEnd = 1.0f;
    } else {
        fStart = 1.0f;
        fEnd = 0.0f;
    }

    m_aElements[1].AnimateAlpha(fStart, fEnd, 0.05f, fDelay, 0, 1);
    m_aElements[2].AnimateAlpha(fStart, fEnd, 0.05f, fDelay, 0, 1);
    m_aElements[3].AnimateAlpha(fStart, fEnd, 0.05f, fDelay, 0, 1);
    m_aElements[0].AnimateAlpha(fStart, fEnd, 0.05f, fDelay, 0, 1);
}
