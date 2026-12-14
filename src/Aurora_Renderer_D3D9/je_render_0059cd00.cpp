// Function: je_render_0059cd00
// Address:  0x0059cd00 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:45.890Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cd00
/*
 * Notes:
 * Start passes its only pointer argument to a cdecl helper together with a zero mode. The helper cleans both stack slots. There is no null check and no other argument. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

void __cdecl Use(void* p, int n);
void __cdecl Start(void* p)
{
    Use(p, 0);
}
