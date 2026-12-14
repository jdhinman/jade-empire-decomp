// Function: je_ui_00529070
// Address:  0x00529070 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:49:08.457Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00529070
/*
 * Notes:
 * Role & Subsystem:
 * UI panel bounds and child-region layout setter in UI_GUI_Menus.cpp (VA 0x00529070, 47 bytes; called from menu layout routines at VA 0x00516880, VA 0x0051F340, and VA 0x00520060). Assigns a 16-byte bounding rectangle to the panel element and forwards layout configuration to its embedded child region.
 * 
 * Parameters & Struct Layout:
 * Uses `__thiscall` with `this` (`CGuiPanelElement*`) in `ECX` and two stack parameters (`ret 0x8`): `const CGuiRect& rectBounds` (`[esp+0x4]`, 16-byte rectangle) and `int nFlags` (`[esp+0x8]`). Returns `void`. Key fields on `CGuiPanelElement`:
 * - `+0x04`: `CGuiRect m_rectBounds` (16 bytes: four 32-bit coordinates).
 * - `+0x6C`: embedded `CGuiChildRegion m_childRegion`.
 * 
 * Algorithm & Side Effects:
 * Performs a 16-byte memberwise copy of `rectBounds` into `m_rectBounds` (`[this+0x04..+0x13]`), then invokes `m_childRegion.SetLayoutFlags(nFlags)` (VA `0x00528F90`) on the embedded subobject at `this + 0x6C`.
 * 
 * Edge Cases & Invariants:
 * Assumes `rectBounds` is a valid non-null reference. Performs no clipping or validation prior to storing the four 32-bit fields.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) saves `ESI`, unrolls the 16-byte struct assignment into four 32-bit `mov` load/store pairs through `ESI`/`EDX` into `EAX = ECX + 4`, then advances `ECX` by `0x6C` for the member call (`stack_delta = 0`).
 */

#include "je_common.h"

struct CGuiRect {
    int left;
    int top;
    int right;
    int bottom;
};

class CGuiChildRegion {
public:
    void SetLayoutFlags(int nFlags);
};

class CGuiPanelElement {
public:
    uint32_t m_nHeader;
    CGuiRect m_rectBounds;
    unsigned char m_pad14[0x58];
    CGuiChildRegion m_childRegion;

    void SetBoundsAndLayout(const CGuiRect& rectBounds, int nFlags);
};

void CGuiPanelElement::SetBoundsAndLayout(const CGuiRect& rectBounds, int nFlags)
{
    m_rectBounds = rectBounds;
    m_childRegion.SetLayoutFlags(nFlags);
}
