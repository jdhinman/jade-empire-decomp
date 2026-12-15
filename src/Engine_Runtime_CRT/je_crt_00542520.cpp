// Function: je_crt_00542520
// Address:  0x00542520 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:47:33.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00542520
/*
 * Notes:
 * CGuiPanel::SetDimmed(int bDimmed) is a __thiscall member function in Engine_Runtime_CRT.cpp (VA 0x00542520, 70 B) within the UI/HUD panel subsystem. It toggles a panel between a dimmed/inactive visual state and full opacity.
 * 
 * Parameters & Key Offsets:
 * - this (ECX -> ESI): CGuiPanel* instance.
 * - bDimmed (stack arg +0x4, ret 0x4): boolean/integer flag indicating whether to dim the panel.
 * - this +0x128: embedded CColorFader subobject m_cColorFader, whose method at 0x0052a640 takes six 32-bit arguments (float fRed, float fGreen, float fBlue, float fAlpha, int nFlags, int bImmediate).
 * - CGuiPanel::SetOpacity(float) at 0x00541da0: updates the panel's opacity/scale parameter.
 * 
 * Behavior & Side Effects:
 * 1. If bDimmed != 0:
 *    - Calls this->SetOpacity(0.5f) (0x3f000000).
 *    - Calls this->m_cColorFader.SetColor(1.0f, 1.0f, 1.0f, 0.0f, 0, 1) (three 0x3f800000 floats, two 0s, and 1) to reset/clear the color fader immediately.
 * 2. If bDimmed == 0:
 *    - Calls this->SetOpacity(1.0f) (0x3f800000) to restore full opacity without touching m_cColorFader.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /Oy) tests [esp+0x4] before pushing ESI and saving this in ESI, branches to the bDimmed == 0 tail on zero, pushes immediate IEEE-754 bit patterns directly onto the stack for all float arguments, and tail-duplicates pop esi; ret 0x4.
 */

#include "je_common.h"

class CColorFader {
public:
    void SetColor(float fRed, float fGreen, float fBlue, float fAlpha, int nFlags, int bImmediate);
};

class CGuiPanel {
public:
    uint8_t m_pad00[0x128];
    CColorFader m_cColorFader;

    void SetOpacity(float fAlpha);
    void SetDimmed(int bDimmed);
};

void CGuiPanel::SetDimmed(int bDimmed) {
    if (bDimmed != 0) {
        SetOpacity(0.5f);
        m_cColorFader.SetColor(1.0f, 1.0f, 1.0f, 0.0f, 0, 1);
    } else {
        SetOpacity(1.0f);
    }
}
