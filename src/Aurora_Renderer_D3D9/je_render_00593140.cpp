// Function: je_render_00593140
// Address:  0x00593140 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:51.566Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593140
/*
 * Notes:
 * sub_00593140 (0x00593140, Aurora_Renderer_D3D9.cpp) is a 5-byte stub in the Aurora D3D9 renderer that ignores its single 4-byte stack argument and unconditionally returns 0 (NULL/false/S_OK). At the ABI level it matches both a 1-argument __stdcall function and a 1-argument __thiscall virtual method (commonly a base-class default virtual stub in a renderer/COM-style interface whose unused this pointer in ECX is ignored and whose single stack parameter is popped via ret 0x4). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning integer 0 emits xor eax, eax followed by ret 0x4 with no frame pointer setup, matching all 5 bytes identically.
 */

#include "je_common.h"

int __stdcall sub_00593140(int unusedArg) {
    (void)unusedArg;
    return 0;
}
