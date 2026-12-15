// Function: je_crt_00522cb0
// Address:  0x00522cb0 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:26:26.099Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00522cb0
/*
 * Notes:
 * CGuiListBox::SetTopIndex (VA 0x00522cb0, 74 bytes, Engine_Runtime_CRT.cpp / GUI ListBox subsystem) updates the list box's top visible item index and optionally refreshes its row layout using either the single-row overflow path or the standard list layout path.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CGuiListBox*`): GUI list box control (`__thiscall`, cleans 8 bytes via `ret 0x8`):
 *   - `+0x4ec`: `int32_t m_nVisibleHeight` (visible list viewport height).
 *   - `+0x4f0`: `int32_t m_nItemCount` (total number of items in the list).
 *   - `+0x50c`: `int32_t m_nItemHeight` (per-item row height).
 *   - `+0x514`: `uint32_t` packed flag bitfield; bit 7 (`0x80`) is `m_bFixedLayout` (disables compact/single-row overflow layout when set).
 *   - `+0x518`: `uint8_t m_nItemPadding` (unsigned byte vertical spacing/padding added to `m_nItemHeight`).
 *   - `+0x520`: `int16_t m_nTopIndex` (top visible item index).
 * - `nTopIndex` (`[esp+0x4]`, `int16_t`): New top item index.
 * - `bUpdate` (`[esp+0x8]`, `bool`): When non-zero, triggers an immediate layout pass.
 * 
 * Algorithm & Edge Cases:
 * 1. Unconditionally assigns `m_nTopIndex = nTopIndex`.
 * 2. If `!bUpdate`, returns immediately without touching layout state.
 * 3. Otherwise checks if `(int)m_nItemPadding + m_nItemHeight > m_nVisibleHeight`, `m_nItemCount > 0`, and `!m_bFixedLayout`. If all three hold, calls `UpdateSingleRowLayout()` (`0x005217e0`); otherwise calls `UpdateListLayout()` (`0x00522610`).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy`) needs no callee-saved registers (`ecx` remains intact up to the tail calls), hoists `cmp BYTE PTR [esp+0x8], 0` before storing `m_nTopIndex`, zero-extends `m_nItemPadding` via `movzx edx, BYTE PTR [ecx+0x518]`, tests bit 7 via `test BYTE PTR [ecx+0x514], 0x80`, and emits separate `call / ret 0x8` tails for the two layout helpers.
 */

#include "je_common.h"

class CGuiListBox {
public:
    unsigned char m_pad000[0x4ec];
    int32_t m_nVisibleHeight;
    int32_t m_nItemCount;
    unsigned char m_pad4f4[0x18];
    int32_t m_nItemHeight;
    unsigned char m_pad510[0x4];
    uint32_t m_nFlagsLow : 7;
    uint32_t m_bFixedLayout : 1;
    uint32_t m_nFlagsHigh : 24;
    uint8_t m_nItemPadding;
    unsigned char m_pad519[0x7];
    int16_t m_nTopIndex;

    void UpdateSingleRowLayout();
    void UpdateListLayout();
    void SetTopIndex(int16_t nTopIndex, bool bUpdate);
};

void CGuiListBox::SetTopIndex(int16_t nTopIndex, bool bUpdate) {
    m_nTopIndex = nTopIndex;
    if (bUpdate) {
        if ((int)m_nItemPadding + m_nItemHeight > m_nVisibleHeight &&
            m_nItemCount > 0 &&
            !m_bFixedLayout) {
            UpdateSingleRowLayout();
        } else {
            UpdateListLayout();
        }
    }
}
