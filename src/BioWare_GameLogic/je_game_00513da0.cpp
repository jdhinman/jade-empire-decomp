// Function: je_game_00513da0
// Address:  0x00513da0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:43:34.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513da0
/*
 * Notes:
 * Tests bit 1 (mask 0x2) of the object flags field at offset 0x38 and returns `this` if set, or NULL otherwise (CNWSObjectNode::AsTypedObject, Game_Logic_Core.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX and 1 unused 32-bit stack argument (`ret 0x4`), returning a pointer in EAX.
 * 
 * Struct Layout & Fields:
 * - Offset 0x38: uint32_t m_nFlags (bit 1 / 0x02 indicates whether the object satisfies the queried runtime type or capability).
 * 
 * Algorithm & Codegen Notes:
 * - Compiles `(m_nFlags & 2) ? this : 0` branchlessly under MSVC 7.1 `/O2`: loads [ecx+0x38] into EAX, masks AL with 0x2, negates AL to set CF when non-zero, expands CF to an all-ones or all-zeros mask via `sbb eax, eax`, and masks with ECX (`and eax, ecx`) before returning with `ret 0x4`.
 */

class CNWSObjectNode {
public:
    unsigned char m_pad00[0x38];
    unsigned int m_nFlags;

    CNWSObjectNode* AsTypedObject(int nUnused);
};

CNWSObjectNode* CNWSObjectNode::AsTypedObject(int nUnused) {
    return (m_nFlags & 2) ? this : 0;
}
