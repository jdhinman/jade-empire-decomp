// Function: je_render_00632ab0
// Address:  0x00632ab0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:18.983Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632ab0
/*
 * Notes:
 * Bit 0 of the byte at +0x50, reached through the pointer at this-0x40 and then +8. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CFlag { char m_pad[0x50]; unsigned char m_n; };
struct CMid { char m_pad[8]; CFlag* m_p; };
struct CHost { CMid* m_p; char m_gap[0x3c]; struct CHere { int Bit(); } m_here; };
int CHost::CHere::Bit()
{
    CHost* pHost = (CHost*)((char*)this - 0x40);
    return pHost->m_p->m_p->m_n & 1;
}
