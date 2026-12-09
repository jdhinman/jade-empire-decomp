// Function: je_render_00613ef0
// Address:  0x00613ef0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:39:00.037Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613ef0
/*
 * Notes:
 * Purpose: renderer-side state latch. The routine takes no arguments, reads nothing, and writes the immediate 1 into a 32-bit global at VA 0x79E870 (unpacked image layout, inside the .data region, zero-initialized on load). It returns immediately, so calling it flips that global from its default 0 to 1 exactly once per call. The Mirage index places it under Aurora_Renderer_D3D9 and lists a renderer/D3D9 initializer among its callers, so the global most plausibly records a one-shot renderer mode or 'device ready' condition that later render passes can test. A whole-image scan for direct references turned up no other immediate writer and no direct call site in the unpacked .text, which means the caller reaches it through a computed pointer or table entry rather than a fixed relative call; treat the global as renderer-internal and do not depend on a stable reader. ABI and codegen: plain __cdecl, no parameters, no return value in EAX, no locals, so /O2 emits no frame setup and no stack cookie, and the store uses the absolute-addressed C7 05 form with a <addr> relocation rather than a register-relative store. Modding use: hooking this function is a cheap way to detect the moment the renderer leaves its uninitialized state; patching it to store 0 instead keeps the flag clear, and the two-instruction body means any replacement has to preserve both the absolute store width and the bare cdecl return.
 */

#include "je_common.h"

int g_d3dDeviceLost;

void sub_00613ef0()
{
    g_d3dDeviceLost = 1;
}
