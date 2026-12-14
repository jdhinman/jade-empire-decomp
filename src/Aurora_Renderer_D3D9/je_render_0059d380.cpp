// Function: je_render_0059d380
// Address:  0x0059d380 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:42.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d380
/*
 * Notes:
 * Set or clear bit 1 of the dword at +0x12C. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

struct CBits { char m_pad[0x12c]; unsigned int m_nFlags; void Set(unsigned char nOn); };
void CBits::Set(unsigned char nOn)
{
    if (nOn)
        m_nFlags |= 2;
    else
        m_nFlags &= ~2u;
}
