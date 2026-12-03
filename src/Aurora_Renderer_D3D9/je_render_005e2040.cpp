// Function: je_render_005e2040
// Address:  0x005e2040 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:25:39.202Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2040
/*
 * Notes:
 * Purpose: Updates two scaled 3-component float color/vector fields on an Aurora D3D9 light/material object from its source definition using an optional scene/render-context scalar multiplier, then tail-calls a commit/upload method to apply the updated state to D3D9. Struct layout: On `this` (ECX, `AuroraD3D9Light`): `+0x04` is `m_pSource` (pointer to source descriptor, assumed non-null); `+0x38` is `m_pContext` (nullable pointer to context/renderer state); `+0x44` (12 bytes: `+0x44..+0x4c`) and `+0x6c` (12 bytes: `+0x6c..+0x74`) are the two destination `Color3` (RGB float) fields, separated by `0x28` bytes. On `m_pSource`: `+0x3c` (`+0x3c..+0x44`) and `+0x54` (`+0x54..+0x5c`) are the two source `Color3` fields, separated by `0x18` bytes. On `m_pContext`: `+0x238` is a `float` intensity/brightness scale factor. Edge cases: If `m_pContext` is null, the scale defaults to `1.0f` (loaded from `.rdata`), preserving the unscaled source colors; `m_pSource` is dereferenced unconditionally without a null check, so callers must ensure `+0x04` is valid. ABI & codegen notes: Uses MSVC .NET 2003 `__thiscall` (this in ECX, 0 stack args). Caching `m_pSource` before the ternary causes VC7.1 to load `[ecx+0x38]` into EDX and `[ecx+0x4]` into EAX before `test edx, edx`. Using an inline value-returning `Color3::operator*(float)` allocates one reused 12-byte stack temporary (`sub esp, 0xc`), copies the three scaled floats via integer registers (briefly spilling `esi` for the first copy while `eax`/`ecx`/`edx` are live), and emits a sibling tail-call `jmp` preserving `ecx` for the final member call.
 */

#include "je_common.h"

struct Color3 {
    float r, g, b;
    Color3() {}
    Color3(float cr, float cg, float cb) : r(cr), g(cg), b(cb) {}
    Color3 operator*(float scale) const {
        return Color3(r * scale, g * scale, b * scale);
    }
};

struct AuroraLightSource {
    uint8_t m_pad00[0x3c];
    Color3 m_cDiffuse;
    uint8_t m_pad48[0x0c];
    Color3 m_cAmbient;
};

struct AuroraRenderContext {
    uint8_t m_pad00[0x238];
    float m_fIntensityScale;
};

struct AuroraD3D9Light {
    uint8_t m_pad00[0x04];
    AuroraLightSource* m_pSource;
    uint8_t m_pad08[0x30];
    AuroraRenderContext* m_pContext;
    uint8_t m_pad3c[0x08];
    Color3 m_cScaledDiffuse;
    uint8_t m_pad50[0x1c];
    Color3 m_cScaledAmbient;

    void CommitLightState();
    void sub_005e2040();
};

void AuroraD3D9Light::sub_005e2040() {
    AuroraLightSource* src = m_pSource;
    float scale = (m_pContext != 0) ? m_pContext->m_fIntensityScale : 1.0f;
    m_cScaledDiffuse = src->m_cDiffuse * scale;
    m_cScaledAmbient = src->m_cAmbient * scale;
    CommitLightState();
}
