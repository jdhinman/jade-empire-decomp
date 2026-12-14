// Function: je_render_005ca160
// Address:  0x005ca160 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:29:39.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca160
/*
 * Notes:
 * Forward three cdecl arguments to virtual 0 on the global object. Near-leaf in the D3D9 renderer. It does not allocate except je_render_00622640, which asks for 12 bytes. Keep the stack cleanup and the field offsets. Neighbor functions use the same body with a different displacement or bit. Null is tested only where the original compare is present.
 */

struct CGlobal { virtual void Method(int a, int b, int c); };
extern CGlobal* g_pObj;
void __cdecl Run(int nA, int nB, int nC)
{
    g_pObj->Method(nA, nB, nC);
}
