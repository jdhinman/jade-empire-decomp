// Function: je_render_0060e8f0
// Address:  0x0060e8f0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:23.939Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060e8f0
/*
 * Notes:
 * Purpose: sub_0060e8f0 (Aurora_Renderer_D3D9.cpp, called by je_render_0060f760) is a D3D9 renderer parameter-clamping wrapper. It first calls je_render_0060a3e0(context, handle, &first, &second) to validate and resolve a render resource/handle pair into two 32-bit outputs. Only when that lookup returns true (al != 0) does it clamp the incoming float parameter (value, at [esp+0x20] after prologue) to the closed range [0.0f, 256.0f] (IEEE-754 0x00000000 to 0x43800000, typical for D3D9 specular power or material/fog/LOD scalar properties) and forward (first, second, paramA, paramB, clampedValue, flags) to je_render_0060dd70.
 * 
 * Stack & ABI Layout: Standard __cdecl void function taking 6 32-bit stack arguments (caller cleans 0x10 bytes for je_render_0060a3e0 and 0x18 bytes for je_render_0060dd70). The 0xc-byte local frame places clampedValue at [esp+0x00], second at [esp+0x04], and first at [esp+0x08], with incoming arguments at [esp+0x10]..[esp+0x24] (arg1..arg6). MSVC .NET 2003 hoists loading arg2 into edx before sub esp, 0xc and schedules the six pushes for je_render_0060dd70 across eax/ecx/edx.
 * 
 * Codegen & Edge Cases: Using an explicit if/else-if/else chain into a block-scoped local float reproduces the exact MSVC x87 comparison sequence: fld/fcomp 0.0f with test ah, 0x5; jp (branch when >= 0.0f or unordered) and fld/fcomp 256.0f with test ah, 0x41; jne (branch when <= 256.0f or unordered), materializing 0.0f/256.0f/value directly into [esp] via integer mov instructions. Edge cases: if je_render_0060a3e0 returns false, je_render_0060dd70 is skipped completely; boundary values 0.0f and 256.0f fall through to the else branch; NaN fails both strict comparisons and passes through unchanged to je_render_0060dd70.
 */

#include "je_common.h"

extern bool ResolveRenderTarget(void* context, uint32_t handle, uint32_t* outFirst, uint32_t* outSecond);
extern void ApplyRenderState(uint32_t first, uint32_t second, uint32_t paramA, uint32_t paramB, float clampedValue, uint32_t flags);

void __cdecl sub_0060e8f0(void* context, uint32_t handle, uint32_t paramA, uint32_t paramB, float value, uint32_t flags) {
    uint32_t first;
    uint32_t second;
    if (ResolveRenderTarget(context, handle, &first, &second)) {
        float clampedValue;
        if (value < 0.0f) {
            clampedValue = 0.0f;
        } else if (value > 256.0f) {
            clampedValue = 256.0f;
        } else {
            clampedValue = value;
        }
        ApplyRenderState(first, second, paramA, paramB, clampedValue, flags);
    }
}
