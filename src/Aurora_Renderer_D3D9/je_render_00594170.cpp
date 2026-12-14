// Function: je_render_00594170
// Address:  0x00594170 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:39.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594170
/*
 * Notes:
 * Copy 7 dwords from the argument's block at +0x1B0. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

struct CBlob { int m_w[7]; };
struct CHost { char m_pad[0x1b0]; CBlob m_blob; void Copy(const CHost* p); };
void CHost::Copy(const CHost* p)
{
    m_blob = p->m_blob;
}
