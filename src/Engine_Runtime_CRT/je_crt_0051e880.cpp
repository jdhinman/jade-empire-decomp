// Function: je_crt_0051e880
// Address:  0x0051e880 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:42:45.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e880
/*
 * Notes:
 * Role & Subsystem:
 * UI control directional focus-traversal method in Engine_Runtime_CRT.cpp (VA 0x0051E880, 46 bytes). Walks a UI control's directional neighbor links to locate the next focusable/enabled control in a given navigation direction.
 * 
 * Parameters & Struct Layout:
 * Uses `__thiscall` with `this` (`CGuiControl*`) in `ECX` and one stack parameter `int nDirection` (`[esp+0x4]`, `ret 0x4`). Returns `CGuiControl*` in `EAX`. Key `CGuiControl` fields:
 * - `+0x00`: vtable pointer (slot 26 at `+0x68` is `GetNextControl(int nDirection)`).
 * - `+0x38`: `uint32_t m_nFlags` (bit `0x2` indicates the control is enabled/focusable).
 * - `+0x98`: `CGuiControl* m_apNeighbors[4]` directional neighbor table indexed by `nDirection`.
 * 
 * Algorithm & Side Effects:
 * Pure query with no state mutation. Starts at `pControl = m_apNeighbors[nDirection]`. While `pControl` is non-null and `(pControl->m_nFlags & 2) == 0`, advances `pControl = pControl->GetNextControl(nDirection)` via vtable slot 26 (`+0x68`). Terminates early if traversal wraps around to `this` (`pControl == this`), preventing infinite loops in cyclic focus rings. Returns the resulting `pControl` (the first focusable neighbor, `this` on a full cycle, or `NULL` at a dead end).
 * 
 * Edge Cases & Invariants:
 * Assumes `nDirection` is a valid index into `m_apNeighbors`. If the immediate neighbor is already null or has bit `0x2` set, the loop body does not execute.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) preserves `this` in `ESI` and `nDirection` in `EDI`, indexes `[esi+edi*4+0x98]` directly, tests `BYTE PTR [eax+0x38], 2`, and keeps the active candidate pointer in `EAX` across the virtual call (`stack_delta = 0`).
 */

#include "je_common.h"

class CGuiControl {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual CGuiControl* GetNextControl(int nDirection) = 0;

    unsigned char m_pad04[0x34];
    uint32_t m_nFlags;
    unsigned char m_pad3C[0x5C];
    CGuiControl* m_apNeighbors[4];

    CGuiControl* FindNextFocusableControl(int nDirection);
};

CGuiControl* CGuiControl::FindNextFocusableControl(int nDirection)
{
    CGuiControl* pControl = m_apNeighbors[nDirection];
    while (pControl != 0 && (pControl->m_nFlags & 2) == 0)
    {
        pControl = pControl->GetNextControl(nDirection);
        if (pControl == this)
        {
            break;
        }
    }
    return pControl;
}
