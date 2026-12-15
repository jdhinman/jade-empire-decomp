// Function: je_ui_00533d50
// Address:  0x00533d50 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:33:26.187Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00533d50
/*
 * Notes:
 * Role and subsystem:
 * UI panel control-flag setter `CGuiPanel::SetControlVisibilityMode` (UI_GUI_Menus.cpp, called from `0x006891d0`). Configures bit 1 (`0x00000002`, typically control visibility/active state) across two embedded GUI control sub-objects spaced 0x1F0 bytes apart inside the panel.
 * 
 * Struct layout and offsets (`CGuiPanel`):
 * - +0x10C (4 bytes): `unsigned int m_nPrimaryControlFlags` — flag word for the primary UI control sub-object.
 * - +0x2FC (4 bytes): `unsigned int m_nSecondaryControlFlags` — flag word for the secondary UI control sub-object (`+0x1F0` bytes after primary).
 * 
 * Parameters and behavior (`__thiscall`, `ret 0x4`):
 * - `nMode` (esp+0x04, `int`):
 *   - `2`: sets bit 1 (`|= 2`) on both `m_nPrimaryControlFlags` and `m_nSecondaryControlFlags`.
 *   - `1`: sets bit 1 (`|= 2`) on `m_nPrimaryControlFlags` and clears bit 1 (`&= ~2`) on `m_nSecondaryControlFlags`.
 *   - Any other value (e.g. `0`): clears bit 1 (`&= ~2`) on both flag words.
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) hoists the constant `2` into `edx` (`mov edx, 2`) so both `cmp eax, edx` and the `or` instructions reuse `edx`, while the fallback branch loads `0xFFFFFFFD` (`~2`) into `eax` to perform both `and` operations before returning via inline `ret 0x4` in each branch.
 */

#include "je_common.h"

class CGuiPanel
{
public:
    unsigned char m_pad00[0x10C];
    unsigned int m_nPrimaryControlFlags;
    unsigned char m_pad110[0x1EC];
    unsigned int m_nSecondaryControlFlags;

    void SetControlVisibilityMode(int nMode);
};

void CGuiPanel::SetControlVisibilityMode(int nMode)
{
    if (nMode == 2)
    {
        m_nPrimaryControlFlags |= 2u;
        m_nSecondaryControlFlags |= 2u;
    }
    else if (nMode == 1)
    {
        m_nPrimaryControlFlags |= 2u;
        m_nSecondaryControlFlags &= ~2u;
    }
    else
    {
        m_nPrimaryControlFlags &= ~2u;
        m_nSecondaryControlFlags &= ~2u;
    }
}
