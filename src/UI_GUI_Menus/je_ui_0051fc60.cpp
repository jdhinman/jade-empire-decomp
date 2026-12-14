// Function: je_ui_0051fc60
// Address:  0x0051fc60 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:32:15.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051fc60
/*
 * Notes:
 * CGuiScrollList::NeedsScrolling (VA 0x0051fc60, 27 bytes) is a zero-argument `__thiscall` predicate in `UI_GUI_Menus.cpp` that checks whether a scrollable UI list/container has at least one item (`m_nItemCount > 0`) and whether the current index or visible capacity (`m_nVisibleCount` at +0xA4) is strictly less than the total item count (`m_nItemCount` at +0x98).
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the GUI list/scroll control. Offset +0x98 stores the signed 32-bit total item count (`m_nItemCount`) and offset +0xA4 stores the signed 32-bit visible count or current scroll position (`m_nVisibleCount`).
 * 
 * Algorithm and Side Effects:
 * 1. Loads `m_nItemCount` from `this+0x98` into `eax` and tests `eax <= 0` (`test eax, eax; jle`).
 * 2. If positive, compares `m_nVisibleCount` at `this+0xA4` against `eax` (`cmp [ecx+0xa4], eax; jge`).
 * 3. Returns `1` (`mov eax, 1; ret`) if `m_nItemCount > 0 && m_nVisibleCount < m_nItemCount`, or `0` (`xor eax, eax; ret`) otherwise.
 * 
 * Edge Cases and Compiler Codegen:
 * Safely returns `0` when `m_nItemCount <= 0` or when all items fit within `m_nVisibleCount`. Compiled with MSVC 7.1 `/O2 /Oy`, it produces 9 compact instructions with no stack frame and two `ret` exits.
 */

class CGuiScrollList {
public:
    unsigned char m_pad00[0x98];
    int m_nItemCount;     // +0x98
    unsigned char m_pad9c[0x8];
    int m_nVisibleCount;  // +0xa4

    int NeedsScrolling();
};

int CGuiScrollList::NeedsScrolling() {
    if (m_nItemCount > 0 && m_nVisibleCount < m_nItemCount) {
        return 1;
    }
    return 0;
}
