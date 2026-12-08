// Function: je_render_005ff240
// Address:  0x005ff240 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:25:19.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff240
/*
 * Notes:
 * sub_005ff240 is a 10-byte __cdecl leaf that zeroes a 16-bit global and returns. The WORD-sized store marks the global as 16-bit (short, unsigned short, or wchar_t under /Zc:wchar_t-); ds:<addr> means file-scope storage, not a member field. Callers je_crt_004a3a40 and je_res_0064ccf0 point to a shared flag reset used by CRT lifecycle code and the resource manager. No args, no locals, no stack frame, so no /GS cookie.
 */

unsigned short g_nSomething;

void ResetSomething()
{
    g_nSomething = 0;
}
