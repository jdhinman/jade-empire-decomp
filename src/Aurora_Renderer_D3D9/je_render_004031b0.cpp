// Function: je_render_004031b0
// Address:  0x004031b0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:30:20.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004031b0
/*
 * Notes:
 * A 16-byte struct instead of a char array, so the frame stays 0x10. Near-leaf in the D3D9 renderer. Keep the stack cleanup and the field offset. Neighbor functions share this body with a different displacement. Null is tested only where the original compare is present.
 */

struct CBuf { int m_a, m_b, m_c, m_d; };
struct COther { void Method(CBuf* pBuf, int* pField); };
struct CHost { char m_pad[0xc]; int m_nField; void Run(COther* pOther); };
void CHost::Run(COther* pOther)
{
    CBuf buf;
    pOther->Method(&buf, &m_nField);
}
