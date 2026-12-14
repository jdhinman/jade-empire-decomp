// Function: je_game_00510950
// Address:  0x00510950 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:50:55.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00510950
/*
 * Notes:
 * Role and Subsystem:
 * This 22-byte `__thiscall` setter (`CGuiSliderControl::SetRange`, `0x00510950`) belongs to the Aurora Engine GUI control subsystem and updates a two-integer range or coordinate pair on a widget before immediately recalculating its visual layout.
 * 
 * Parameters and Struct Layout:
 * - `this` (`ecx`): Pointer to the `CGuiSliderControl` instance.
 * - `nMin` (`[esp+0x4]`): First 32-bit integer value stored at `this + 0x30` (`m_nRangeMin`).
 * - `nMax` (`[esp+0x8]`): Second 32-bit integer value stored at `this + 0x34` (`m_nRangeMax`).
 * 
 * Algorithm and Side Effects:
 * Copies both incoming integer arguments into consecutive 32-bit fields at offsets `+0x30` and `+0x34`, then invokes `UpdateThumbPosition()` (`0x0050ff00`) on `this` to clamp or reposition dependent UI geometry and invalidate cached display state.
 * 
 * Edge Cases and Compiler Codegen:
 * Because `SetRange` cleans up its own 8 bytes of stack arguments (`ret 0x8`) under `__thiscall`, MSVC 7.1 cannot tail-jump into `UpdateThumbPosition()` (which takes 0 stack arguments and returns via `ret`). Instead, the compiler loads both arguments into `eax` and `edx`, stores them directly to `[ecx+0x30]` and `[ecx+0x34]` while keeping `this` live in `ecx`, emits a direct `call`, and cleans the 8-byte argument frame with `ret 0x8`.
 */

class CGuiSliderControl {
public:
    unsigned char m_pad00[0x30];
    int m_nRangeMin;
    int m_nRangeMax;
    void SetRange(int nMin, int nMax);
    void UpdateThumbPosition();
};

void CGuiSliderControl::SetRange(int nMin, int nMax) {
    m_nRangeMin = nMin;
    m_nRangeMax = nMax;
    UpdateThumbPosition();
}
