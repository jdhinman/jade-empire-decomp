// Function: je_render_005e7f00
// Address:  0x005e7f00 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:13.241Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7f00
/*
 * Notes:
 * Return 1 when bit n of the dword at +0x49C is set. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CBits {
    char m_pad[0x49c];
    unsigned int m_nBits;
    unsigned char Test(int nBit);
};
unsigned char CBits::Test(int nBit)
{
    return (m_nBits & (1u << nBit)) != 0;
}
