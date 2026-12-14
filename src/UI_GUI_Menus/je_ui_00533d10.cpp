// Function: je_ui_00533d10
// Address:  0x00533d10 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:02:08.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00533d10
/*
 * Notes:
 * Function Role & Subsystem:
 * CGuiStatusBarsPanel::UpdateBarValues updates two embedded progress bar controls on a Jade Empire: Special Edition HUD/GUI status panel, applying a fixed 0.1-second smooth transition duration to both bars.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, 2 stack args, `ret 0x8`): Pointer to the `CGuiStatusBarsPanel` UI widget.
 * - `nPrimaryValue` (`[esp+0x4]`, `int32_t`): Target value for the primary progress bar embedded at `this + 0x6E0`.
 * - `nSecondaryValue` (`[esp+0x8]`, `int32_t`): Target value for the secondary progress bar embedded at `this + 0x4B4`.
 * - Embedded `CGuiProgressBar` widgets: `m_barSecondary` starts at `+0x4B4` and `m_barPrimary` starts at `+0x6E0` (stride `0x22C` bytes).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `m_barPrimary.SetValue(nPrimaryValue, 0.1f)` on the progress bar at `this + 0x6E0`.
 * 2. Calls `m_barSecondary.SetValue(nSecondaryValue, 0.1f)` on the progress bar at `this + 0x4B4`.
 * Each `CGuiProgressBar::SetValue` call clamps the integer value to `[0, m_nMaxValue]` (`+0x98`) and, if it differs from `m_nCurrentValue` (`+0x9C`), stores the new value and animates the bar over `0.1f` seconds.
 * 
 * Edge Cases & Invariants:
 * Value clamping and no-op suppression are handled inside `CGuiProgressBar::SetValue`, so out-of-range or unchanged values are safely ignored without redundant UI redraws.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, `ret 0x8`). Preserves `this` in `esi`, loads `nPrimaryValue` into `eax` before `push esi`, passes the `0.1f` float literal directly as an immediate 32-bit IEEE-754 push (`push 0x3dcccccd`), computes embedded subobject pointers via `lea ecx, [esi+0x6e0]` and `lea ecx, [esi+0x4b4]`, and cleans the 8 bytes of stack arguments on return.
 */

#include "je_common.h"

class CGuiProgressBar {
public:
    unsigned char m_data[0x22C];

    void SetValue(int32_t nValue, float fTransitionTime);
};

class CGuiStatusBarsPanel {
public:
    unsigned char m_pad000[0x4B4];
    CGuiProgressBar m_barSecondary;
    CGuiProgressBar m_barPrimary;

    void UpdateBarValues(int32_t nPrimaryValue, int32_t nSecondaryValue);
};

void CGuiStatusBarsPanel::UpdateBarValues(int32_t nPrimaryValue, int32_t nSecondaryValue) {
    m_barPrimary.SetValue(nPrimaryValue, 0.1f);
    m_barSecondary.SetValue(nSecondaryValue, 0.1f);
}
