// Function: je_render_005dbf40
// Address:  0x005dbf40 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:30:21.966Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbf40
/*
 * Notes:
 * Copy 12 bytes from the argument onto the vector at +0x20. Near-leaf in the D3D9 renderer. Keep the stack cleanup and the field offset. Neighbor functions share this body with a different displacement. Null is tested only where the original compare is present.
 */

struct CVec { int m_x, m_y, m_z; };
struct CHost { char m_pad[0x20]; CVec m_v; void Set(const CVec* p); };
void CHost::Set(const CVec* p)
{
    m_v = *p;
}
