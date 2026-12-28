// Function: je_render_0062c280
// Address:  0x0062c280 (2313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T18:49:40.609Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062c280
/*
 * Notes:
 * void __cdecl ComputeSkinMatrices(node): rebuilds the bone palette for a skinned mesh and passes it to the skinning routine. Three function-static growable arrays (quaternions, 3x3 matrices, positions; count reset per call, storage kept) hold the palette, so the function is not reentrant. It inverts the node's own position/orientation, walks m_pParent (+0x34) to the root accumulating the inverse transform, then collects each bone's transform relative to that. For each bone: position = rotate(boneQuat, bindPos[i]) + position; quat = quat * bindQuat[i]; matrix = quat.ToMatrix3x3(). Mesh offsets: bind quaternions +0x13c, bind positions +0x148; quaternions are stored w,x,y,z. Rotation is skipped when w is exactly 1 or -1. Compiler note: VC7.1 keeps source parentheses as ordering barriers in x87 sums, so grouping one row changes scheduling in earlier rows.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator-() const {
        return CVector3(-x, -y, -z);
    }

    CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

struct CMatrix3x3 {
    float m[9];
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
    CQuaternion(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}

    CMatrix3x3 ToMatrix3x3() const;

    __forceinline CQuaternion operator*(const CQuaternion& b) const {
        float xw = x * b.w;
        return CQuaternion(
            w * b.w - x * b.x - y * b.y - z * b.z,
            w * b.x + xw + y * b.z - z * b.y,
            w * b.y - x * b.z + y * b.w + z * b.x,
            w * b.z + x * b.y - y * b.x + z * b.w
        );
    }
};

static __forceinline CVector3 RotateVectorInit(const CQuaternion& q, const CVector3& v) {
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

    return CVector3(
        2.0f * ((xz + wy) * v.z - (yy + zz) * v.x + (xy - wz) * v.y) + v.x,
        2.0f * ((xy + wz) * v.x - (xx + zz) * v.y + (yz - wx) * v.z) + v.y,
        2.0f * ((xz - wy) * v.x - (xx + yy) * v.z + (yz + wx) * v.y) + v.z
    );
}

static __forceinline CVector3 RotateVectorA(const CQuaternion& q, const CVector3& v) {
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

    return CVector3(
        2.0f * ((xy - wz) * v.y - (yy + zz) * v.x + (xz + wy) * v.z) + v.x,
        2.0f * ((xy + wz) * v.x - (xx + zz) * v.y + (yz - wx) * v.z) + v.y,
        2.0f * ((xz - wy) * v.x - (xx + yy) * v.z + (yz + wx) * v.y) + v.z
    );
}

static __forceinline CVector3 RotateVector(const CQuaternion& q, const CVector3& v) {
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

    return CVector3(
        2.0f * ((xy - wz) * v.y + (wy + xz) * v.z - (zz + yy) * v.x) + v.x,
        2.0f * ((yz - wx) * v.z - (zz + xx) * v.y + (xy + wz) * v.x) + v.y,
        2.0f * ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) + v.z
    );
}

template <typename T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nAlloc;

    void Allocate(int nSize);

    CExoArrayList(int nInitial) : m_pElements(0), m_nCount(0), m_nAlloc(0) {
        Allocate(nInitial);
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Add(const T& elem) {
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pElements[m_nCount++] = elem;
    }
};

struct CAurSkinMesh {
    unsigned char m_pad00[0x13c];
    CQuaternion* m_pBindQuats;  // +0x13c
    unsigned char m_pad140[0x8];
    CVector3* m_pBindPositions; // +0x148
};

struct CAurSkinNode {
    unsigned char m_pad00[0x4];
    CAurSkinMesh* m_pMesh;      // +0x04
    CVector3 m_vPos;            // +0x08
    CQuaternion m_qOri;         // +0x14
    unsigned char m_pad24[0x10];
    CAurSkinNode* m_pParent;    // +0x34
};

extern "C" {
    CQuaternion __cdecl QuatConjugate(const CQuaternion& q);
    void __cdecl CollectBoneTransforms(
        CAurSkinNode* pRoot,
        CExoArrayList<CVector3>* pPositions,
        CExoArrayList<CQuaternion>* pQuats,
        CVector3* pInvPos,
        CQuaternion* pInvOri
    );
    void __cdecl ApplySkinning(
        CAurSkinMesh* pMesh,
        CExoArrayList<CVector3>* pPositions,
        CExoArrayList<CMatrix3x3>* pMatrices,
        CAurSkinNode* pNode
    );
}

void __cdecl ComputeSkinMatrices(CAurSkinNode* pNode) {
    CAurSkinMesh* pMesh = pNode->m_pMesh;

    static CExoArrayList<CQuaternion> s_aBoneQuats(0);
    static CExoArrayList<CMatrix3x3> s_aBoneMats(0);
    static CExoArrayList<CVector3> s_aBonePositions(0);

    s_aBoneQuats.m_nCount = 0;
    s_aBoneMats.m_nCount = 0;
    s_aBonePositions.m_nCount = 0;

    CAurSkinNode* pCur = pNode;
    CVector3 vInvPos = RotateVectorInit(QuatConjugate(pCur->m_qOri), -pCur->m_vPos);
    CQuaternion qInvOri = QuatConjugate(pCur->m_qOri);
    while (pCur->m_pParent) {
        pCur = pCur->m_pParent;
        CVector3 vParentInvPos = RotateVectorA(QuatConjugate(pCur->m_qOri), -pCur->m_vPos);
        vInvPos = RotateVector(qInvOri, vParentInvPos) + vInvPos;
        qInvOri = qInvOri * QuatConjugate(pCur->m_qOri);
    }

    CollectBoneTransforms(pCur, &s_aBonePositions, &s_aBoneQuats, &vInvPos, &qInvOri);

    for (int i = 0; i < s_aBonePositions.m_nCount; i++) {
        s_aBonePositions.m_pElements[i] = RotateVector(s_aBoneQuats.m_pElements[i], pMesh->m_pBindPositions[i]) + s_aBonePositions.m_pElements[i];
        s_aBoneQuats.m_pElements[i] = s_aBoneQuats.m_pElements[i] * pMesh->m_pBindQuats[i];
        s_aBoneMats.Add(s_aBoneQuats.m_pElements[i].ToMatrix3x3());
    }

    static CVector3 s_vZeroA(0.0f, 0.0f, 0.0f);
    static CVector3 s_vZeroB(0.0f, 0.0f, 0.0f);

    ApplySkinning(pMesh, &s_aBonePositions, &s_aBoneMats, pNode);
}
