// Function: je_render_0059d2c0
// Address:  0x0059d2c0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:07:51.306Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d2c0
/*
 * Notes:
 * CFlagDword::Has reads the 32-bit flag word at offset 0 and returns true only when every bit in mask 0x11 is set. Bits outside that mask are ignored. The result is a one-byte bool in AL, produced by and, compare, and sete. This is the predicate form of the pointer-or-null test that uses the same mask on a byte. Here the field is a dword, so neighboring flag bits can live in the upper bytes without affecting the result as long as they are outside the mask. A mod that sets only one of the required bits still gets false. Callers branch on the bool; they do not receive the object pointer. The compare is against the mask itself, not against zero, so a nonzero subset of the mask is still false.
 */

struct CFlagDword {
    unsigned int m_nFlags;
    bool Has();
};

bool CFlagDword::Has()
{
    return (m_nFlags & 0x11) == 0x11;
}
