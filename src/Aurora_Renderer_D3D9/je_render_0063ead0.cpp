// Function: je_render_0063ead0
// Address:  0x0063ead0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:38.529Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063ead0
/*
 * Notes:
 * Zero the ints at +0x100, +0x104, and +0xFC, and the byte at +0xF8. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

struct CBlk {
    char m_pad[0xf8];
    unsigned char m_nFlag;
    char m_gap[3];
    int m_a, m_b, m_c;
    CBlk* Clear();
};
CBlk* CBlk::Clear()
{
    m_b = 0;
    m_c = 0;
    m_a = 0;
    m_nFlag = 0;
    return this;
}
