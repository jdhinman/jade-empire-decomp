// Function: je_render_005a3280
// Address:  0x005a3280 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:35.421Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3280
/*
 * Notes:
 * Default stub virtual or member predicate in Aurora_Renderer_D3D9.cpp (VA 0x005a3280, 5 bytes) returning boolean false while cleaning 8 bytes (two 32-bit stack parameters) from the caller stack via ret 0x8. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oy, returning a bool false from either a 2-argument __thiscall class method (typically a base-class virtual method stub in the D3D9 renderer hierarchy) or a 2-argument __stdcall free function compiles identically to xor al, al followed by ret 0x8 without touching ECX or any struct fields. No frame pointer or stack cookies are emitted.
 */

#include "je_common.h"

struct AuroraRendererNode {
    bool sub_005a3280(uint32_t firstArg, uint32_t secondArg);
};

bool AuroraRendererNode::sub_005a3280(uint32_t firstArg, uint32_t secondArg) {
    (void)firstArg;
    (void)secondArg;
    return false;
}
