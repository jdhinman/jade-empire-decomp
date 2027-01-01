// Function: je_render_0062fa50
// Address:  0x0062fa50 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:00.243Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fa50
/*
 * Notes:
 * Renderer flag test at 0x0062FA50. this is ECX. The function reads the packed flag dword at offset 0x1E4, extracts bit 14, and returns 0 or 1 as an unsigned char in AL. The sibling at 0x0062FA60 extracts bit 15 from the same dword. Caller 0x00615EB0 uses these predicates when classifying a render object. Because the mask is applied to AL, the upper bytes of EAX are the shifted flag value, not zero; callers that test AL are safe, but a caller that compared full EAX against 1 could mis-read the result. Modders adding flags in bits 0-13 will not affect this predicate; changing bit 14 will.
 */

struct CRenderFlagObj {
    char m_pad[0x1e4];
    unsigned int m_nFlags;
    unsigned char GetFlagBit14();
};
unsigned char CRenderFlagObj::GetFlagBit14() {
    unsigned int v = m_nFlags;
    v >>= 14;
    v &= 1;
    return (unsigned char)v;
}
