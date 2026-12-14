// Function: je_render_0061d330
// Address:  0x0061d330 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:37.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d330
/*
 * Notes:
 * Return the global id, initializing it from a name when it is still -1. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
 */

extern int g_nId;
extern char g_szName[];
void __cdecl Init(char* p);
int __cdecl Get()
{
    if (g_nId != -1)
        return g_nId;
    Init(g_szName);
    return g_nId;
}
