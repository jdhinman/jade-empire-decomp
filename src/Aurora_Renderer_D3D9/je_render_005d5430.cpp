// Function: je_render_005d5430
// Address:  0x005d5430 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:30:41.655Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d5430
/*
 * Notes:
 * Stores three 3D corner vectors defining a planar quad/parallelogram and computes the fourth corner vector as `(v0 - v1) + v2`.
 * 
 * Subsystem & Role:
 * Part of the rendering geometry/portal/quad subsystem (`CRenderParallelogram::SetFromThreeCorners`). Populates four contiguous 12-byte 3D vectors (`m_vCorner0` through `m_vCorner3`) from three input corner references by completing the parallelogram.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderParallelogram*` (0x30 bytes):
 *   - `+0x00`: `SRenderVec3 m_vCorner0` (`float x, y, z`)
 *   - `+0x0c`: `SRenderVec3 m_vCorner1`
 *   - `+0x18`: `SRenderVec3 m_vCorner2`
 *   - `+0x24`: `SRenderVec3 m_vCorner3`
 * - `v0`, `v1`, `v2`: `const SRenderVec3&` input corner references.
 * 
 * Algorithm & Side Effects:
 * 1. Copies `v0`, `v1`, and `v2` directly into `m_vCorner0`, `m_vCorner1`, and `m_vCorner2` (three 32-bit moves per vector).
 * 2. Evaluates `(v0 - v1) + v2` component-wise via inlined value-returning `operator-` and `operator+` (`return SRenderVec3(...)`) and writes the resulting coordinates into `m_vCorner3`.
 * 
 * Edge Cases & Invariants:
 * - Straight-line arithmetic with zero branches and zero external calls.
 * - Safe even if an input reference aliases one of the earlier corners because `v0`, `v1`, and `v2` are read before `m_vCorner3` is written.
 * 
 * Compiler Codegen:
 * MSVC 7.1 reserves `0x18` bytes on the stack for the two 12-byte return temporaries, performs all three `fsub` operations in x87 registers before spilling `z` to `[esp+0x20]`, and uses `fstp`/`mov` pairs to copy the final `x, y, z` components into `[ecx+0x24..0x2c]`.
 */

struct SRenderVec3 {
    float x;
    float y;
    float z;

    SRenderVec3() {}
    SRenderVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    SRenderVec3 operator-(const SRenderVec3& rhs) const {
        return SRenderVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    SRenderVec3 operator+(const SRenderVec3& rhs) const {
        return SRenderVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

class CRenderParallelogram {
public:
    SRenderVec3 m_vCorner0;
    SRenderVec3 m_vCorner1;
    SRenderVec3 m_vCorner2;
    SRenderVec3 m_vCorner3;

    void SetFromThreeCorners(const SRenderVec3& v0, const SRenderVec3& v1, const SRenderVec3& v2);
};

void CRenderParallelogram::SetFromThreeCorners(const SRenderVec3& v0, const SRenderVec3& v1, const SRenderVec3& v2) {
    m_vCorner0 = v0;
    m_vCorner1 = v1;
    m_vCorner2 = v2;
    m_vCorner3 = (v0 - v1) + v2;
}
