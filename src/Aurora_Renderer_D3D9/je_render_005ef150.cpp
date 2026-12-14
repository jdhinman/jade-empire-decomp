// Function: je_render_005ef150
// Address:  0x005ef150 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:37.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef150
/*
 * Notes:
 * Copy 12 bytes from the argument onto the vector at +0x434. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

struct CVec { int m_x, m_y, m_z; };
struct CHost { char m_pad[0x434]; CVec m_v; void Set(const CVec* p); };
void CHost::Set(const CVec* p)
{
    m_v = *p;
}
