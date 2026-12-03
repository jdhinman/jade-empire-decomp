// Function: je_render_005e2f90
// Address:  0x005e2f90 (1338 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:40:14.559Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2f90
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005E2F90, 1338 bytes, 374 instructions, ret 0x8) that computes a unit outward/separation normal vector from a 4-vertex quad collision or rendering primitive toward a query 3D point. Struct layout: vtable at +0x00 with virtual CVector GetCenter() const at slot 48 (+0xC0), a 4-vertex quad subobject at +0x6C exposing const CVector &GetVertex(int) const (je_render_005d6290), and a stored plane normal CVector m_normal at +0x9C. ABI & codegen: returns CVector (12 bytes) by value via hidden sret pointer at [esp+0xB4] (returned in EAX) with const CVector &point at [esp+0xB8] and 0xA0-byte stack frame holding CVector edges[4] ([esp+0x70]), float edgeLenSq[4] ([esp+0xA0]), CVector diff ([esp+0x20]), and CVector result ([esp+0x2C]). Binding const CQuadVerts &quad = m_quad before edges[4] hoists lea ebp,[ecx+0x6c] to instruction 6 before zero-initialization; a shared float len local allows stack slot reuse at [esp+0x10] alongside this and minDistSq; an inline free operator/(const CVector&, float) with a s != 0.0f guard causes MSVC 7.1 to emit an out-of-line call (je_game_004185c0) on the cold early return while inlining the edge-projection and final normalization divisions. Edge cases: if any edge has squared length < 1e-6f (degenerate quad), falls back to normalized (point - GetCenter()), or global default normal if magnitude < 0.001f. Otherwise seeds result from m_normal (or -m_normal if dot(point - v0, m_normal) < 0) and minDistSq = dot * dot, refines against all 4 edge segments via PointToSegmentDistSq (je_render_005d5260) and all 4 vertices via MagnitudeSquared (je_render_005c09d0), and normalizes result (falling back to m_normal if Magnitude < 0.001f).
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    CVector operator-(const CVector &o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }
    CVector operator-() const {
        return CVector(-x, -y, -z);
    }
    CVector operator*(float s) const {
        return CVector(x * s, y * s, z * s);
    }
};

inline CVector operator/(const CVector &v, float s) {
    if (s != 0.0f) {
        float inv = 1.0f / s;
        return CVector(v.x * inv, v.y * inv, v.z * inv);
    }
    return v;
}

inline float Dot(const CVector &a, const CVector &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

extern float MagnitudeSquared(const CVector &v);
extern float Magnitude(const CVector &v);
extern float PointToSegmentDistSq(const CVector &p, const CVector &a, const CVector &b, float *outT);
extern CVector g_vDefaultNormal;

struct CQuadVerts {
    CVector m_verts[4];
    const CVector &GetVertex(int index) const;
};

struct CCollisionQuad {

    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual CVector GetCenter() const;

    uint8_t m_pad04[0x68];
    CQuadVerts m_quad;

    CVector m_normal;

    CVector sub_005e2f90(const CVector &point);
};

CVector CCollisionQuad::sub_005e2f90(const CVector &point) {
    const CQuadVerts &quad = m_quad;
    CVector edges[4];
    float edgeLenSq[4];
    CVector diff;
    float len;

    for (int i = 0; i < 4; ++i) {
        edges[i] = quad.GetVertex((i + 1) % 4) - quad.GetVertex(i);
        edgeLenSq[i] = MagnitudeSquared(edges[i]);
        if (edgeLenSq[i] < 1e-6f) {
            diff = point - GetCenter();
            len = Magnitude(diff);
            if (len < 0.001f) {
                return g_vDefaultNormal;
            }
            return diff / len;
        }
    }

    CVector result;
    diff = point - quad.GetVertex(0);
    float dot = Dot(diff, m_normal);
    if (dot >= 0.0f) {
        result = m_normal;
    } else {
        result = -m_normal;
    }

    float minDistSq = dot * dot;
    for (int i = 0; i < 4; ++i) {
        float segDistSq = PointToSegmentDistSq(point, quad.GetVertex(i), quad.GetVertex((i + 1) % 4), 0);
        if (segDistSq < minDistSq) {
            minDistSq = segDistSq;
            diff = point - quad.GetVertex(i);
            float proj = Dot(diff, edges[i]);
            result = diff - ((edges[i] * proj) / edgeLenSq[i]);
        }
        diff = point - quad.GetVertex(i);
        float vertDistSq = MagnitudeSquared(diff);
        if (vertDistSq < minDistSq) {
            minDistSq = vertDistSq;
            result = diff;
        }
    }

    len = Magnitude(result);
    if (len < 0.001f) {
        result = m_normal;
    } else {
        result = result / len;
    }
    return result;
}
