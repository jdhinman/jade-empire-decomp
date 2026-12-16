// Function: je_render_005a7e40
// Address:  0x005a7e40 (1708 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:36:51.779Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a7e40
/*
 * Notes:
 * CAuroraRenderNode::CollideSegment (VA 0x005A7E40, 1708 bytes, Aurora_Renderer_D3D9.cpp; virtual slot 8 at vtable +0x20) recursively tests a 3D line segment against an Aurora scene-graph node's local AABB/mesh geometry and its child hierarchy, transforming the segment into node-local space and transforming the resulting hit position and hit normal back into parent space.
 * 
 * Calling Convention & ABI:
 * - MSVC __thiscall virtual method: `this` in ECX (saved in ESI), 9 stack DWORDs (`Vec3 vStart`, `Vec3 vEnd`, `Vec3* pOutHit`, `CollisionQuery* pQuery`, `float fScale`), cleaned via `ret 0x24`, returning the winning `CAuroraRenderNode*` in EAX (or NULL on miss).
 * - Stack frame is 0x48 bytes (`sub esp, 0x48`), preserving EBX (`pQuery`), EBP (`fScale`), ESI (`this`), EDI; uses x87 FPU throughout and SSE `prefetcht0` (`_mm_prefetch`).
 * 
 * Struct Layouts & Virtual Calls:
 * - CAuroraRenderNode: vtable +0x04 `GetName()`, +0x20 `CollideSegment(...)`, +0x40 `IntersectMesh(Vec3*, Vec3*, Vec3*, CollisionQuery*, float)` (e.g. AABBNodeHolder::IntersectSegment at 0x005A7D50); +0x04 `MeshHeader* m_pMesh` (`+0x08 void* m_pOwner`), +0x08 `Vec3 m_vPos`, +0x14 `Quat m_qRot` (WXYZ), +0x24 `float m_fScale`, +0x2C `CAuroraRenderNode** m_ppChildren`, +0x30 `int m_nNumChildren`.
 * - CollisionQuery: +0x60 `Vec3 m_vHitPos`, +0x84 `Vec3 m_vHitNormal`, +0x90 `const char* m_szHitName`, +0x9C `int m_nFlags9c`.
 * - File-local static `Vec3 s_vHitPos` stores the world-space hit point; global `g_szLastHitNodeName` records the hit node name.
 * 
 * Algorithm & Edge Cases:
 * 1. Scales `fScale *= m_fScale`, translates `vStart`/`vEnd` by `-fScale * m_vPos`, and if `!IsIdentity()` (`m_qRot.w != 1.0f && m_qRot.w != -1.0f`) computes the 9 quaternion products (`xx, yy, zz, xy, xz, xw, yz, yw, zw`) once and rotates both endpoints by `m_qRot^{-1}`.
 * 2. Calls `IntersectMesh(&vStart, &vEnd, &vEnd, pQuery, fScale)`. On non-zero hit (unless `m_nFlags9c != 0 && nRes == -1`), sets `pHitNode = this` and records `GetName()` (or `""` if `m_pMesh->m_pOwner == NULL`).
 * 3. Recursively traverses children with software prefetching (`_mm_prefetch` on child `[1]` when `nNum > 1`, and `[i+2]` inside an unrolled `0..nNum-3` loop plus 2 tail calls when `nNum > 2`), clamping `vEnd` on each closer hit.
 * 4. If `pHitNode != NULL`, transforms `vEnd` (and `pQuery->m_vHitNormal` if `pQuery != NULL`) back using the cached 9 quaternion products (or translation-only if identity), writes `pQuery->m_vHitPos` and `*pOutHit` when non-null.
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * - Writing `m_qRot.w == 1.0f || m_qRot.w == -1.0f` (instead of integer pointer casts) allows MSVC 7.1 `/O2 /G7` to emit direct `cmp DWORD PTR [esi+0x14], 0x3f800000 / 0xbf800000` without CSEing `[esi+0x14]` into EAX.
 * - Storing the 6 upper quaternion terms `(xz, yw, yz, xw, yy, xx)` in `float fQuatTerms[6]` (`[esp+0x40..0x54]`, reusing `fQuatTerms[5]` for `fScale * m_vPos.x` before `xx` is written) while keeping `zw, xy, zz` as scalar floats (`[esp+0x34..0x3c]`, allowing `zz` to share `[esp+0x3c]` with `zz + xx`) aligns both the exact 0x48 frame layout and MSVC 7.1's x87 `SymCmp` canonicalization across `vStart.z`/`vEnd.z` and `m_vHitNormal.z`, yielding a 100% (519/519 instructions, 1708 bytes) exact match.
 */

#include <xmmintrin.h>

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct Quat {
    float w;
    Vec3 v;
};

struct MeshHeader {
    unsigned char m_pad0[0x08];
    void* m_pOwner;
};

struct CollisionQuery {
    unsigned char m_pad0[0x60];
    Vec3 m_vHitPos;
    unsigned char m_pad6c[0x18];
    Vec3 m_vHitNormal;
    const char* m_szHitName;
    unsigned char m_pad94[0x08];
    int m_nFlags9c;
};

extern const char* g_szLastHitNodeName;

struct CAuroraRenderNode {
    virtual void v0();
    virtual const char* GetName();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7();
    virtual CAuroraRenderNode* CollideSegment(Vec3 vStart, Vec3 vEnd, Vec3* pOutHit, CollisionQuery* pQuery, float fScale);
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15();
    virtual int IntersectMesh(Vec3* pStart, Vec3* pEnd, Vec3* pOutEnd, CollisionQuery* pQuery, float fScale);

    MeshHeader* m_pMesh;
    Vec3 m_vPos;
    Quat m_qRot;
    float m_fScale;
    int m_nPad28;
    CAuroraRenderNode** m_ppChildren;
    int m_nNumChildren;

    bool IsIdentity() const {
        return (m_qRot.w == 1.0f || m_qRot.w == -1.0f);
    }
};

CAuroraRenderNode* CAuroraRenderNode::CollideSegment(Vec3 vStart, Vec3 vEnd, Vec3* pOutHit, CollisionQuery* pQuery, float fScale) {
    fScale = fScale * m_fScale;
    CAuroraRenderNode* pHitNode = 0;
    static Vec3 s_vHitPos(0.0f, 0.0f, 0.0f);

    float zw, xy, zz;
    float fQuatTerms[6];
    fQuatTerms[5] = fScale * m_vPos.x;
    float sx = vStart.x - fQuatTerms[5];
    float sy = vStart.y - fScale * m_vPos.y;
    float sz = vStart.z - fScale * m_vPos.z;
    float ex = vEnd.x - fQuatTerms[5];
    float ey = vEnd.y - fScale * m_vPos.y;
    float ez = vEnd.z - fScale * m_vPos.z;
    if (!IsIdentity()) {
        fQuatTerms[5] = m_qRot.v.x * m_qRot.v.x;
        fQuatTerms[4] = m_qRot.v.y * m_qRot.v.y;
        zz = m_qRot.v.z * m_qRot.v.z;
        xy = m_qRot.v.y * m_qRot.v.x;
        fQuatTerms[0] = m_qRot.v.z * m_qRot.v.x;
        fQuatTerms[3] = m_qRot.v.x * m_qRot.w;
        fQuatTerms[2] = m_qRot.v.z * m_qRot.v.y;
        fQuatTerms[1] = m_qRot.v.y * m_qRot.w;
        zw = m_qRot.v.z * m_qRot.w;

        vStart.x = 2.0f * ((fQuatTerms[0] - fQuatTerms[1]) * sz - (zz + fQuatTerms[4]) * sx + (zw + xy) * sy) + sx;
        vEnd.x   = 2.0f * ((fQuatTerms[0] - fQuatTerms[1]) * ez - (zz + fQuatTerms[4]) * ex + (zw + xy) * ey) + ex;
        vStart.y = 2.0f * ((xy - zw) * sx - (zz + fQuatTerms[5]) * sy + (fQuatTerms[2] + fQuatTerms[3]) * sz) + sy;
        vEnd.y   = 2.0f * ((xy - zw) * ex - (zz + fQuatTerms[5]) * ey + (fQuatTerms[2] + fQuatTerms[3]) * ez) + ey;
        vStart.z = 2.0f * ((fQuatTerms[2] - fQuatTerms[3]) * sy + (fQuatTerms[1] + fQuatTerms[0]) * sx - (fQuatTerms[4] + fQuatTerms[5]) * sz) + sz;
        vEnd.z   = 2.0f * ((fQuatTerms[2] - fQuatTerms[3]) * ey + (fQuatTerms[1] + fQuatTerms[0]) * ex - (fQuatTerms[4] + fQuatTerms[5]) * ez) + ez;
    } else {
        vStart.x = sx; vStart.y = sy; vStart.z = sz;
        vEnd.x = ex; vEnd.y = ey; vEnd.z = ez;
    }

    int nRes = IntersectMesh(&vStart, &vEnd, &vEnd, pQuery, fScale);
    if (nRes != 0) {
        if (pQuery->m_nFlags9c == 0 || nRes != -1) {
            pHitNode = this;
            if (m_pMesh->m_pOwner != 0) {
                g_szLastHitNodeName = GetName();
                pQuery->m_szHitName = GetName();
            } else {
                g_szLastHitNodeName = "";
                pQuery->m_szHitName = "";
            }
        }
    }

    int nNum = m_nNumChildren;
    if (nNum > 1) {
        _mm_prefetch((const char*)&m_ppChildren[1]->m_vPos, _MM_HINT_T0);
    }
    if (nNum > 2) {
        for (int i = 0; i < m_nNumChildren - 2; i++) {
            CAuroraRenderNode** ppKids = m_ppChildren;
            _mm_prefetch((const char*)&ppKids[i + 2]->m_vPos, _MM_HINT_T0);
            CAuroraRenderNode* pChildHit = ppKids[i]->CollideSegment(vStart, vEnd, &vEnd, pQuery, fScale);
            if (pChildHit) {
                pHitNode = pChildHit;
            }
        }
        CAuroraRenderNode* pChildHit = m_ppChildren[m_nNumChildren - 2]->CollideSegment(vStart, vEnd, &vEnd, pQuery, fScale);
        if (pChildHit) {
            pHitNode = pChildHit;
        }
        pChildHit = m_ppChildren[m_nNumChildren - 1]->CollideSegment(vStart, vEnd, &vEnd, pQuery, fScale);
        if (pChildHit) {
            pHitNode = pChildHit;
        }
    } else {
        for (int i = 0; i < m_nNumChildren; i++) {
            CAuroraRenderNode* pChildHit = m_ppChildren[i]->CollideSegment(vStart, vEnd, &vEnd, pQuery, fScale);
            if (pChildHit) {
                pHitNode = pChildHit;
            }
        }
    }

    if (pHitNode) {
        if (!IsIdentity()) {
            s_vHitPos.x = (((xy - zw) * vEnd.y - (zz + fQuatTerms[4]) * vEnd.x + (fQuatTerms[1] + fQuatTerms[0]) * vEnd.z) * 2.0f + fScale * m_vPos.x) + vEnd.x;
            s_vHitPos.y = (((zw + xy) * vEnd.x - (zz + fQuatTerms[5]) * vEnd.y + (fQuatTerms[2] - fQuatTerms[3]) * vEnd.z) * 2.0f + fScale * m_vPos.y) + vEnd.y;
            s_vHitPos.z = (((fQuatTerms[2] + fQuatTerms[3]) * vEnd.y + (fQuatTerms[0] - fQuatTerms[1]) * vEnd.x - (fQuatTerms[4] + fQuatTerms[5]) * vEnd.z) * 2.0f + fScale * m_vPos.z) + vEnd.z;

            if (pQuery) {
                float nx = pQuery->m_vHitNormal.x;
                float ny = pQuery->m_vHitNormal.y;
                float nz = pQuery->m_vHitNormal.z;
                pQuery->m_vHitNormal.x = ((xy - zw) * ny - (zz + fQuatTerms[4]) * nx + (fQuatTerms[1] + fQuatTerms[0]) * nz) * 2.0f + nx;
                pQuery->m_vHitNormal.y = ((zw + xy) * nx - (zz + fQuatTerms[5]) * ny + (fQuatTerms[2] - fQuatTerms[3]) * nz) * 2.0f + ny;
                pQuery->m_vHitNormal.z = ((fQuatTerms[2] + fQuatTerms[3]) * ny + (fQuatTerms[0] - fQuatTerms[1]) * nx - (fQuatTerms[4] + fQuatTerms[5]) * nz) * 2.0f + nz;
                pQuery->m_vHitPos = s_vHitPos;
            }
        } else {
            s_vHitPos.x = fScale * m_vPos.x + vEnd.x;
            s_vHitPos.y = fScale * m_vPos.y + vEnd.y;
            s_vHitPos.z = fScale * m_vPos.z + vEnd.z;
            if (pQuery) {
                pQuery->m_vHitPos = s_vHitPos;
            }
        }
        if (pOutHit) {
            *pOutHit = s_vHitPos;
        }
    }
    return pHitNode;
}
