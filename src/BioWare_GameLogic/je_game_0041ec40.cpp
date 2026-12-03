// Function: je_game_0041ec40
// Address:  0x0041ec40 (582 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:04:33.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041ec40
/*
 * Notes:
 * Purpose: Computes and enforces a distance constraint on a world-space position written to *outPos, typical of Jade Empire camera/orbit or follow-anchor clamping in BioWare_GameLogic.cpp. The method queries a source world position via virtual slot 43 (vtable offset 0xac) on m_pSource, subtracts the transform space origin m_pSpace->m_vOrigin (0x1b8), and projects both this->m_vAnchor (0x5c) and the relative source offset into local space via m_pSpace->TransformToLocal (je_render_00404ad0). It then computes the difference vector vecC = vecD - vecB, measures its Euclidean length via __cdecl je_render_005c09a0 into this->m_fDistance (0x6c), and normalizes vecC by dividing by this->m_fDistance via __thiscall je_render_005c0cc0. If m_fDistance differs from the desired distance m_pSpace->m_fDesiredDist (0x1b0), it repositions vecB along the unit direction at exact distance desiredDist (vecB = vecD - vecC * desiredDist), converts back through je_render_00404ad0 and je_render_00404b00 (with flag 0), and adds m_pSpace->m_vOrigin back into *outPos. Struct offsets: this+0x3c PositionSource* m_pSource (vtable+0xac returns Vec3 by value), this+0x5c Vec3 m_vAnchor, this+0x6c float m_fDistance, this+0x8c TransformSpace* m_pSpace; m_pSpace+0x1b0 float m_fDesiredDist, m_pSpace+0x1b8 Vec3 m_vOrigin. ABI/codegen notes: MSVC .NET 2003 /O2 allocates a 0x4c-byte frame holding desiredDist, four zero-initialized Vec3 locals, and two 12-byte return/expression temporaries (0x34..0x3f and 0x40..0x4b); dead stack slot for outPos is reused to spill st(0) before pushing m_fDistance to DivideBy, and float inequality emits fucompp/fnstsw/test ah,0x44/jnp. Edge cases: exact equality (m_fDistance == desiredDist) skips reconstruction and leaves *outPos as the queried source position; if vecC has zero length, DivideBy(0.0f) behavior depends on je_render_005c0cc0's zero-guard, and NaN distances pass the != check due to parity of ah & 0x44 == 0x44.
 */

#include "je_common.h"

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator+(const Vec3& rhs) const {
        return Vec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    Vec3 operator*(float s) const {
        return Vec3(x * s, y * s, z * s);
    }
    void DivideBy(float s);
};

extern "C" float __cdecl Vec3_Length(const Vec3* v);

struct PositionSource {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual Vec3 GetWorldPosition();
};

struct TransformSpace {
    uint8_t pad_00[0x1b0];
    float m_fDesiredDist;
    uint8_t pad_1b4[0x04];
    Vec3 m_vOrigin;

    void TransformToLocal(const Vec3* inVec, Vec3* outVec);
    void TransformToWorld(Vec3* outVec, const Vec3* inVec, int flag);
};

struct CameraConstraint {
    uint8_t pad_00[0x3c];
    PositionSource* m_pSource;
    uint8_t pad_40[0x1c];
    Vec3 m_vAnchor;
    uint8_t pad_68[0x04];
    float m_fDistance;
    uint8_t pad_70[0x1c];
    TransformSpace* m_pSpace;

    void sub_0041ec40(Vec3* outPos);
};

void CameraConstraint::sub_0041ec40(Vec3* outPos) {
    Vec3 vecA;
    Vec3 vecB;
    Vec3 vecC;
    Vec3 vecD;
    float desiredDist = m_pSpace->m_fDesiredDist;

    *outPos = m_pSource->GetWorldPosition();
    vecA = *outPos - m_pSpace->m_vOrigin;
    m_pSpace->TransformToLocal(&m_vAnchor, &vecD);
    m_pSpace->TransformToLocal(&vecA, &vecB);

    vecC = vecD - vecB;
    m_fDistance = Vec3_Length(&vecC);
    vecC.DivideBy(m_fDistance);

    if (m_fDistance != desiredDist) {
        vecB = vecD - vecC * desiredDist;
        m_pSpace->TransformToLocal(&vecB, &vecA);
        m_pSpace->TransformToWorld(&vecA, &vecB, 0);
        *outPos = vecA + m_pSpace->m_vOrigin;
    }
}
