// Function: je_render_0059d3c0
// Address:  0x0059d3c0 (519 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:59:20.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d3c0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x0059D3C0, 519 bytes, ret 0x8, 0x48-byte local frame) that transforms a mesh's local-space vertices into world/render space and populates three parallel 12-byte Vec3 output arrays on the render mesh instance. Object layout: `this+0x04` holds `MeshData *m_pMeshData`, `this+0x80` holds primary transformed positions `Vec3 *m_pPositions`, `this+0x84` holds vertex normals `Vec3 *m_pNormals`, and `this+0x88` holds a duplicate/secondary position array `Vec3 *m_pPrevPositions` (e.g. shadow or previous-frame positions). Inside `MeshData`, `mesh+0xEC` is the signed 16-bit vertex count (`int16_t m_nVertexCount`) and `mesh+0x190` is the source vertex array (`Vec3 *m_pVertices`). Parameters are `(const Vec3 &offset, const Quat &rotation)` using BioWare's `(w, x, y, z)` quaternion layout (`w` at `+0x00`). Edge cases: when `m_nVertexCount <= 0` (`cmp word ptr [esi+0xEC], 0; jle`), the loop and callee-saved pushes (`ebx/ebp/edi`) are bypassed cleanly; when `rotation.w == 1.0f || rotation.w == -1.0f`, MSVC .NET 2003 lowers the float equality checks directly to integer bit-pattern compares (`0x3f800000` / `0xbf800000`) and skips the 9-product x87 rotation block, copying `v` directly before adding `offset`. Each transformed vertex writes `v` to both `m_pPositions[i]` and `m_pPrevPositions[i]`, while writing a constant +Z unit normal `(0.0f, 0.0f, 1.0f)` (whose stack temporary initialization is hoisted into the loop preheader) to `m_pNormals[i]`. Component-wise assignment into `Vec3 v` combined with the inlined `Quat::Rotate` and `operator+` preserves the prologue zero-initialization, exact 0x48 stack layout, and exact x87 register scheduling.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

inline Vec3 operator+(const Vec3 &a, const Vec3 &b) {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct Quat {
    float w, x, y, z;

    __forceinline Vec3 Rotate(const Vec3 &v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = x * y;
        float xz = x * z;
        float xw = w * x;
        float yz = y * z;
        float yw = w * y;
        float zw = w * z;
        return Vec3(
            (((xy - zw) * v.y - (yy + zz) * v.x) + (xz + yw) * v.z) * 2.0f + v.x,
            (((yz - xw) * v.z - (xx + zz) * v.y) + (xy + zw) * v.x) * 2.0f + v.y,
            (((yz + xw) * v.y - (xx + yy) * v.z) + (xz - yw) * v.x) * 2.0f + v.z
        );
    }
};

struct MeshData {
    uint8_t pad00[0xec];
    int16_t m_nVertexCount;
    uint8_t padEE[0x190 - 0xee];
    Vec3 *m_pVertices;
};

struct AuroraRenderMesh {
    uint32_t pad00;
    MeshData *m_pMeshData;
    uint8_t pad08[0x80 - 0x08];
    Vec3 *m_pPositions;
    Vec3 *m_pNormals;
    Vec3 *m_pPrevPositions;

    void sub_0059d3c0(const Vec3 &offset, const Quat &rotation);
};

void AuroraRenderMesh::sub_0059d3c0(const Vec3 &offset, const Quat &rotation) {
    MeshData *mesh = m_pMeshData;
    Vec3 v;
    for (int32_t i = 0; i < mesh->m_nVertexCount; ++i) {
        v.x = mesh->m_pVertices[i].x;
        v.y = mesh->m_pVertices[i].y;
        v.z = mesh->m_pVertices[i].z;
        v = rotation.Rotate(v) + offset;
        m_pPositions[i] = v;
        m_pNormals[i] = Vec3(0.0f, 0.0f, 1.0f);
        m_pPrevPositions[i] = v;
    }
}
