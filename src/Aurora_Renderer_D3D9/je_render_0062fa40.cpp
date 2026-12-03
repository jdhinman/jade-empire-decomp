// Function: je_render_0062fa40
// Address:  0x0062fa40 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T16:17:51.457Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fa40
/*
 * Notes:
 * Tiny frameless function (12 bytes) with EBP omission under /Oy. __cdecl calling convention with three stack arguments; compiler reads third argument at esp+0xc (12-byte offset past return address). Stores immediate byte value 1 to structure field at offset 0x11c (284 decimal) via pointer dereference. No frame pointer setup, no local variables, no callee stack cleanup (caller cleans). Straightforward single-store helper likely used to set a boolean/flag field on a renderer or game object passed as the third parameter. Full-TU match confirmed with canonical flags /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope.
 */

extern "C" void __cdecl sub_0062fa40(int a, int b, void* ptr) {
    *(unsigned char*)((char*)ptr + 0x11c) = 1;
}
