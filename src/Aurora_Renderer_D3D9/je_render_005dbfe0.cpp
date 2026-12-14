// Function: je_render_005dbfe0
// Address:  0x005dbfe0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:36:10.682Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbfe0
/*
 * Notes:
 * Store the word argument at +0x48. Near-leaf in the D3D9 renderer. No allocation. The global or the field offset is the whole behavior. A hook should keep the byte return in al and must not pop a stack argument this function does not take.
 */

struct CWord { char m_pad[0x48]; unsigned short m_w; void Set(unsigned short n); };
void CWord::Set(unsigned short n)
{
    m_w = n;
}
