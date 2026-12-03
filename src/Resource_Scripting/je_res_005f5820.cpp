// Function: je_res_005f5820
// Address:  0x005f5820 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:01.335Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5820
/*
 * Notes:
 * Resource_Scripting.cpp __thiscall method (VA 0x005f5820, 83 bytes, 0 stack args, plain ret) on a ScriptResource object whose float field m_fVal sits at offset +0x7c. Purpose: when m_fVal is non-zero, it temporarily sets a global render state variable to 3, invokes two zero-argument __cdecl render setup helpers (je_render_005c8f20 and je_render_00598cd0), draws/applies a 4-float parameter call je_render_005c7810(val, 0.0f, 0.0f, 1.0f), and restores the saved render state. ABI/codegen rationale: caching m_fVal in a local float before the branch makes MSVC .NET 2003 (/O2 /Oy) allocate a 4-byte stack slot via `push ecx`, store `eax` into `[esp]`, compare against `0.0f` with `fucompp; fnstsw ax; test ah, 0x44; jnp`, and reload `[esp+0x4]` into `ecx` after the two intervening calls without needing to preserve `this`, while `esi` preserves the global render state. Edge cases: exact `0.0f` (and `-0.0f`) takes the `jnp` fast-exit without modifying global state; `NaN` sets both C3 and C2 (`0x44`, even parity) so `jnp` falls through and executes the render path.
 */

#include "je_common.h"

extern int32_t g_nRenderState;
extern void __cdecl je_render_005c8f20();
extern void __cdecl je_render_00598cd0();
extern void __cdecl je_render_005c7810(float a, float b, float c, float d);

struct ScriptResource {
    uint8_t pad[0x7c];
    float m_fVal;

    void sub_005f5820();
};

void ScriptResource::sub_005f5820() {
    float val = m_fVal;
    if (val != 0.0f) {
        int32_t saved = g_nRenderState;
        g_nRenderState = 3;
        je_render_005c8f20();
        je_render_00598cd0();
        je_render_005c7810(val, 0.0f, 0.0f, 1.0f);
        g_nRenderState = saved;
    }
}
