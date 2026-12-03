// Function: je_render_005db170
// Address:  0x005db170 (525 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:50:50.148Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005db170
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005DB170, 525 bytes, 11 stack args / ret 0x2C, local frame 0x8) that populates 20-byte screen-space quad vertices (`struct ScreenQuadVertex { Vector3 pos; Vector2 uv; }` at offsets +0x00..+0x08 for xyz and +0x0C..+0x10 for uv) for a texture/surface object. It queries texture dimensions through virtual table slots +0x0C (`GetWidth()`) and +0x08 (`GetHeight()`) returning signed 32-bit integers, computing D3D9 half-texel offsets `0.5f / width` and `0.5f / height`. Corner UVs `(0, maxV)`, `(0, 0)`, `(maxU, 0)`, `(maxU, maxV)` are mapped into `verts[0..3]` via the 4-entry permutation table `uvOrder` (+0x08 stack arg). When `mirrorHorizontal` (bool at +0x24 stack arg) is false, `*outVertexCount` is set to 4; when true, `*outVertexCount` is set to 8 and `verts[4..7].uv` mirror `verts[3..0].uv` in reverse order. If UV orientation is flipped (`verts[3].uv.x < verts[0].uv.x || verts[1].uv.x < verts[0].uv.x`, and analogously for `v`), the corresponding half-texel offset is negated before being added to all `*outVertexCount` vertices. Positions are then generated with inverted normalized Y (`1.0f - y` top, `1.0f - (y + height)` bottom, `z = 0.0f`), spanning `[x, x + width]` for a single quad or split across `[x, x + width * 0.5f]` and `[x + width * 0.5f, x + width]` for the 8-vertex mirrored pair. ABI/codegen notes: using inline `SetUV`/`SetPos` helpers reproduces the exact `&verts[uvOrder[k]]` CSE (`lea edx, [ecx+edx*4]`), integer-register float copies, and zero-spill x87 FPU stack layout; writing `verts[0..1]` inside both branches of `if (!mirrorHorizontal)` allows MSVC 2003 to hoist the common prefix across the branch identically. The 11th stack parameter (+0x28) is unused. Edge cases: zero texture width or height would divide by zero; negative or zero `*outVertexCount` is guarded by the signed loop check; `verts` must have capacity for 8 vertices when `mirrorHorizontal` is true.
 */

#include "je_common.h"

struct ScreenQuadVertex {
    Vector3 pos;
    Vector2 uv;
    void SetPos(float px, float py, float pz) { pos.x = px; pos.y = py; pos.z = pz; }
    void SetUV(float tu, float tv) { uv.x = tu; uv.y = tv; }
};

struct TextureSurface {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual int32_t GetHeight();
    virtual int32_t GetWidth();

    void sub_005db170(
        ScreenQuadVertex *verts,
        int32_t *outVertexCount,
        const int32_t *uvOrder,
        float x,
        float y,
        float width,
        float height,
        float maxU,
        float maxV,
        bool mirrorHorizontal,
        int32_t unusedFlag
    );
};

void TextureSurface::sub_005db170(
    ScreenQuadVertex *verts,
    int32_t *outVertexCount,
    const int32_t *uvOrder,
    float x,
    float y,
    float width,
    float height,
    float maxU,
    float maxV,
    bool mirrorHorizontal,
    int32_t unusedFlag
) {
    (void)unusedFlag;
    float halfTexelU = 0.5f / (float)GetWidth();
    float halfTexelV = 0.5f / (float)GetHeight();

    verts[uvOrder[0]].SetUV(0.0f, maxV);
    verts[uvOrder[1]].SetUV(0.0f, 0.0f);
    verts[uvOrder[2]].SetUV(maxU, 0.0f);
    verts[uvOrder[3]].SetUV(maxU, maxV);

    if (!mirrorHorizontal) {
        *outVertexCount = 4;
    } else {
        *outVertexCount = 8;
        verts[4].uv = verts[3].uv;
        verts[5].uv = verts[2].uv;
        verts[6].uv = verts[1].uv;
        verts[7].uv = verts[0].uv;
    }

    if (verts[3].uv.x < verts[0].uv.x || verts[1].uv.x < verts[0].uv.x) {
        halfTexelU = -halfTexelU;
    }
    if (verts[3].uv.y < verts[0].uv.y || verts[1].uv.y < verts[0].uv.y) {
        halfTexelV = -halfTexelV;
    }

    for (int32_t i = 0; i < *outVertexCount; ++i) {
        verts[i].uv.x += halfTexelU;
        verts[i].uv.y += halfTexelV;
    }

    if (!mirrorHorizontal) {
        verts[0].SetPos(x, 1.0f - y, 0.0f);
        verts[1].SetPos(x, 1.0f - (y + height), 0.0f);
        verts[2].SetPos(x + width, 1.0f - (y + height), 0.0f);
        verts[3].SetPos(x + width, 1.0f - y, 0.0f);
    } else {
        verts[0].SetPos(x, 1.0f - y, 0.0f);
        verts[1].SetPos(x, 1.0f - (y + height), 0.0f);
        verts[2].SetPos(x + width * 0.5f, 1.0f - (y + height), 0.0f);
        verts[3].SetPos(x + width * 0.5f, 1.0f - y, 0.0f);
        verts[4].SetPos(x + width * 0.5f, 1.0f - y, 0.0f);
        verts[5].SetPos(x + width * 0.5f, 1.0f - (y + height), 0.0f);
        verts[6].SetPos(x + width, 1.0f - (y + height), 0.0f);
        verts[7].SetPos(x + width, 1.0f - y, 0.0f);
    }
}
