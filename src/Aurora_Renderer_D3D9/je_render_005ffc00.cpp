// Function: je_render_005ffc00
// Address:  0x005ffc00 (1660 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:37:02.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ffc00
/*
 * Notes:
 * PartWeaponTrail::Animate(float fDeltaTime) (Aurora renderer / weapon trail particle system, VA 0x005ffc00, 1660 bytes). Calling convention: x86 __thiscall (this in ECX, float fDeltaTime at [esp+4], callee cleans 4 bytes via ret 0x4). Purpose: Advances active weapon-trail ribbon segments in a 25-entry ring buffer and appends a new pose when either trail anchor vertex moves beyond the displacement threshold. Struct layouts: PartWeaponTrail holds MdlNodeEmitter* m_pEmitterNode (+0x04), float m_fActiveWeight (+0x24), CAnimInstance* m_pAnim (+0x38), ring-buffer arrays float m_afSegmentAges[25] (+0x80), CVector m_avSegmentPos[25] (+0xe4), CQuaternion m_aqSegmentOrient[25] (+0x210), int16_t m_nHead (+0x3a0), m_nTail (+0x3a2), m_nCount (+0x3a4), CVector m_vLastPos (+0x3a8), and CQuaternion m_qLastOrient (+0x3b4). MdlNodeEmitter (+0x120) points to anchor vertices CVector m_pAnchorVerts[3], float m_fMaxLifetime (+0x138), and float m_fMinDeltaTime (+0x13c). CAnimInstance (+0x68) points to CAnimData with m_nNumFrames (+0x404), and stores m_nCurFrame (+0x210). Calls: virtual OnAnimUpdate (+0xe4) when animation has remaining frames, virtual GetWorldTransform (+0x0c) for current pose, and operator==(const CVector&, const CVector&) (je_render_005c2930). Edge cases & invariants: clamps fDeltaTime up to m_fMinDeltaTime; expires old tail segments exceeding m_fMaxLifetime while always keeping at least one segment when active; only samples/appends when m_fActiveWeight >= 0.5f and vCurPos != m_vLastPos, testing both anchor endpoints against 0.5 * |v2 - v0|^2 with wrap-around at 25. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen rationale: initializing qPrevOrient(1,0,0,0) and vPrevPos(0,0,0) before the if/else copy is dead-store eliminated with zero runtime instructions, yet creates MSVC 7.1's lazy field sub-symbols in exact (z,y,x) / (x,y,z) order so SymCmp emits identical x87 fld/fmul and rotPrev+vPrevPos fadd operand ordering.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}



    float LengthSq() const {
        return x * x + (y * y + z * z);
    }
};

int operator==(const CVector& a, const CVector& b);

static __forceinline CVector operator+(const CVector& a, const CVector& b) {
    CVector vRes;
    vRes.x = a.x + b.x;
    vRes.y = a.y + b.y;
    vRes.z = a.z + b.z;
    return vRes;
}

static __forceinline CVector operator-(const CVector& a, const CVector& b) {
    CVector vRes;
    vRes.x = a.x - b.x;
    vRes.y = a.y - b.y;
    vRes.z = a.z - b.z;
    return vRes;
}

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
    CQuaternion(float fw, float fx, float fy, float fz) { z = fz; y = fy; x = fx; w = fw; }
};

__forceinline CVector operator*(const CQuaternion& q, const CVector& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.x * q.y;
    float xz = q.x * q.z;
    float xw = q.x * q.w;
    float yz = q.y * q.z;
    float yw = q.y * q.w;
    float zw = q.z * q.w;

    return CVector(
        ((xy - zw) * v.y + (yw + xz) * v.z - (zz + yy) * v.x) * 2.0f + v.x,
        ((yz - xw) * v.z - (zz + xx) * v.y + (zw + xy) * v.x) * 2.0f + v.y,
        ((yz + xw) * v.y - (yy + xx) * v.z + (xz - yw) * v.x) * 2.0f + v.z
    );
}

struct CAnimData {
    int m_pad00[257];
    int m_nNumFrames; // +0x404
};

struct CAnimInstance {
    int m_pad00[26];
    CAnimData* m_pAnimData; // +0x68
    int m_pad6c[105];
    int m_nCurFrame; // +0x210
};

struct CEmitterNode {
    int m_pad00[72];
    CVector* m_pAnchorVerts; // +0x120
    int m_pad124[5];
    float m_fMaxLifetime;    // +0x138
    float m_fMinDeltaTime;   // +0x13c
};

class PartWeaponTrail {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0;
    virtual void GetWorldTransform(CVector* pPos, CQuaternion* pQuat) = 0; // +0x0c
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void OnAnimUpdate() = 0; // +0xe4

    CEmitterNode* m_pEmitterNode;    // +0x04
    int m_pad08[7];
    float m_fActiveWeight;           // +0x24
    int m_pad28[4];
    CAnimInstance* m_pAnim;          // +0x38
    int m_pad3c[17];
    float m_afSegmentAges[25];       // +0x80
    CVector m_avSegmentPos[25];      // +0xe4
    CQuaternion m_aqSegmentOrient[25]; // +0x210
    short m_nHead;                   // +0x3a0
    short m_nTail;                   // +0x3a2
    short m_nCount;                  // +0x3a4
    short m_pad3a6;
    CVector m_vLastPos;              // +0x3a8
    CQuaternion m_qLastOrient;       // +0x3b4

    void Animate(float fDeltaTime);
};

void PartWeaponTrail::Animate(float fDeltaTime) {
    CEmitterNode* pNode = m_pEmitterNode;
    if (m_pAnim && m_pAnim->m_pAnimData && m_pAnim->m_nCurFrame < m_pAnim->m_pAnimData->m_nNumFrames - 1) {
        OnAnimUpdate();
    }

    if (!(fDeltaTime > pNode->m_fMinDeltaTime)) {
        fDeltaTime = pNode->m_fMinDeltaTime;
    }

    short nIdx = m_nTail;
    short nExpired = 0;
    for (short i = 0; i < m_nCount; ++i) {
        m_afSegmentAges[nIdx] += fDeltaTime;
        if (m_afSegmentAges[nIdx] > pNode->m_fMaxLifetime && (m_nCount - nExpired) > 1) {
            ++nExpired;
            ++m_nTail;
            if (m_nTail == 25) {
                m_nTail = 0;
            }
        }
        ++nIdx;
        if (nIdx == 25) {
            nIdx = 0;
        }
    }
    m_nCount -= nExpired;

    if (m_fActiveWeight >= 0.5f) {
    CVector vCurPos(0.0f, 0.0f, 0.0f);
    CQuaternion qCurOrient(1.0f, 0.0f, 0.0f, 0.0f);
    GetWorldTransform(&vCurPos, &qCurOrient);

    if (!(vCurPos == m_vLastPos)) {
        CVector* pVerts = pNode->m_pAnchorVerts;
        float dx = pVerts[2].x - pVerts[0].x;
        float dy = pVerts[2].y - pVerts[0].y;
        float dz = pVerts[2].z - pVerts[0].z;
        float fLenSq = dz * dz + dy * dy + dx * dx;

        CQuaternion qPrevOrient(1.0f, 0.0f, 0.0f, 0.0f);
        CVector vPrevPos(0.0f, 0.0f, 0.0f);
        if (m_nCount > 0) {
            int nPrev = m_nHead - 1;
            if (nPrev < 0) {
                nPrev += 25;
            }
            qPrevOrient = m_aqSegmentOrient[nPrev];
            vPrevPos = m_avSegmentPos[nPrev];
        } else {
            qPrevOrient = m_qLastOrient;
            vPrevPos = m_vLastPos;
        }

        float fThreshold = fLenSq * 0.5f;

        for (short j = 0; j < 2; ++j) {
            CVector vPrevWorld = (qPrevOrient * pVerts[j]) + vPrevPos;
            CVector vCurWorld = (qCurOrient * pVerts[j]) + vCurPos;
            CVector vDiff = vCurWorld - vPrevWorld;
            if (vDiff.LengthSq() > fThreshold) {
                m_afSegmentAges[m_nHead] = 0.0f;
                m_avSegmentPos[m_nHead] = vCurPos;
                m_aqSegmentOrient[m_nHead] = qCurOrient;
                ++m_nHead;
                if (m_nHead >= 25) {
                    m_nHead = 0;
                }
                if (m_nCount != 25) {
                    ++m_nCount;
                } else {
                    ++m_nTail;
                    if (m_nTail == 25) {
                        m_nTail = 0;
                    }
                }
                break;
            }
        }

        m_vLastPos = vCurPos;
    }

    m_qLastOrient = qCurOrient;
    }
}
