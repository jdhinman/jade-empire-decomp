// Function: je_render_00593f10
// Address:  0x00593f10 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:38:04.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593f10
/*
 * Notes:
 * Store the second argument at +0xC of the object at +8. Near-leaf in the D3D9 renderer. No allocation. Keep the field offsets and the stack cleanup. Sibling functions differ by a compare constant or a displacement.
 */

struct CInner { char m_pad[0xc]; int m_n; };
struct CHost { char m_pad[8]; CInner* m_p; void Set(int nUnused, int n); };
void CHost::Set(int nUnused, int n)
{
    m_p->m_n = n;
}
