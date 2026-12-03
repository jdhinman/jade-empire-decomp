// Function: je_render_005e1c70
// Address:  0x005e1c70 (546 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:07:03.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1c70
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall emitter/node world-position update method (VA 0x005E1C70, 546 bytes, 160 instructions, 0 stack args, plain ret). Purpose: computes the object current world-space anchor position by querying its own virtual GetWorldTransform (+0x0C vtable slot) for a base position and w-first unit quaternion orientation, rotating the emitter template local offset vector by that orientation, scaling the rotated offset, adding it to the base position, and recording both the frame displacement delta and the updated position. Struct offsets: on the receiver (this in ECX), +0x00 is the vtable pointer (slot +0x0C is GetWorldTransform(AuroraVec3*, AuroraQuat*)), +0x04 is EmitterData* (whose __thiscall helper at je_render_0059d070 returns an EmitterTemplate* containing the local offset Vector3 at +0x3C), +0x38 is an optional ModelOwner* whose float scale factor lives at +0x238 (defaulting to 1.0f when +0x38 is null), +0x44 is the cached world position Vector3 (m_vPos), and +0x50 is the per-update position delta Vector3 (m_vDelta = newPos - m_vPos). ABI and codegen rationale: uses a w-first Aurora quaternion layout (w, x, y, z) initialized as x = y = z = 0.0f; w = 1.0f, with an identity-rotation fast path when w == 1.0f || w == -1.0f (x87 fucompp + fnstsw ax + test ah, 0x44 + jnp) that skips the 9 quaternion-product terms and copies the offset vector directly. Declaring an uninitialized local AuroraVec3 newPos (empty default constructor) and assigning newPos = pos + orient.Rotate(offset) * scale prevents NRVO elimination of the copy while letting MSVC .NET 2003 coalesce newPos with the dead pos slot at [esp+0x2C..0x34] and pack the Rotate/add/sub temporaries at [esp+0x20..0x28], overlapping the multiply temporary with dead orient at [esp+0x38..0x44] and placing scale at [esp+0x0C] and the four x87 spill slots (yz, xw, xz, yw) at [esp+0x10..0x1C] for a 0x3C-byte frame. Edge cases: safely handles a null ModelOwner pointer (+0x38 == 0) by falling back to unit scale 1.0f, and handles both positive and negative identity quaternions (w == +1.0f and w == -1.0f) identically without floating-point drift; callers must ensure +0x04 and the template pointer returned by je_render_0059d070 are non-null.
 */

#include "je_common.h"

struct AuroraVec3 {
    float x, y, z;

    AuroraVec3() {}
    AuroraVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline AuroraVec3 operator*(float s) const {
        return AuroraVec3(x * s, y * s, z * s);
    }
    __forceinline AuroraVec3 operator+(const AuroraVec3 &o) const {
        return AuroraVec3(x + o.x, y + o.y, z + o.z);
    }
    __forceinline AuroraVec3 operator-(const AuroraVec3 &o) const {
        return AuroraVec3(x - o.x, y - o.y, z - o.z);
    }
};

struct AuroraQuat {
    float w, x, y, z;

    AuroraQuat() {
        x = y = z = 0.0f;
        w = 1.0f;
    }

    __forceinline AuroraVec3 Rotate(const AuroraVec3 &v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = x * y;
        float xz = x * z;
        float xw = x * w;
        float yz = y * z;
        float yw = y * w;
        float zw = z * w;
        return AuroraVec3(
            2.0f * (((xy - zw) * v.y + (yw + xz) * v.z) - (zz + yy) * v.x) + v.x,
            2.0f * (((yz - xw) * v.z - (zz + xx) * v.y) + (zw + xy) * v.x) + v.y,
            2.0f * (((yz + xw) * v.y - (yy + xx) * v.z) + (xz - yw) * v.x) + v.z
        );
    }
};

struct EmitterTemplate {
    uint8_t pad00[0x3c];
    AuroraVec3 m_vOffset;
};

struct EmitterData {
    EmitterTemplate *GetTemplate();
};

struct ModelOwner {
    uint8_t pad00[0x238];
    float m_fScale;
};

struct AuroraEmitter {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void GetWorldTransform(AuroraVec3 *pos, AuroraQuat *orient);

    EmitterData *m_pData;
    uint8_t pad08[0x30];
    ModelOwner *m_pModel;
    uint8_t pad3c[0x8];
    AuroraVec3 m_vPos;
    AuroraVec3 m_vDelta;

    void sub_005e1c70();
};

void AuroraEmitter::sub_005e1c70() {
    AuroraVec3 pos(0.0f, 0.0f, 0.0f);
    AuroraQuat orient;
    float scale;
    if (m_pModel != 0) {
        scale = m_pModel->m_fScale;
    } else {
        scale = 1.0f;
    }
    GetWorldTransform(&pos, &orient);
    AuroraVec3 newPos;
    newPos = pos + orient.Rotate(m_pData->GetTemplate()->m_vOffset) * scale;
    m_vDelta = newPos - m_vPos;
    m_vPos = newPos;
}
