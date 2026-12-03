// Function: je_render_006111c0
// Address:  0x006111c0 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:23:21.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006111c0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x006111C0, 132 bytes, 0 stack args, ECX=this) that recomputes a bounding sphere's center and radius from an axis-aligned bounding box (AABB). Struct layout: +0x08 float m_fRadius (half the AABB diagonal length), +0x14..+0x1F BoundingVec3 m_vMax (AABB max corner x/y/z), +0x20..+0x2B BoundingVec3 m_vMin (AABB min corner x/y/z), and +0x2C..+0x37 BoundingVec3 m_vCenter (sphere midpoint). It computes m_vCenter = (m_vMin + m_vMax) / 2.0f by inlining component-wise vector addition into a 12-byte stack temporary and calling extern __cdecl operator/(const BoundingVec3&, float) (je_game_004185c0) with a hidden 12-byte sret buffer on the stack and literal 2.0f (0x40000000), copying the 3 floats returned via EAX into [esi+0x2C]. It then reuses the first 12-byte stack temporary for inline m_vMax - m_vMin, calls extern __cdecl VectorLength(const BoundingVec3&) (je_render_005c09a0), multiplies ST(0) by 0.5f from .rdata, coalesces both __cdecl stack cleanups into add esp, 0x10, and stores the radius at [esi+0x08]. Constructor-based inline operator+/operator- lets MSVC 7.1 construct temporaries in place (0x18 frame, no extra copies). Edge cases: no degenerate/NaN checks; inverted bounds still yield a non-negative radius via vector magnitude, and zero-volume boxes yield radius 0.0f.
 */

#include "je_common.h"

struct BoundingVec3 {
    float x, y, z;
    BoundingVec3() {}
    BoundingVec3(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
    BoundingVec3 operator+(const BoundingVec3& o) const { return BoundingVec3(x + o.x, y + o.y, z + o.z); }
    BoundingVec3 operator-(const BoundingVec3& o) const { return BoundingVec3(x - o.x, y - o.y, z - o.z); }
};

extern BoundingVec3 __cdecl operator/(const BoundingVec3& v, float s);
extern float __cdecl VectorLength(const BoundingVec3& v);

struct BoundingVolume {
    uint32_t m_nField00;
    uint32_t m_nField04;
    float m_fRadius;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    BoundingVec3 m_vMax;
    BoundingVec3 m_vMin;
    BoundingVec3 m_vCenter;

    void sub_006111c0();
};

void BoundingVolume::sub_006111c0() {
    m_vCenter = (m_vMin + m_vMax) / 2.0f;
    m_fRadius = VectorLength(m_vMax - m_vMin) * 0.5f;
}
