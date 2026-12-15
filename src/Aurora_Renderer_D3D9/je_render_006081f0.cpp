// Function: je_render_006081f0
// Address:  0x006081f0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:37:46.307Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006081f0
/*
 * Notes:
 * CAurModelInstance::HasSpecialPassMaterial (Aurora_Renderer_D3D9.cpp) iterates over a model instance's render part array to determine whether any eligible renderable part references a material with a special-pass flag enabled.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CAurModelInstance` pointer.
 *   - `0x268` (`CAurRenderPart** m_ppRenderParts`): Backing pointer array of render parts.
 *   - `0x26c` (`int32_t m_nNumRenderParts`): Signed count of render parts in the array.
 * - `CAurRenderPart`:
 *   - `0x0c` (`CAurMaterialData* m_pMaterial`): Pointer to the part's material descriptor.
 *   - `0x14` (`uint8_t m_nRenderFlags`): Bitfield; bit `0x20` excludes the part from this check.
 *   - `0x30` (`uint32_t m_nPartType`): Part type enum; types `0` and `4` are skipped.
 * - `CAurMaterialData`:
 *   - `0x58` (`uint8_t m_bHasSpecialPass`): Non-zero indicates the material requires the special rendering pass.
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` from `0` to `m_nNumRenderParts - 1` (returns `false` immediately if `m_nNumRenderParts <= 0`).
 * 2. Skips parts where `m_nPartType == 4`, `m_nPartType == 0`, or `(m_nRenderFlags & 0x20) != 0`.
 * 3. Returns `true` on the first eligible part whose `m_pMaterial->m_bHasSpecialPass != 0`; otherwise returns `false`.
 * 
 * Codegen & ABI:
 * - MSVC 7.1 `/O2 /Oy /G7` `__thiscall` returning `bool` in `al`, using `add esi, 1` and a pointer induction variable `edx` stepped by 4 bytes per iteration.
 */

#include "je_common.h"

struct CAurMaterialData {
    uint8_t m_pad00[0x58];
    uint8_t m_bHasSpecialPass;
};

struct CAurRenderPart {
    uint8_t m_pad00[0x0c];
    CAurMaterialData* m_pMaterial;
    uint8_t m_pad10[0x04];
    uint8_t m_nRenderFlags;
    uint8_t m_pad15[0x1b];
    uint32_t m_nPartType;
};

class CAurModelInstance {
public:
    uint8_t m_pad00[0x268];
    CAurRenderPart** m_ppRenderParts;
    int32_t m_nNumRenderParts;

    bool HasSpecialPassMaterial();
};

bool CAurModelInstance::HasSpecialPassMaterial() {
    for (int32_t i = 0; i < m_nNumRenderParts; ++i) {
        CAurRenderPart* pPart = m_ppRenderParts[i];
        if (pPart->m_nPartType != 4 && pPart->m_nPartType != 0 && (pPart->m_nRenderFlags & 0x20) == 0) {
            if (pPart->m_pMaterial->m_bHasSpecialPass != 0) {
                return true;
            }
        }
    }
    return false;
}
