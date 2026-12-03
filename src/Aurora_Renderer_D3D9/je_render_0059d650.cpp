// Function: je_render_0059d650
// Address:  0x0059d650 (1034 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:19:56.191Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d650
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x0059D650, 1034 bytes, ret 0x8, 0x84-byte local frame) that transforms a dynamic mesh/cloth instance's vertex arrays into a local coordinate frame by applying an inverse rigid transform (translation by -offset and rotation by the inverse/conjugate of orientation). Struct layout: [this+0x04] holds a MeshHeader* whose signed 16-bit vertex count lives at [header+0xEC]; [this+0x80] points to primary 12-byte Vec3 positions, [this+0x84] points to 12-byte Vec3 normals (rotated only, without subtracting offset), and [this+0x88] points to secondary/previous 12-byte Vec3 positions (translated by -offset and rotated). Stack arguments are const Vec3& offset ([esp+0x88]) and const Quat& orientation ([esp+0x8C]) in (w, x, y, z) layout. Each array update invokes __cdecl helper je_render_005c1070(Quat *out, const Quat *in) returning the inverted/conjugated quaternion pointer in eax, checks IEEE-754 bits of q.w directly against 0x3f800000 (+1.0f) and 0xbf800000 (-1.0f) as an identity-rotation fast path, and otherwise applies v + 2*(q_xyz x (q_xyz x v + w*v)) using x87 arithmetic with three distinct 16-byte Quat stack temporaries and 12-byte Vec3 return temporaries. Edge cases: when m_nVertexCount <= 0 the loop is skipped immediately without touching vertex pointers; identity/anti-identity quaternions bypass the 9 quaternion products and write the translated (or original normal) vector straight back; m_pHeader is cached in a stack slot before the loop while m_nVertexCount is reloaded each iteration across external calls.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator-(const Vec3 &rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct Quat {
    float w, x, y, z;
};

extern "C" Quat *je_render_005c1070(Quat *out, const Quat *in);

static __forceinline Vec3 RotateByInv(const Vec3 &v, const Quat &q) {
    Quat qTmp;
    Quat *pQ = je_render_005c1070(&qTmp, &q);
    if (*(const volatile uint32_t *)pQ != 0x3f800000 && *(const volatile uint32_t *)pQ != 0xbf800000) {
        float xx = pQ->x * pQ->x;
        float yy = pQ->y * pQ->y;
        float zz = pQ->z * pQ->z;
        float xy = pQ->y * pQ->x;
        float xz = pQ->z * pQ->x;
        float wx = (*(const volatile float *)&pQ->w) * pQ->x;
        float yz = pQ->z * pQ->y;
        float wy = (*(const volatile float *)&pQ->w) * pQ->y;
        float wz = (*(const volatile float *)&pQ->w) * pQ->z;
        return Vec3(
            2.0f * (-(yy + zz) * v.x + (wy + xz) * v.z + (xy - wz) * v.y) + v.x,
            2.0f * ((yz - wx) * v.z - (xx + zz) * v.y + (xy + wz) * v.x) + v.y,
            2.0f * ((yz + wx) * v.y - (xx + yy) * v.z + (xz - wy) * v.x) + v.z
        );
    }
    return v;
}

struct MeshHeader {
    uint8_t pad00[0xec];
    int16_t m_nVertexCount;
};

struct AuroraClothMesh {
    uint32_t m_nPad00;
    MeshHeader *m_pHeader;
    uint8_t m_pad08[0x78];
    Vec3 *m_pPositions;
    Vec3 *m_pNormals;
    Vec3 *m_pPositions2;

    void sub_0059d650(const Vec3 &offset, const Quat &orientation);
};

void AuroraClothMesh::sub_0059d650(const Vec3 &offset, const Quat &orientation) {
    MeshHeader *header = m_pHeader;
    for (int i = 0; i < header->m_nVertexCount; ++i) {
        m_pPositions[i] = RotateByInv(m_pPositions[i] - offset, orientation);
        m_pNormals[i] = RotateByInv(m_pNormals[i], orientation);
        m_pPositions2[i] = RotateByInv(m_pPositions2[i] - offset, orientation);
    }
}
