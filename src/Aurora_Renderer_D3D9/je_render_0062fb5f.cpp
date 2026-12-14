// Function: je_render_0062fb5f
// Address:  0x0062fb5f (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:34.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fb5f
/*
 * Notes:
 * Set or clear bit 7 of the byte at +0x1E5. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

struct CBits { char m_pad[0x1e5]; unsigned char m_nFlags; void Set(unsigned char nOn); };
void CBits::Set(unsigned char nOn)
{
    if (nOn)
        m_nFlags |= 0x80;
    else
        m_nFlags &= ~0x80;
}
