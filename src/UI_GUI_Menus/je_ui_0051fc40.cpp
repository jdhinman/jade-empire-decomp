// Function: je_ui_0051fc40
// Address:  0x0051fc40 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:44.782Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051fc40
/*
 * Notes:
 * Subsystem & Role:
 * UI list-box predicate CUIListBox::CanScroll in UI_GUI_Menus.cpp. Checks whether the list box has both at least one item (m_nItemCount > 0 at +0x98) and at least one active page/row (m_nPageCount >= 1 at +0xA4), returning 1 if true or 0 otherwise.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIListBox* containing:
 *   - +0x98: int m_nItemCount (must be > 0).
 *   - +0xA4: int m_nPageCount (must be >= 1).
 * 
 * Algorithm & Side Effects:
 * 1. Compares m_nItemCount against 0; if <= 0, jumps to xor eax, eax; ret.
 * 2. Loads EAX = 1 and compares m_nPageCount against EAX; if >= 1, returns 1; otherwise falls through to xor eax, eax; ret.
 * 
 * Compiler Codegen Notes:
 * Explicit if (m_nItemCount > 0 && m_nPageCount >= 1) return 1; return 0; causes MSVC 7.1 /O2 to hoist mov eax, 1 before cmp [ecx+0xa4], eax, matching all 7 instructions identically.
 */

class CUIListBox {
public:
    unsigned char m_pad00[0x98];
    int m_nItemCount;
    unsigned char m_pad9c[0x8];
    int m_nPageCount;

    int CanScroll();
};

int CUIListBox::CanScroll() {
    if (m_nItemCount > 0 && m_nPageCount >= 1) {
        return 1;
    }
    return 0;
}
