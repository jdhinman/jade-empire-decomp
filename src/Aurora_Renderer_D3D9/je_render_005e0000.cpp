// Function: je_render_005e0000
// Address:  0x005e0000 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:33.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0000
/*
 * Notes:
 * Call the object at +4 with both arguments and a 1 between them, then return 1. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

struct CInner { void Use(int nA, int nOne, int nB); };
struct CHost { char m_pad[4]; CInner m_inner; int Run(int nA, int nB); };
int CHost::Run(int nA, int nB)
{
    m_inner.Use(nA, 1, nB);
    return 1;
}
