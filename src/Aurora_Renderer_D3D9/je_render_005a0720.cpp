// Function: je_render_005a0720
// Address:  0x005a0720 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:06:36.441Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0720
/*
 * Notes:
 * Extracts a render object's bounding volume as either an axis-aligned bounding box (returning `2`) or a transformed bounding sphere (returning `3`), returning `0` when the object's scale is below `0.001`.
 * 
 * Subsystem & Role:
 * Part of the rendering culling/visibility bounding-volume subsystem (`CRenderBoundVolume::ExtractBoundingVolume`). Provides callers with either the cached AABB (`m_vBoxMin`, `m_vBoxMax`) when AABB mode is globally enabled and non-degenerate, or a world-space sphere center and radius otherwise.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderBoundVolume*` containing:
 *   - `+0x00`: vtable (`+0x0c` virtual `TransformOrigin(SRenderVec3*, const SRenderVec4*)`)
 *   - `+0x04`: `SRenderBoundsOwner* m_pOwner` (`float m_fBoundingRadius` at `+0x60`)
 *   - `+0x44`: `SRenderVec3 m_vBoxMin`
 *   - `+0x50`: `SRenderVec3 m_vBoxMax`
 *   - `+0x6c`: `float m_fVolumeScale`
 * - `pOutA` (`SRenderVec3*`): receives AABB min (return `2`) or sphere center (return `3`).
 * - `pOutB` (`SRenderVec3*`): receives AABB max (return `2`).
 * - `pOutRadius` (`float*`): receives bounding sphere radius (return `3`).
 * - `nUnused` (`int`): unused 4th parameter (`ret 0x10`).
 * - Global `g_bUseAxisAlignedBounds` (`0x70c07c`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_fVolumeScale < 0.001` (double comparison against `0x706338`), returns `0`.
 * 2. If `g_bUseAxisAlignedBounds != 0` and `!CheckBoundsDegenerate(&m_vBoxMin, &m_vBoxMax)` (`0x5c2930`), copies `m_vBoxMin` and `m_vBoxMax` to `*pOutA` and `*pOutB` and returns `2`.
 * 3. Otherwise caches `pOwner = m_pOwner`, constructs local `vOrigin = (1.0f, 0.0f, 0.0f, 0.0f)`, calls virtual `TransformOrigin(pOutA, &vOrigin)`, writes `pOwner->m_fBoundingRadius` to `*pOutRadius`, and returns `3`.
 * 
 * Edge Cases & Invariants:
 * - Degenerate or tiny-scale objects (`< 0.001`) short-circuit without touching any output pointers.
 * 
 * Compiler Codegen:
 * Caching `pOwner = m_pOwner` before `TransformOrigin` keeps `pOwner` live in `edi` across the virtual call and fixes `this` in `esi` (`ebx`/`edi` for `&m_vBoxMin`/`&m_vBoxMax`), with `sub esp, 0x10` holding the 16-byte `SRenderVec4`.
 */

struct SRenderVec3 {
    float x;
    float y;
    float z;
};

struct SRenderVec4 {
    float x;
    float y;
    float z;
    float w;
};

extern int g_bUseAxisAlignedBounds;
extern "C" int CheckBoundsDegenerate(const SRenderVec3* pMin, const SRenderVec3* pMax);

struct SRenderBoundsOwner {
    unsigned char m_pad00[0x60];
    float m_fBoundingRadius;
};

class CRenderBoundVolume {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void TransformOrigin(SRenderVec3* pOutCenter, const SRenderVec4* pLocalOrigin);

    SRenderBoundsOwner* m_pOwner;
    unsigned char m_pad08[0x3c];
    SRenderVec3 m_vBoxMin;
    SRenderVec3 m_vBoxMax;
    unsigned char m_pad5C[0x10];
    float m_fVolumeScale;

    int ExtractBoundingVolume(SRenderVec3* pOutA, SRenderVec3* pOutB, float* pOutRadius, int nUnused);
};

int CRenderBoundVolume::ExtractBoundingVolume(SRenderVec3* pOutA, SRenderVec3* pOutB, float* pOutRadius, int nUnused) {
    if (m_fVolumeScale < 0.001) {
        return 0;
    }

    if (g_bUseAxisAlignedBounds && !CheckBoundsDegenerate(&m_vBoxMin, &m_vBoxMax)) {
        *pOutA = m_vBoxMin;
        *pOutB = m_vBoxMax;
        return 2;
    }

    SRenderBoundsOwner* pOwner = m_pOwner;
    SRenderVec4 vOrigin;
    vOrigin.w = 0.0f;
    vOrigin.z = 0.0f;
    vOrigin.y = 0.0f;
    vOrigin.x = 1.0f;
    TransformOrigin(pOutA, &vOrigin);
    *pOutRadius = pOwner->m_fBoundingRadius;
    return 3;
}
