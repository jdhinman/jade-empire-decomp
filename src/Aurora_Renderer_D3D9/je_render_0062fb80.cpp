// Function: je_render_0062fb80
// Address:  0x0062fb80 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:45.728Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fb80
/*
 * Notes:
 * Set or clear bit 0 of the byte at +0x1E6. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

struct CBits { char m_pad[0x1e6]; unsigned char m_nFlags; void Set(unsigned char nOn); };
void CBits::Set(unsigned char nOn)
{
    if (nOn)
        m_nFlags |= 1;
    else
        m_nFlags &= ~1u;
}
