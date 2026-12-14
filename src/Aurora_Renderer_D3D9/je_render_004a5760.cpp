// Function: je_render_004a5760
// Address:  0x004a5760 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:03.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5760
/*
 * Notes:
 * 64-bit subtract of the qword at +8 and the qword at +0x18. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CSpan { char m_pad[8]; __int64 m_a; char m_gap[8]; __int64 m_b; __int64 Diff(); };
__int64 CSpan::Diff()
{
    return m_a - m_b;
}
