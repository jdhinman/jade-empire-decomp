// Function: je_render_00597da0
// Address:  0x00597da0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:30:20.180Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597da0
/*
 * Notes:
 * The function pointer is stdcall, so the caller does not pop the argument. Near-leaf in the D3D9 renderer. Keep the stack cleanup and the field offset. Neighbor functions share this body with a different displacement. Null is tested only where the original compare is present.
 */

extern void* g_pObj;
extern void (__stdcall *g_fn)(void*);
void __cdecl Run()
{
    if (g_pObj)
    {
        g_fn(g_pObj);
        g_pObj = 0;
    }
}
