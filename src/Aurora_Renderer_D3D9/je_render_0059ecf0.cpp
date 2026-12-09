// Function: je_render_0059ecf0
// Address:  0x0059ecf0 (1502 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:22:38.735Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ecf0
/*
 * Notes:
 * Subsystem & Role:
 * Renderer / Scene Graph Raycast (`CRenderObject::LineSegmentIntersect`, `je_render_0059ecf0`). Performs a world-space line segment intersection test against a renderable scene object's bounding sphere and mesh node hierarchy, transforming the ray into object-local space and transforming any resulting hit point and surface normal back into world space.
 * 
 * Parameters & Struct Offsets:
 * - `this` (`CRenderObject*`, `ebx`): `m_pData` (`+0x44`, `CSceneSubData*` whose flag byte at `+0x51` bit 0 marks hidden/non-pickable objects), `m_vPos` (`+0x78`, world position), `m_qOrientation` (`+0x84`, orientation quaternion `{w, x, y, z}`), `m_fAlpha` (`+0x13c`, opacity thresholded at `0.25f`), `m_fBoundsRadius` (`+0x1e8`), and `m_vBoundsCenter` (`+0x1ec`). Virtual `CheckFlag(int)` resides at vtable `+0x60`.
 * - `pNode` (`CMeshNode*`, `[esp+0x4c]`): root collision/render mesh node whose virtual `IntersectMesh(CVector, CVector, CVector*, CRaycastInfo*, float)` lives at vtable `+0x20`.
 * - `vStart`, `vEnd` (`CVector`, `[esp+0x50..0x64]`): world-space segment endpoints passed by value and overwritten in place with local-space endpoints.
 * - `pOutHitPos` (`CVector*`, `[esp+0x68]`): optional output pointer receiving the world-space hit point on intersection.
 * - `pInfo` (`CRaycastInfo*`, `ebp`, `[esp+0x6c]`): raycast query/result block (`m_vHitPos` at `+0x60`, `m_vHitNormal` at `+0x84`, `m_bCheckAlpha` at `+0xa2`, `m_bSkipFlag` at `+0xa3`). If NULL, defaults to `g_DefaultRaycastInfo` and calls `Reset(0, 0)`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `pInfo` to `&g_DefaultRaycastInfo` (`Reset(0, 0)`) when NULL.
 * 2. Early-outs returning NULL if `m_pData == NULL`, `m_pData` bit 0 at `+0x51` is set, `pInfo->m_bSkipFlag && CheckFlag(2)`, or `pInfo->m_bCheckAlpha && m_fAlpha <= 0.25f`.
 * 3. Transforms `vStart` and `vEnd` into object-local space by subtracting `m_vPos` and rotating by `QuaternionConjugate(&qInv, &m_qOrientation)`.
 * 4. Rejects non-intersecting rays early via `LineSegmentSphereIntersect(&vStart, &vEnd, &m_vBoundsCenter, m_fBoundsRadius)`.
 * 5. If `pNode != NULL` and `pNode->IntersectMesh(vStart, vEnd, &vEnd, pInfo, 1.0f)` returns non-zero, marks `bHit = 1`, rotates the local hit point back by `m_qOrientation`, adds `m_vPos` via `operator+(const CVector&, const CVector&)`, stores the world hit into `pInfo->m_vHitPos` and optionally `*pOutHitPos`, and rotates `pInfo->m_vHitNormal` into world space by `m_qOrientation`.
 * 6. Returns `bHit ? this : NULL` (branchless `neg/sbb/and`).
 * 
 * Compiler Codegen Details:
 * - All four quaternion-vector rotations inline with identity short-circuits (`q.w == 1.0f || q.w == -1.0f` lowered to direct `cmp DWORD PTR [reg], 0x3f800000` / `0xbf800000`).
 * - Returning a 1-byte `CFlagBit` from `CSceneSubData::GetHidden()` produces the exact `mov al, [eax+0x51]; and al, 1; mov BYTE PTR [esp+0x13], al; jne` sequence and the exact 56-byte (`0x38`) stack frame with `qInv` and return temporaries overlapping at `esp+0x38`.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

CVector operator+(const CVector& a, const CVector& b);

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;
};

CQuaternion* QuaternionConjugate(CQuaternion* pOut, const CQuaternion* pIn);
static __forceinline CVector SubVec(const CVector& a, const CVector& b) { return CVector(a.x - b.x, a.y - b.y, a.z - b.z); }

__forceinline CVector operator*(const CQuaternion& q, const CVector& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float xw = q.x * q.w;
    float yz = q.z * q.y;
    float yw = q.y * q.w;
    float zw = q.z * q.w;

    return CVector(
        ((xy - zw) * v.y - (zz + yy) * v.x + (yw + xz) * v.z) * 2.0f + v.x,
        ((zw + xy) * v.x - (zz + xx) * v.y + (yz - xw) * v.z) * 2.0f + v.y,
        ((xz - yw) * v.x - (yy + xx) * v.z + (yz + xw) * v.y) * 2.0f + v.z
    );
}


__forceinline CVector RotateNormal(const CQuaternion& q, const CVector& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float xw = q.x * q.w;
    float yz = q.z * q.y;
    float yw = q.y * q.w;
    float zw = q.z * q.w;

    return CVector(
        ((xy - zw) * v.y + (yw + xz) * v.z - (zz + yy) * v.x) * 2.0f + v.x,
        ((yz - xw) * v.z - (zz + xx) * v.y + (zw + xy) * v.x) * 2.0f + v.y,
        ((yz + xw) * v.y - (yy + xx) * v.z + (xz - yw) * v.x) * 2.0f + v.z
    );
}


__forceinline CVector RotateVec2(const CQuaternion& q, const CVector& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float xw = q.x * q.w;
    float yz = q.z * q.y;
    float yw = q.y * q.w;
    float zw = q.z * q.w;

    return CVector(
        ((xy - zw) * v.y - (zz + yy) * v.x + (yw + xz) * v.z) * 2.0f + v.x,
        ((zw + xy) * v.x - (zz + xx) * v.y + (yz - xw) * v.z) * 2.0f + v.y,
        ((xz - yw) * v.x - (yy + xx) * v.z + (yz + xw) * v.y) * 2.0f + v.z
    );
}

struct CRaycastInfo {
    int m_pad00[24];
    CVector m_vHitPos;        // +0x60
    int m_pad6c[6];
    CVector m_vHitNormal;     // +0x84
    int m_pad90[4];
    unsigned char m_padA0[2];
    unsigned char m_bCheckAlpha; // +0xa2
    unsigned char m_bSkipFlag;   // +0xa3

    void Reset(int a, int b);
};

extern CRaycastInfo g_DefaultRaycastInfo;

int LineSegmentSphereIntersect(const CVector* pStart, const CVector* pEnd, const CVector* pCenter, float fRadius);

struct CFlagBit {
    unsigned char val;
};
struct CSceneSubData {
    unsigned char m_pad00[0x51];
    unsigned char m_uFlags;
    CFlagBit GetHidden() const { CFlagBit f; f.val = m_uFlags & 1; return f; }
};

class CMeshNode {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual int IntersectMesh(CVector vStart, CVector vEnd, CVector* pOutHit, CRaycastInfo* pInfo, float fScale) = 0;
};

class CRenderObject {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual bool CheckFlag(int nFlag) = 0; // +0x60

    int m_pad04[16];
    CSceneSubData* m_pData;   // +0x44
    int m_pad48[12];
    CVector m_vPos;           // +0x78
    CQuaternion m_qOrientation; // +0x84
    int m_pad94[42];
    float m_fAlpha;           // +0x13c
    int m_pad140[42];
    float m_fBoundsRadius;    // +0x1e8
    CVector m_vBoundsCenter;  // +0x1ec

    CRenderObject* LineSegmentIntersect(CMeshNode* pNode, CVector vStart, CVector vEnd, CVector* pOutHitPos, CRaycastInfo* pInfo);
};

CRenderObject* CRenderObject::LineSegmentIntersect(CMeshNode* pNode, CVector vStart, CVector vEnd, CVector* pOutHitPos, CRaycastInfo* pInfo) {
    if (!pInfo) {
        pInfo = &g_DefaultRaycastInfo;
        pInfo->Reset(0, 0);
    }

    if (!m_pData) return 0;
    if (m_pData->GetHidden().val) {
        return 0;
    }

    if (pInfo->m_bSkipFlag && CheckFlag(2)) {
        return 0;
    }

    if (pInfo->m_bCheckAlpha && m_fAlpha <= 0.25f) {
        return 0;
    }

    int bHit = 0;
    {
        CVector vRel = vStart - m_vPos;
        CQuaternion qInv;
        vStart = (*QuaternionConjugate(&qInv, &m_qOrientation)) * vRel;
    }
    {
        CVector vRel = SubVec(vEnd, m_vPos);
        CQuaternion qInv;
        vEnd = RotateVec2(*QuaternionConjugate(&qInv, &m_qOrientation), vRel);
    }

    if (!LineSegmentSphereIntersect(&vStart, &vEnd, &m_vBoundsCenter, m_fBoundsRadius)) {
        return 0;
    }

    if (pNode) {
        if (pNode->IntersectMesh(vStart, vEnd, &vEnd, pInfo, 1.0f)) {
            bHit = 1;
            const CQuaternion& qRot = m_qOrientation;
            vEnd = m_vPos + (qRot * vEnd);
            pInfo->m_vHitPos = vEnd;
            pInfo->m_vHitNormal = RotateNormal(qRot, pInfo->m_vHitNormal);
            if (pOutHitPos) {
                *pOutHitPos = vEnd;
            }
        }
    }

    return bHit ? this : 0;
}
