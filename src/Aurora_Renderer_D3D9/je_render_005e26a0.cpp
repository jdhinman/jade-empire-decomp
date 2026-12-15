// Function: je_render_005e26a0
// Address:  0x005e26a0 (1123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:24:22.265Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e26a0
/*
 * Notes:
 * CAuroraTrailNode::UpdateTrailBounds (Aurora renderer trail/ribbon node subsystem) transforms a trail node's local start and end bound endpoints into world space and updates the node's midpoint velocity and cached previous endpoints.
 * 
 * Key struct layout & fields:
 * - CAuroraTrailNode: m_pNodeData (+0x04, handle whose GetData() returns CAuroraNodeData*), m_pModel (+0x38, optional CAuroraModel* providing m_fScale at +0x238), m_vPrevStart (+0x44, CVector), m_vVelocity (+0x50, CVector), m_vPrevEnd (+0x6C, CVector), and virtual GetWorldTransform(CVector*, CQuaternion*) at vtable +0x0C.
 * - CAuroraNodeData: m_vBoundsStart (+0x3C, CVector) and m_vBoundsEnd (+0x54, CVector).
 * 
 * Algorithm & edge cases:
 * 1. Initializes vPos = (0, 0, 0) and identity qOrient (z, y, x = 0; w = 1.0f), reads fScale = m_pModel ? m_pModel->m_fScale : 1.0f, and queries GetWorldTransform(&vPos, &qOrient).
 * 2. Rotates m_vBoundsStart and m_vBoundsEnd by qOrient (short-circuiting on identity w == +-1.0f via direct copy, otherwise expanding the standard 9-product quaternion-vector rotation formula), scales by fScale, and translates by vPos.
 * 3. Computes m_vVelocity = ((vStart + vEnd) / 2.0f) - ((m_vPrevStart + m_vPrevEnd) / 2.0f), then stores vStart and vEnd into m_vPrevStart and m_vPrevEnd for the next frame.
 * 
 * Compiler codegen note: Defining the out-of-line CVector operator/(const CVector&, float) body in the TU allows MSVC 7.1 interprocedural analysis to prove non-escaping pointer usage and exact scratch-register clobbers, enabling stack-slot reuse of the previous-midpoint sum temporary for the current-midpoint sret buffer (0x78-byte frame).
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    __forceinline CVector operator*(float s) const {
        return CVector(x * s, y * s, z * s);
    }
    __forceinline CVector operator+(const CVector& o) const {
        return CVector(x + o.x, y + o.y, z + o.z);
    }
    __forceinline CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }
};

__declspec(noinline) CVector operator/(const CVector& v, float s) {
    if (s == 0.0f) return v;
    float inv = 1.0f / s;
    return CVector(v.x * inv, v.y * inv, v.z * inv);
}
static __forceinline CVector operator*(float s, const CVector& v) { return CVector(v.x * s, v.y * s, v.z * s); }

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }

    __forceinline CVector RotateVector(const CVector& v) const {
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

        return CVector(
            (((xy - zw) * v.y + (yw + xz) * v.z - (zz + yy) * v.x) * 2.0f) + v.x,
            (((yz - xw) * v.z - (zz + xx) * v.y + (zw + xy) * v.x) * 2.0f) + v.y,
            (((yz + xw) * v.y - (yy + xx) * v.z + (xz - yw) * v.x) * 2.0f) + v.z
        );
    }
};

class CAuroraNodeData {
public:
    unsigned char m_pad00[0x3C];
    CVector m_vBoundsStart;
    unsigned char m_pad48[0x0C];
    CVector m_vBoundsEnd;
};

class CAuroraNodeDataHandle {
public:
    CAuroraNodeData* GetData();
};

class CAuroraModel {
public:
    unsigned char m_pad000[0x238];
    float m_fScale;
};

class CAuroraTrailNode {
public:
    CAuroraNodeDataHandle* m_pNodeData;
    unsigned char m_pad08[0x30];
    CAuroraModel* m_pModel;
    unsigned char m_pad3C[0x08];
    CVector m_vPrevStart;
    CVector m_vVelocity;
    unsigned char m_pad5C[0x10];
    CVector m_vPrevEnd;

    virtual void Vfn00();
    virtual void Vfn01();
    virtual void Vfn02();
    virtual void GetWorldTransform(CVector* pPos, CQuaternion* pOrient);

    void UpdateTrailBounds();
};

void CAuroraTrailNode::UpdateTrailBounds() {
    CVector vPos(0.0f, 0.0f, 0.0f);
    CQuaternion qOrient;
    float fScale = m_pModel ? m_pModel->m_fScale : 1.0f;

    GetWorldTransform(&vPos, &qOrient);

    CVector vStart;
    vStart = fScale * qOrient.RotateVector(m_pNodeData->GetData()->m_vBoundsStart) + vPos;
    CVector vEnd;
    vEnd = fScale * qOrient.RotateVector(m_pNodeData->GetData()->m_vBoundsEnd) + vPos;

    m_vVelocity = ((vStart + vEnd) / 2.0f) - ((m_vPrevStart + m_vPrevEnd) / 2.0f);
    m_vPrevStart = vStart;
    m_vPrevEnd = vEnd;
}
