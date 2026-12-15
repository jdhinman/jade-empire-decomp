// Function: je_crt_00523fd0
// Address:  0x00523fd0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:16:37.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00523fd0
/*
 * Notes:
 * CGuiListBox::RestoreState (VA 0x00523fd0, 73 bytes, Engine_Runtime_CRT.cpp / GUI ListBox subsystem) restores a previously saved selection and scroll state snapshot onto a GUI list box control (e.g., `ListBoxGems` / `LBDescription` in inventory screens such as `lti_amuletinv`) and triggers a layout refresh.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CGuiListBox*`): GUI list box control instance.
 *   - Offset `0x514` (`uint32_t`): Packed control flag bitfield; bit 6 (`0x40`) stores the 1-bit `m_bScrollLocked` / scroll-state flag.
 *   - Offset `0x520` (`int16_t`): `m_nTopIndex` (top visible item index).
 *   - Offset `0x522` (`int16_t`): `m_nScrollOffset` (secondary scroll/sub-item offset).
 * - `state` (12 bytes on stack, `ret 0xc`, `SGuiListBoxState` passed by value):
 *   - `+0x0`: `int16_t m_nSelectedIndex` (sign-extended to `int` via `movsx` when forwarded to `SetSelectedIndex`).
 *   - `+0x2`: `int16_t m_nTopIndex`.
 *   - `+0x4`: `int16_t m_nScrollOffset` (followed by 2 bytes of alignment padding).
 *   - `+0x8`: `uint32_t m_bScrollLocked` (only bit 0 is written into bit 6 of `this + 0x514`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `SetSelectedIndex(state.m_nSelectedIndex, 0)` (`0x00523a40`), updating the active selection without firing a change notification (`bNotify = 0`).
 * 2. Copies `m_nTopIndex` (`+0x520`), `m_nScrollOffset` (`+0x522`), and updates bit 6 of `this + 0x514` from `state.m_bScrollLocked`.
 * 3. Calls `UpdateListLayout()` (`0x00522610`) to synchronize visible rows and scrollbar geometry with the restored state.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy`) sign-extends `state.m_nSelectedIndex` before saving `this` in `esi`, interleaves the 16-bit loads (`cx`, `dx`) and stores (`+0x520`, `+0x522`) with the standard `shl 6 / xor / and 0x40 / xor` 1-bit bitfield update at `+0x514`, and finishes with `call UpdateListLayout; pop esi; ret 0xc`.
 */

#include "je_common.h"

struct SGuiListBoxState {
    int16_t m_nSelectedIndex;
    int16_t m_nTopIndex;
    int16_t m_nScrollOffset;
    uint32_t m_bScrollLocked;
};

class CGuiListBox {
public:
    unsigned char m_pad000[0x514];
    uint32_t m_nFlagsLow : 6;
    uint32_t m_bScrollLocked : 1;
    uint32_t m_nFlagsHigh : 25;
    unsigned char m_pad518[0x8];
    int16_t m_nTopIndex;
    int16_t m_nScrollOffset;

    void SetSelectedIndex(int nIndex, int bNotify);
    void UpdateListLayout();
    void RestoreState(SGuiListBoxState state);
};

void CGuiListBox::RestoreState(SGuiListBoxState state) {
    SetSelectedIndex(state.m_nSelectedIndex, 0);
    m_nTopIndex = state.m_nTopIndex;
    m_nScrollOffset = state.m_nScrollOffset;
    m_bScrollLocked = state.m_bScrollLocked;
    UpdateListLayout();
}
