// Function: je_render_00633840
// Address:  0x00633840 (615 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:56:11.238Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00633840
/*
 * Notes:
 * Purpose: AuroraEmitter::sub_00633840 (Aurora_Renderer_D3D9.cpp) computes and caches an emitter's conservative bounding sphere radius (m_fBoundingRadius at +0x124) for frustum culling and visibility tests. When the emitter has no active chunks (m_nChunkCount at +0x1c4 == 0), and either has zero birth rate (m_fBirthRate at +0xa4 == 0.0f) or update mode 1 (m_nUpdateMode at +0x134 == 1) without flag m_bField11C (+0x11c == 1), the radius is cleared to 0.0f and the function returns early. If m_fLifeExp (+0xc0) is negative (infinite-lifetime emitter), m_fBoundingRadius is set to 100.0f.
 * 
 * Struct Offsets & Calculation: Starting from max(m_fXSize * 0.5f, m_fYSize * 0.5f) (+0xe0, +0xe4), the function computes initial speed as m_fVelocity (+0xdc) + m_fRandVel (+0xd0), plus the world wind magnitude from g_pWorld->m_pWind (+0x444)->GetWind(m_vPosition at +0x184, 1.0f, 0) when g_pWorld is non-null. It adds ballistic travel distance (|m_fMass (+0xb8) * 9.8f| * lifeExp * 0.5f + speed) * lifeExp, and if m_pTarget (+0x22c) is set, adds twice the distance from m_vPosition to m_pTarget->GetPosition() (vtable +0xac). Finally, if m_pDesc (+0x4)->m_bUseChunk (+0xdc) is non-zero and m_nChunkCount != 0, it adds the first chunk mesh's bounding radius (m_ppChunks (+0x1c0)[0]->m_pMesh (+0x70)->m_fBoundingRadius (+0x1e8)); otherwise it adds the maximum particle half-size across m_fSize54 (+0x54) and half of +0x58..+0x68. The final radius is scaled by double 1.1 and clamped to a minimum of 100.0f (0x42c80000).
 * 
 * ABI & Codegen Rationale: Member __thiscall (this in ECX, 0 stack args, 0x20-byte frame). Using the ternary max macro (((a) > (b)) ? (a) : (b)) matches MSVC .NET 2003 x87 codegen: left-to-right evaluation of m_fXSize * 0.5f and m_fYSize * 0.5f with fstp/fcom [esp+0xc] and test ah, 0x41 / je, and identical stack-slot coalescing of the four size-comparison temporaries into [esp+0xc] rather than reusing lifeExp's [esp+0x8] slot. Edge cases: null g_pWorld skips wind lookup; null m_pTarget skips target distance; chunk mode with zero active chunks skips chunk mesh dereference.
 */

#include "je_common.h"
#include <math.h>

struct AurVector3 {
    float x;
    float y;
    float z;

    AurVector3() {}
    AurVector3(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
    AurVector3 operator-(const AurVector3 &rhs) const {
        return AurVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct WindField {
    AurVector3 GetWind(const AurVector3 &pos, float scale, int32_t flags);
};

struct WorldContext {
    uint8_t pad000[0x444];
    WindField *m_pWind;
};

extern WorldContext *g_pWorld;
float VectorLength(const AurVector3 &v);

struct TargetObject {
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
    virtual AurVector3 GetPosition();
};

struct EmitterDesc {
    uint8_t pad00[0xdc];
    uint8_t m_bUseChunk;
};

struct ChunkMesh {
    uint8_t pad000[0x1e8];
    float m_fBoundingRadius;
};

struct ChunkNode {
    uint8_t pad00[0x70];
    ChunkMesh *m_pMesh;
};

#define MaxFloat(a, b) (((a) > (b)) ? (a) : (b))

struct AuroraEmitter {
    uint32_t m_nField00;
    EmitterDesc *m_pDesc;
    uint8_t pad08[0x4c];
    float m_fSize54;
    float m_fSize58;
    float m_fSize5C;
    float m_fSize60;
    float m_fSize64;
    float m_fSize68;
    uint8_t pad6c[0x38];
    float m_fBirthRate;
    uint8_t pada8[0x10];
    float m_fMass;
    uint32_t m_nFieldBC;
    float m_fLifeExp;
    uint8_t padc4[0x0c];
    float m_fRandVel;
    uint8_t padd4[0x08];
    float m_fVelocity;
    float m_fXSize;
    float m_fYSize;
    uint8_t pade8[0x34];
    uint8_t m_bField11C;
    uint8_t pad11d[0x07];
    float m_fBoundingRadius;
    uint8_t pad128[0x0c];
    int32_t m_nUpdateMode;
    uint8_t pad138[0x4c];
    AurVector3 m_vPosition;
    uint8_t pad190[0x30];
    ChunkNode **m_ppChunks;
    int32_t m_nChunkCount;
    uint8_t pad1c8[0x64];
    TargetObject *m_pTarget;

    void sub_00633840();
};

void AuroraEmitter::sub_00633840() {
    if (m_nChunkCount == 0 && (m_fBirthRate == 0.0f || m_nUpdateMode == 1) && (m_nUpdateMode != 1 || m_bField11C != 1)) {
        m_fBoundingRadius = 0.0f;
        return;
    }
    float lifeExp = m_fLifeExp;
    EmitterDesc *pDesc = m_pDesc;
    if (lifeExp < 0.0f) {
        m_fBoundingRadius = 100.0f;
        return;
    }
    m_fBoundingRadius = MaxFloat(m_fXSize * 0.5f, m_fYSize * 0.5f);
    float speed = m_fVelocity + m_fRandVel;
    if (g_pWorld != 0) {
        speed += VectorLength(g_pWorld->m_pWind->GetWind(m_vPosition, 1.0f, 0));
    }
    m_fBoundingRadius += ((float)fabs(m_fMass * 9.8f) * lifeExp * 0.5f + speed) * lifeExp;
    if (m_pTarget != 0) {
        m_fBoundingRadius += VectorLength(m_pTarget->GetPosition() - m_vPosition) * 2.0f;
    }
    if (pDesc->m_bUseChunk != 0) {
        if (m_nChunkCount != 0) {
            m_fBoundingRadius += m_ppChunks[0]->m_pMesh->m_fBoundingRadius;
        }
    } else {
        float maxSize = MaxFloat(m_fSize54, m_fSize58 * 0.5f);
        maxSize = MaxFloat(maxSize, m_fSize5C * 0.5f);
        maxSize = MaxFloat(maxSize, m_fSize60 * 0.5f);
        maxSize = MaxFloat(maxSize, m_fSize64 * 0.5f);
        maxSize = MaxFloat(maxSize, m_fSize68 * 0.5f);
        m_fBoundingRadius += maxSize;
    }
    m_fBoundingRadius = (float)(m_fBoundingRadius * 1.1);
    if (m_fBoundingRadius < 100.0f) {
        m_fBoundingRadius = 100.0f;
    }
}
