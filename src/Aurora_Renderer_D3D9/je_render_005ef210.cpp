// Function: je_render_005ef210
// Address:  0x005ef210 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:16.658Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef210
/*
 * Notes:
 * Store the byte argument at +0x4AC. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CByte { char m_pad[0x4ac]; unsigned char m_n; void Set(unsigned char n); };
void CByte::Set(unsigned char n)
{
    m_n = n;
}
