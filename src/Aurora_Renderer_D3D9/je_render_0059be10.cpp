// Function: je_render_0059be10
// Address:  0x0059be10 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:03.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059be10
/*
 * Notes:
 * Return when the byte global is set or the dword global is null, otherwise tail-call. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

extern unsigned char g_nBusy;
extern int g_pObj;
void __cdecl Kick();
void __cdecl Run()
{
    if (g_nBusy)
        return;
    if (!g_pObj)
        return;
    Kick();
}
