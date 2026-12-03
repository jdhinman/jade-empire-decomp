// Function: je_render_0062fb30
// Address:  0x0062fb30 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:33:12.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fb30
/*
 * Notes:
 * Purpose: Member setter method in Aurora_Renderer_D3D9.cpp that enables bit 1 (mask 0x2) of a renderer state/dirty bitfield byte on the AuroraRendererD3D9 instance, leaving all other bits unchanged. Struct offsets: `this` (in `ecx`) points to the `AuroraRendererD3D9` object; offset `0x1e5` holds an 8-bit flags or dirty-state byte (`flags_1e5`). ABI & codegen rationale: Uses standard MSVC `__thiscall` (implicit via non-static member function `AuroraRendererD3D9::sub_0062fb30`) with zero stack arguments (`ret` with no immediate cleanup). Defining the method out-of-line ensures MSVC .NET 2003 (`/O2 /Ob2 /Oy`) emits the symbol without stack frame setup and folds `flags_1e5 |= 0x2` directly into `or BYTE PTR [ecx+0x1e5], 0x2` followed by `ret`. Edge cases: Idempotent operation; performs no null-pointer check on `this` and assumes a valid `AuroraRendererD3D9` instance.
 */

#include "je_common.h"

struct AuroraRendererD3D9 {
    uint8_t pad_000[0x1e5];
    uint8_t flags_1e5;

    void sub_0062fb30();
};

void AuroraRendererD3D9::sub_0062fb30() {
    flags_1e5 |= 0x2;
}
