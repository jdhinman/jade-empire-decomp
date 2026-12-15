// Function: je_render_005ef3b0
// Address:  0x005ef3b0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:00:42.323Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef3b0
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRenderNode::GetBoundingBox (VA 0x005ef3b0, 65 bytes) is a __thiscall accessor in Aurora_Renderer_D3D9.cpp that optionally copies two adjacent 12-byte 3D vectors (min/max bounding coordinates or paired spatial vectors) stored at offsets +0x394 and +0x3A0 into caller-provided output pointers.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): pointer to CAuroraRenderNode:
 *   - `+0x394`: `Vector3 m_vMinBounds` (12 bytes: three 32-bit floats)
 *   - `+0x3A0`: `Vector3 m_vMaxBounds` (12 bytes: three 32-bit floats)
 * - `pMinBounds` ([esp+0x4]): optional `Vector3*` destination; skipped when NULL.
 * - `pMaxBounds` ([esp+0x8]): optional `Vector3*` destination; skipped when NULL. Callee cleans 8 bytes via `ret 0x8`.
 * 
 * Algorithm & Edge Cases:
 * - Tests `pMinBounds != NULL`; if non-null, copies all three 32-bit components from `[ecx+0x394..+0x39C]` into `*pMinBounds`.
 * - Independently tests `pMaxBounds != NULL`; if non-null, copies all three 32-bit components from `[ecx+0x3A0..+0x3A8]` into `*pMaxBounds`. Both pointers may safely be NULL or non-NULL in any combination.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` shrink-wraps `push esi` / `pop esi` around the first 12-byte struct copy (preserving `ecx` via `lea edx, [ecx+0x394]` for the second branch), and then clobbers `ecx` directly (`add ecx, 0x3a0`) for the second 12-byte copy since `this` is dead afterward.
 */

#include "je_common.h"

class CAuroraRenderNode
{
public:
    unsigned char m_pad00[0x394];
    Vector3 m_vMinBounds;
    Vector3 m_vMaxBounds;

    void GetBoundingBox(Vector3* pMinBounds, Vector3* pMaxBounds);
};

void CAuroraRenderNode::GetBoundingBox(Vector3* pMinBounds, Vector3* pMaxBounds)
{
    if (pMinBounds != 0)
    {
        *pMinBounds = m_vMinBounds;
    }

    if (pMaxBounds != 0)
    {
        *pMaxBounds = m_vMaxBounds;
    }
}
