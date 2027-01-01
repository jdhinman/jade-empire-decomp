// Function: je_render_0062fa60
// Address:  0x0062fa60 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:02.576Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fa60
/*
 * Notes:
 * Renderer flag test at 0x0062FA60. this is ECX. It extracts bit 15 of the dword at +0x1E4 and returns 0 or 1 in AL. Together with 0x0062FA50 this is a pair of adjacent predicate getters used by 0x00615EB0. The shift amount is the only encoding difference: shr eax,0xf versus shr eax,0xe. Upper bits of EAX after the shift remain visible, so the architectural result is the low byte. Modders who pack new flags into bit 15 will change this predicate. The function has no stack arguments and a plain ret, and it does not write any object state.
 */

struct CRenderFlagObj {
    char m_pad[0x1e4];
    unsigned int m_nFlags;
    unsigned char GetFlagBit15();
};
unsigned char CRenderFlagObj::GetFlagBit15() {
    unsigned int v = m_nFlags;
    v >>= 15;
    v &= 1;
    return (unsigned char)v;
}
