// Function: je_crt_00520720
// Address:  0x00520720 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:57:07.550Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520720
/*
 * Notes:
 * CPanelControl::CanScrollMore (0x00520720) is a read-only __thiscall predicate on a UI/panel control object (adjacent to MOVETO-handling control code at 0x00520750, called from 0x005248A0) that checks whether additional scrolling or expansion is permitted based on item counts, step count, and a status bitflag.
 * 
 * Layout & Parameters:
 * - ECX: CPanelControl* this (0 stack arguments, plain ret).
 * - +0x4EC: int m_nVisibleCount (signed threshold compared against total items).
 * - +0x4F0: int m_nScrollStep (must be strictly positive).
 * - +0x50C: int m_nItemCount (signed base count).
 * - +0x514: uint32_t m_nFlags (bit 0x80 suppresses scrolling when set).
 * - +0x518: uint8_t m_bHasExtraItem (unsigned byte added to m_nItemCount).
 * - Return: int in EAX (1 if all three conditions hold, otherwise 0).
 * 
 * Behavior & Edge Cases:
 * - Short-circuits to 0 if (m_bHasExtraItem + m_nItemCount) <= m_nVisibleCount, if m_nScrollStep <= 0, or if bit 0x80 of m_nFlags is set.
 * - Pure query with no side effects or memory writes.
 * 
 * Codegen Notes:
 * - Under MSVC 7.1 /O2, zero-extending m_bHasExtraItem via movzx eax, byte ptr [ecx+0x518] before adding [ecx+0x50C] keeps the sum in EAX, followed by signed jle branches and a byte-level test [ecx+0x514], 0x80; jne to the shared xor eax, eax; ret tail.
 */

class CPanelControl {
public:
    uint8_t m_pad000[0x4EC];
    int m_nVisibleCount;
    int m_nScrollStep;
    uint8_t m_pad4F4[0x18];
    int m_nItemCount;
    uint8_t m_pad510[0x4];
    uint32_t m_nFlags;
    uint8_t m_bHasExtraItem;

    int CanScrollMore();
};

int CPanelControl::CanScrollMore() {
    if (m_bHasExtraItem + m_nItemCount > m_nVisibleCount && m_nScrollStep > 0 && (m_nFlags & 0x80) == 0) {
        return 1;
    }
    return 0;
}
