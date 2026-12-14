// Function: je_render_00613080
// Address:  0x00613080 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:01.235Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613080
/*
 * Notes:
 * Call the global object with 0, then clear the global flag. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CGlobal { void Close(int n); };
extern CGlobal g_obj;
extern int g_nFlag;
void __cdecl Shutdown()
{
    g_obj.Close(0);
    g_nFlag = 0;
}
