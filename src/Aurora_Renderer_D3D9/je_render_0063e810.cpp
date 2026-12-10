// Function: je_render_0063e810
// Address:  0x0063e810 (264 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:02:43.156Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e810
/*
 * Notes:
 * CD3D9ShaderManager::SelectLitShader (VA 0x0063e810, 264 bytes) is a Direct3D 9 renderer shader-selection entry point (__thiscall) that maps a material/render-state flag bitmask to a compiled lit vertex/pixel shader key.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `edi`): `CD3D9ShaderManager*` owning the shader cache and compilation helper `CompileOrFetchShader(uint32_t nShaderFlags, int32_t nPassType)` (VA 0x0063e5b0).
 * - `pMaterial` (`[esp+0x10]` after pushes, stored in `esi`): pointer to a render-state/material descriptor whose shader-feature bitfield resides at offset `+0xb8`:
 *   - bit 0 (`0x0001`): diffuse texture enabled (`m_bHasDiffuse`)
 *   - bits 1..4 (`0x0002..0x0010`): active light slots 0..3 (`m_bLight0..m_bLight3`)
 *   - bit 5 (`0x0020`): bump/normal map enabled (`m_bHasBumpMap`)
 *   - bit 6 (`0x0040`): specular map enabled (`m_bHasSpecMap`)
 *   - bits 7..11 (`0x0080..0x0800`): unsupported features for this shader family (environment map, detail map, fog, skinning, shadow).
 * 
 * Algorithm & Side Effects:
 * 1. Extracts bits 1..4 as booleans and sums them into `nActiveLights` (0..4), while also caching `bBump` and `bSpec`.
 * 2. Rejects any material setting bits 7..11 via five sequential early returns (`return 0;`), allowing the caller to fall back to another shader selector.
 * 3. Builds `nShaderKey` from diffuse (`0x10`), bump (`0x2`), and specular (`0x1`), then switches on `nActiveLights` (1..4 -> `0x1000`, `0x2000`, `0x4000`, `0x8000`; default 0 -> `0x0800`) via a 4-entry jump table.
 * 4. Calls `CompileOrFetchShader(nShaderKey, 1)` and returns the resulting shader handle.
 * 
 * Compiler Codegen Notes:
 * - Writing a single `CompileOrFetchShader(nShaderKey, 1)` call after the `switch` causes MSVC 7.1 `/O2` to tail-duplicate the call and epilogue into all five switch branches and shrink-wrap `push edi; mov edi, ecx` past the light-bit extraction prologue.
 * - Separate `if (...) return 0;` guards emit individual `test al, 0x80` / `test ah, 0x1/0x2/0x4/0x8` checks rather than collapsing bits 8..11 into `test ah, 0xf`.
 * - Reading bit 0 via a `uint8_t` bitfield in a union produces `test BYTE PTR [esi+0xb8], 1` without extending the live range of the 32-bit flag word.
 */

#include "je_common.h"

struct SShaderMaterialFlags {
    uint8_t m_pad00[0xb8];
    union {
        struct {
            uint32_t m_bHasDiffuse32 : 1;
            uint32_t m_bLight0 : 1;
            uint32_t m_bLight1 : 1;
            uint32_t m_bLight2 : 1;
            uint32_t m_bLight3 : 1;
            uint32_t m_bHasBumpMap : 1;
            uint32_t m_bHasSpecMap : 1;
            uint32_t m_bHasEnvMap : 1;
            uint32_t m_bHasDetail : 1;
            uint32_t m_bHasFog : 1;
            uint32_t m_bHasSkinning : 1;
            uint32_t m_bHasShadow : 1;
        };
        struct {
            uint8_t m_bHasDiffuse : 1;
        };
    };
};

struct CD3D9ShaderManager {
    void* CompileOrFetchShader(uint32_t nShaderFlags, int32_t nPassType);
    void* SelectLitShader(const SShaderMaterialFlags* pMaterial);
};

void* CD3D9ShaderManager::SelectLitShader(const SShaderMaterialFlags* pMaterial) {
    bool bL0 = pMaterial->m_bLight0 != 0;
    bool bL1 = pMaterial->m_bLight1 != 0;
    bool bL2 = pMaterial->m_bLight2 != 0;
    bool bL3 = pMaterial->m_bLight3 != 0;
    bool bBump = pMaterial->m_bHasBumpMap != 0;
    bool bSpec = pMaterial->m_bHasSpecMap != 0;
    int32_t nActiveLights = bL3 + bL2 + bL1 + bL0;

    if (pMaterial->m_bHasEnvMap) return 0;
    if (pMaterial->m_bHasDetail) return 0;
    if (pMaterial->m_bHasFog) return 0;
    if (pMaterial->m_bHasSkinning) return 0;
    if (pMaterial->m_bHasShadow) return 0;

    uint32_t nShaderKey = 0;
    if (pMaterial->m_bHasDiffuse) {
        nShaderKey |= 0x10;
    }
    if (bBump) {
        nShaderKey |= 0x2;
    }
    if (bSpec) {
        nShaderKey |= 0x1;
    }

    switch (nActiveLights) {
        case 1:
            nShaderKey |= 0x1000;
            break;
        case 2:
            nShaderKey |= 0x2000;
            break;
        case 3:
            nShaderKey |= 0x4000;
            break;
        case 4:
            nShaderKey |= 0x8000;
            break;
        default:
            nShaderKey |= 0x0800;
            break;
    }
    return CompileOrFetchShader(nShaderKey, 1);
}
