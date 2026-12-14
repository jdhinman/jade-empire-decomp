// Function: je_render_00599380
// Address:  0x00599380 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:08.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599380
/*
 * Notes:
 * Return the int at +0x50 when the byte at +0x54 is set, otherwise 0. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CPick { char m_pad[0x50]; int m_nValue; unsigned char m_nFlag; int Get(); };
int CPick::Get()
{
    if (m_nFlag)
        return m_nValue;
    return 0;
}
