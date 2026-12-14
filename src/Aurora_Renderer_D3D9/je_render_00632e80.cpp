// Function: je_render_00632e80
// Address:  0x00632e80 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:19:32.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632e80
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRenderNode::GetBoundingBox (VA 0x00632E80, 51 bytes, Aurora_Renderer_D3D9.cpp) is a const dual-vector getter on an Aurora D3D9 render node/geometry object that retrieves two contiguous 3D vector fields (such as axis-aligned bounding box minimum and maximum extents).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): Pointer to the `CAuroraRenderNode` instance.
 * - `pMin` ([esp+4]): Non-null output `Vector3*` receiving the 12-byte `Vector3` at `this + 0x6C` (`m_vBoundsMin`).
 * - `pMax` ([esp+8]): Non-null output `Vector3*` receiving the 12-byte `Vector3` at `this + 0x78` (`m_vBoundsMax`).
 * 
 * Algorithm & Edge Cases:
 * Performs memberwise aggregate struct assignment `*pMin = m_vBoundsMin` followed by `*pMax = m_vBoundsMax`. Neither output pointer is checked for null; callers must supply valid writable `Vector3` pointers (or references, which produce identical x86 codegen).
 * 
 * Compiler Codegen:
 * Under MSVC .NET 2003 `/O2`, 12-byte POD struct assignment expands into three 32-bit integer `mov` load/store pairs rather than `rep movsd` or x87 `fld`/`fstp`. For the first vector, MSVC computes `lea eax, [ecx+0x6c]` and saves `esi` to copy the first two dwords while keeping `ecx` (`this`) live, reusing `eax` for the third dword. For the second vector, since `this` is no longer needed afterward, MSVC advances `ecx` directly (`add ecx, 0x78`) and copies all three dwords using `eax` and `ecx` before `pop esi; ret 0x8`.
 */

#include "je_common.h"

class CAuroraRenderNode {
public:
    unsigned char m_pad00[0x6C];
    Vector3 m_vBoundsMin;
    Vector3 m_vBoundsMax;

    void GetBoundingBox(Vector3* pMin, Vector3* pMax) const;
};

void CAuroraRenderNode::GetBoundingBox(Vector3* pMin, Vector3* pMax) const {
    *pMin = m_vBoundsMin;
    *pMax = m_vBoundsMax;
}
