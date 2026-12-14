// Function: je_render_00594aa0
// Address:  0x00594aa0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:38:40.209Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594aa0
/*
 * Notes:
 * CAuroraRenderStateBlock::ResetRenderStateDefaults (54 bytes, __thiscall, 0 stack parameters, plain ret) resets a contiguous 28-byte block of seven 32-bit render/UI state fields inside an Aurora D3D9 renderer object to their default configuration.
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `CAuroraRenderStateBlock*` with seven consecutive `int32_t` state fields starting at offset +0x1B0:
 *   - `+0x1B0` (`m_nBlendEnable`): set to `0`
 *   - `+0x1B4` (`m_nSrcBlendMode`): set to `5`
 *   - `+0x1B8` (`m_nDestBlendMode`): set to `5`
 *   - `+0x1BC` (`m_nAlphaTestEnable`): set to `0`
 *   - `+0x1C0` (`m_nCullMode`): set to `2`
 *   - `+0x1C4` (`m_nDepthBiasMode`): set to `0`
 *   - `+0x1C8` (`m_nStencilMode`): set to `0`
 * 
 * Algorithm and side effects:
 * - Unconditionally overwrites the seven fields at `[this+0x1B0 .. this+0x1C8]` in ascending offset order, called from UI rendering setup to restore baseline state before issuing draw passes.
 * - No heap allocations, no external calls, no branches, and no return value.
 * 
 * Edge cases and codegen notes:
 * - Assumes `this` (ECX) is a valid non-null object pointer.
 * - Under MSVC 7.1 `/O2`, repeated constants are hoisted into scratch registers (`xor eax, eax` for the four `0` stores, `mov edx, 5` for the two `5` stores), while the single occurrence of `2` is emitted as an immediate store (`mov dword ptr [ecx+0x1c0], 2`).
 */

#include "je_common.h"

class CAuroraRenderStateBlock {
public:
    uint8_t m_pad000[0x1B0];
    int32_t m_nBlendEnable;
    int32_t m_nSrcBlendMode;
    int32_t m_nDestBlendMode;
    int32_t m_nAlphaTestEnable;
    int32_t m_nCullMode;
    int32_t m_nDepthBiasMode;
    int32_t m_nStencilMode;

    void ResetRenderStateDefaults();
};

void CAuroraRenderStateBlock::ResetRenderStateDefaults() {
    m_nBlendEnable = 0;
    m_nSrcBlendMode = 5;
    m_nDestBlendMode = 5;
    m_nAlphaTestEnable = 0;
    m_nCullMode = 2;
    m_nDepthBiasMode = 0;
    m_nStencilMode = 0;
}
