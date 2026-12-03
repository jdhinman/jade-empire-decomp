// Function: je_render_0064b6f0
// Address:  0x0064b6f0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:53.145Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b6f0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl helper sub_0064b6f0 (VA 0x0064B6F0, 82 bytes) sets three renderer parameters to 1.0f (0x3F800000) via je_render_005c2a60 before calling je_render_005ff230 with zero arguments. The first two targets are static global objects passed by address (&g_target1, &g_target2), whereas the third target is resolved through a global pointer g_pTarget3 (mov eax, ds:<addr>) offset by +0x7C (add eax, 0x7c) to obtain &g_pTarget3->field_7c. ABI and codegen rationale: je_render_005c2a60 is a __cdecl function taking (void*, const float&). Binding the 1.0f literal to a const float& parameter creates a per-statement temporary whose lifetime ends at each semicolon, so MSVC .NET 2003 allocates one shared 4-byte stack slot (push ecx), schedules the 0x3f800000 store right before each call, leaves caller-cleanup arguments accumulated on the stack across all four calls, and reclaims all 28 bytes (0x1c) with a single add esp, 0x1c before ret. Edge cases: g_pTarget3 is assumed non-null prior to invocation because +0x7C pointer arithmetic is performed unconditionally without a null guard or SEH frame.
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
