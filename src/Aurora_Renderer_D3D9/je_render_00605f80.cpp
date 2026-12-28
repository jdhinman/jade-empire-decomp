// Function: je_render_00605f80
// Address:  0x00605f80 (3187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T21:55:05.687Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00605f80
/*
 * Notes:
 * Sets the animation state of a dangly (physics-driven) bone and, on request, of all its descendants. It rotates the bone's local offset by the parent rotation and adds the parent position to get the bone's world position. State 0 resets the bone: rest axis (1,0,0), current and previous world position set to the new position, blend time 0, saved rotation set to the parent rotation, stiffness 0.05. State 1 stores the bone direction rotated by the inverse of the parent rotation in the vector otherwise used for the world position, with stiffness 0 and blend time 0.3. Any other state returns at once without touching the bone or its children. The state is then stored. With the recurse flag set, the child position is the world position plus direction times bone length, the child rotation is parent rotation times local rotation, and the function calls itself for each child that converts to a dangly bone through virtual slot 0x78. The compiler expands the recursion two levels deep before making a real call. Earlier contributors identify this as PartDanglyBone::SetupAnimationState; class, field and method names here are inferred.
 */

#pragma inline_recursion(on)

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct Quaternion {
    float w, x, y, z;
    Quaternion() {}
    Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
};

__forceinline Quaternion operator*(const Quaternion& a, const Quaternion& b) {
    return Quaternion(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.y * b.z + a.x * b.w - a.z * b.y,
        a.w * b.y - a.x * b.z + a.z * b.x + a.y * b.w,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    );
}

__forceinline Vector3 RotateVector(const Quaternion& q, const Vector3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float wx = q.w * q.x;
    float yz = q.z * q.y;
    float wy = q.w * q.y;
    float wz = q.w * q.z;
    return Vector3(
        ((xy - wz) * v.y + (wy + xz) * v.z - (yy + zz) * v.x) * 2.0f + v.x,
        ((yz - wx) * v.z - (xx + zz) * v.y + (wz + xy) * v.x) * 2.0f + v.y,
        ((yz + wx) * v.y - (xx + yy) * v.z + (xz - wy) * v.x) * 2.0f + v.z
    );
}

inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector3 operator*(const Vector3& v, float s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

extern Quaternion InvertQuaternion(const Quaternion& q);

struct CBoneStaticData {
    unsigned char m_pad00[0x10];
    Vector3 m_vLocalOffset;
    unsigned char m_pad1c[0x20];
    float m_fLength;
    float GetLength() const { return m_fLength; }
};

class CAuroraDynamicBone;

class CSceneNode {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual CAuroraDynamicBone* AsDynamicBone();
};

class CAuroraDynamicBone {
public:
    unsigned char m_pad00[0x4];
    CBoneStaticData* m_pBoneData;
    unsigned char m_pad08[0xc];
    Quaternion m_qLocalRot;
    unsigned char m_pad24[0x8];
    CSceneNode** m_apChildren;
    int m_nNumChildren;
    unsigned char m_pad34[0x20];
    Vector3 m_vDir;
    Vector3 m_vRestAxis;
    float m_fBlendTime;
    Vector3 m_vWorldPos;
    Vector3 m_vPrevWorldPos;
    float m_fStiffness;
    Quaternion m_qSavedRot;
    int m_nMode;

    void InitTransform(int nMode, const Vector3& vParentPos, const Quaternion& qParentRot, bool bRecurse);
};

void CAuroraDynamicBone::InitTransform(int nMode, const Vector3& vParentPos, const Quaternion& qParentRot, bool bRecurse) {
    CBoneStaticData* pData = m_pBoneData;
    Vector3 vWorldPos = vParentPos + RotateVector(qParentRot, pData->m_vLocalOffset);
    switch (nMode) {
    case 0:
        m_vRestAxis = Vector3(1.0f, 0.0f, 0.0f);
        m_vWorldPos = vWorldPos;
        m_fBlendTime = 0.0f;
        m_vPrevWorldPos = vWorldPos;
        m_qSavedRot = qParentRot;
        m_fStiffness = 0.05f;
        break;
    case 1:
        m_vWorldPos = RotateVector(InvertQuaternion(qParentRot), m_vDir);
        m_fStiffness = 0.0f;
        m_fBlendTime = 0.3f;
        break;
    default:
        return;
    }
    m_nMode = nMode;
    if (bRecurse) {
        Vector3 vChildPos = vWorldPos + (m_vDir * pData->GetLength());
        Quaternion qChildRot = qParentRot * m_qLocalRot;
        for (int i = 0; i < m_nNumChildren; ++i) {
            CAuroraDynamicBone* pChild = m_apChildren[i]->AsDynamicBone();
            if (pChild != 0) {
                pChild->InitTransform(nMode, vChildPos, qChildRot, bRecurse);
            }
        }
    }
}
