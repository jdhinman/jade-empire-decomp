// Function: je_render_005ff8c0
// Address:  0x005ff8c0 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:44:34.975Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff8c0
/*
 * Notes:
 * Computes an unnormalized surface normal vector for a 3D triangle defined by three vertices by evaluating the cross product `(v0 - v2) x (v1 - v2)`.
 * 
 * Subsystem & Role:
 * Part of the rendering/collision triangle geometry subsystem (`CTriangleGeometryHelper::ComputeTriangleNormal`). Forms two edge vectors anchored at `v2` and delegates to the engine's cross-product helper (`0x5c0c00`), returning the resulting 12-byte 3D vector by value.
 * 
 * Parameters & Return Value:
 * - `this`: `CTriangleGeometryHelper*` (unused; standard `__thiscall` method).
 * - Hidden sret return pointer (`[esp+0x38]`): `SRenderVec3*` receiving the cross product `(x, y, z)`.
 * - `v0`, `v1`, `v2`: `const SRenderVec3&` three triangle vertex positions.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `vEdge0 = v0 - v2` component-wise into a local 12-byte `SRenderVec3`.
 * 2. Computes `vEdge1 = v1 - v2` component-wise into a second local 12-byte `SRenderVec3`.
 * 3. Invokes `ComputeCrossProduct(vEdge0, vEdge1)` (`0x5c0c00`) into a third temporary, copies the 3 floats into the hidden return slot, and returns the hidden return pointer in `eax`.
 * 
 * Edge Cases & Invariants:
 * - Pure read-only geometry calculation with zero branches; degenerate triangles yield `(0, 0, 0)`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 reserves `0x24` bytes on the stack (`3 * 12` bytes: `vEdge0`, `vEdge1`, and the shared temporary for `operator-` / `ComputeCrossProduct` sret), computes the two edge subtractions via x87 `fld/fsub/fstp`, and cleans up the three `__cdecl` arguments with `add esp, 0xc`.
 */

struct SRenderVec3 {
    float x;
    float y;
    float z;

    SRenderVec3 operator-(const SRenderVec3& rhs) const {
        SRenderVec3 out;
        out.x = x - rhs.x;
        out.y = y - rhs.y;
        out.z = z - rhs.z;
        return out;
    }
};

SRenderVec3 ComputeCrossProduct(const SRenderVec3& a, const SRenderVec3& b);

class CTriangleGeometryHelper {
public:
    SRenderVec3 ComputeTriangleNormal(const SRenderVec3& v0, const SRenderVec3& v1, const SRenderVec3& v2);
};

SRenderVec3 CTriangleGeometryHelper::ComputeTriangleNormal(const SRenderVec3& v0, const SRenderVec3& v1, const SRenderVec3& v2) {
    SRenderVec3 vEdge0 = v0 - v2;
    SRenderVec3 vEdge1 = v1 - v2;
    return ComputeCrossProduct(vEdge0, vEdge1);
}
