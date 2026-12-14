// Function: je_render_0059de40
// Address:  0x0059de40 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:43.821Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059de40
/*
 * Notes:
 * Return 1 when bit n of the dword at +0x9C is set. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

struct CBits { char m_pad[0x9c]; unsigned int m_nBits; int Test(int nBit); };
int CBits::Test(int nBit)
{
    return (m_nBits & (1u << nBit)) != 0;
}
