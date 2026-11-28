// Function: je_render_0064b6f0
// Address:  0x0064b6f0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-11-28T13:43:53.145Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b6f0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl helper sub_0064b6f0 (VA 0x0064B6F0, 82 bytes, 21 instructions) taking zero arguments and returning void. It invokes je_render_005c2a60 three times with a constant float value of 1.0f (0x3F800000) passed by const reference (const float&), then invokes je_render_005ff230() with no arguments. The first two calls pass static global addresses (g_szParam1, g_szParam2), while the third loads the global pointer g_pRendererState and computes &g_pRendererState->field_7c via add eax, 0x7c. MSVC .NET 2003 allocates one 4-byte stack temporary via push ecx and reuses that single slot across all three full expressions (addressed at [esp+0x8], [esp+0x10], and [esp+0x18] as __cdecl arguments accumulate), cleaning all 28 bytes (0x1c = 4 local + 3 * 8 args) at the end with add esp, 0x1c. Edge cases: no null check guards g_pRendererState before offsetting by 0x7c, so a null pointer passes 0x7c into je_render_005c2a60; helpers are extern "C" with no local destructors or SEH frame.
 */

#include "je_common.h"

struct RendererState {
    uint8_t pad00[0x7c];
    uint32_t field_7c;
};

extern const char g_szParam1[];
extern const char g_szParam2[];
extern RendererState* g_pRendererState;

extern "C" void __cdecl je_render_005c2a60(const void* target, const float& val);
extern "C" void __cdecl je_render_005ff230();

void __cdecl sub_0064b6f0() {
    je_render_005c2a60(g_szParam1, 1.0f);
    je_render_005c2a60(g_szParam2, 1.0f);
    je_render_005c2a60(&g_pRendererState->field_7c, 1.0f);
    je_render_005ff230();
}
