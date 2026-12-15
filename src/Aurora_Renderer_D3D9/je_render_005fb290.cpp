// Function: je_render_005fb290
// Address:  0x005fb290 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:58:51.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fb290
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraPostEffect::IsEffectActive() (Aurora_Renderer_D3D9.cpp, VA 0x005fb290, 56 bytes) determines whether a D3D9 post-processing / visual effect instance should be rendered on the current frame by checking the global enable toggle, the active render-context feature flag, and a minimum floating-point intensity threshold.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CAuroraPostEffect*`): Effect object.
 *   - `+0x04` (`m_pOwner`): Pointer to `CAuroraSceneOwner`, queried via `GetRenderContext()` (`0x0059d010`).
 *   - `+0x6c` (`m_fIntensity`): 32-bit float representing current effect strength/weight.
 * - `CAuroraRenderContext` (returned by `0x0059d010`):
 *   - `+0x128` (`m_bEffectFeatureEnabled`): 32-bit boolean flag indicating renderer support/enable state.
 * - `g_bPostProcessEnabled` (`0x0070c528`): Global 32-bit enable flag.
 * 
 * Algorithm & Edge Cases:
 * Short-circuits to `0` (`FALSE`) if `g_bPostProcessEnabled == 0`, if `m_pOwner->GetRenderContext()->m_bEffectFeatureEnabled == 0`, or if `m_fIntensity <= 0.001f` (or NaN, via `test ah, 0x41; jne`). Otherwise returns `1` (`TRUE`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 schedules `cmp ds:<addr>, 0` before `push esi; mov esi, ecx`, compares `m_fIntensity` against the 32-bit float constant `0.001f` (`0x006e8218`) with `fld`/`fcomp`/`fnstsw ax`/`test ah, 0x41`, and shares a single `xor eax, eax; pop esi; ret` false-return tail.
 */

#include "je_common.h"

extern int32_t g_bPostProcessEnabled;

struct CAuroraRenderContext {
    unsigned char m_pad00[0x128];
    int32_t m_bEffectFeatureEnabled;
};

struct CAuroraSceneOwner {
    CAuroraRenderContext* GetRenderContext();
};

class CAuroraPostEffect {
public:
    unsigned char m_pad00[0x4];
    CAuroraSceneOwner* m_pOwner;
    unsigned char m_pad08[0x64];
    float m_fIntensity;

    int32_t IsEffectActive();
};

int32_t CAuroraPostEffect::IsEffectActive() {
    if (g_bPostProcessEnabled != 0 &&
        m_pOwner->GetRenderContext()->m_bEffectFeatureEnabled != 0 &&
        m_fIntensity > 0.001f) {
        return 1;
    }
    return 0;
}
