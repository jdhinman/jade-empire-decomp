// Function: je_render_00599140
// Address:  0x00599140 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:06.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599140
/*
 * Notes:
 * Return the compare as an int so eax is cleared before sete. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

extern void* g_pCurrent;
struct CNode { int IsCurrent(); };
int CNode::IsCurrent()
{
    return this == g_pCurrent;
}
