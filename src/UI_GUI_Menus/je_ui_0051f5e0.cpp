// Function: je_ui_0051f5e0
// Address:  0x0051f5e0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:51:53.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f5e0
/*
 * Notes:
 * Clamps and updates the current integer position of a GUI slider or scrollbar control (`CGuiSlider::SetValue`, `__thiscall` taking one `int` argument) and triggers a layout/extent refresh via virtual dispatch. Called across six menu and HUD controllers (`0x00524410`, `0x0055EFE0`, `0x00561CD0`, `0x0056F810`, `0x00570AB0`, `0x00571210`) whenever list scroll positions or slider values change.
 * 
 * Parameters and object layout:
 * - `this` (`ecx`): `CGuiSlider*` (polymorphic Aurora GUI control).
 * - `int nValue` (`[esp+0x4]`): requested new slider/scroll value.
 * - `+0x00`: vtable pointer; slot 1 (`+0x04`) is `virtual void UpdateExtent(CGuiExtent* pExtent)`.
 * - `+0x04`: `CGuiExtent m_extent` — control bounding rectangle passed to `UpdateExtent`.
 * - `+0xA8`: `int m_nMaxValue` — inclusive upper bound for the control value.
 * - `+0xAC`: `int m_nCurrentValue` — stored clamped value.
 * 
 * Algorithm and edge cases:
 * 1. If `nValue < 0`, clamps `nValue` to `0`.
 * 2. Otherwise, if `nValue > m_nMaxValue`, clamps `nValue` to `m_nMaxValue`. Note that if `m_nMaxValue < 0`, any non-negative `nValue` will clamp to `m_nMaxValue`, whereas negative `nValue` clamps to `0` first.
 * 3. Writes the clamped result to `m_nCurrentValue` (`+0xAC`).
 * 4. Tail-calls `this->UpdateExtent(&this->m_extent)` (`vtable[1]`) to reposition the thumb/indicator graphics.
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) emits an indirect virtual tail call by overwriting `[esp+0x4]` with `&m_extent` (`lea edx, [ecx+4]; mov [esp+4], edx`) and jumping directly through `jmp DWORD PTR [eax+4]`, eliminating any stack frame or callee-saved register spills.
 */

#include "je_common.h"

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiSlider {
public:
    virtual void VSlot0();
    virtual void UpdateExtent(CGuiExtent* pExtent);

    CGuiExtent m_extent;
    unsigned char m_pad14[0x94];
    int m_nMaxValue;
    int m_nCurrentValue;

    void SetValue(int nValue);
};

void CGuiSlider::SetValue(int nValue) {
    if (nValue < 0) {
        nValue = 0;
    } else if (nValue > m_nMaxValue) {
        nValue = m_nMaxValue;
    }
    m_nCurrentValue = nValue;
    UpdateExtent(&m_extent);
}
