// Function: je_render_005a8880
// Address:  0x005a8880 (398 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:11:38.295Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a8880
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / Model Node Bounding Volume Computation (Aurora_Renderer_D3D9.cpp).
 * Role: CAuroraMeshNodeInstance::ComputeMeshBoundingSphere(Vector3* pCenter, float* pRadius) extends the base model node bounding sphere computation by merging the mesh node's local geometry bounding sphere into the accumulated output sphere.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CAuroraMeshNodeInstance*; offset +0x04 stores CAuroraMeshData* m_pNodeData.
 * - CAuroraMeshData: offset +0x00 stores m_nNodeFlags (byte bitfield checked against mask 0x21 for mesh node type); offset +0x60 stores float m_fBoundingRadius; offset +0x64 stores Vector3 m_vBoundingCenter (x, y, z floats).
 * - pCenter (Vector3*), pRadius (float*): in/out bounding sphere accumulator populated first by CAuroraModelNodeBase::ComputeBoundingSphere.
 * 
 * Algorithm & Side Effects:
 * 1. Calls the base class ComputeBoundingSphere(pCenter, pRadius) to gather child/inherited bounds.
 * 2. Casts m_pNodeData via the branchless node-flag test ((m_nNodeFlags & 0x21) == 0x21 ? pNode : NULL) and copies its m_fBoundingRadius and m_vBoundingCenter.
 * 3. Computes fMaxRadius, fMinRadius, and pMaxCenter by comparing fMeshRadius < *pRadius, then computes center-to-center distance fDist = Vector3_Length(vMeshCenter - *pCenter).
 * 4. Containment / coincident fast path: if (fDist + fMinRadius <= fMaxRadius || fDist == 0.0f), overwrites *pRadius = fMaxRadius and *pCenter = *pMaxCenter.
 * 5. General merge path: computes normalized endpoint parameters fMin = -(*pRadius)/fDist and fMax = fMeshRadius/fDist, midpoint fMid = (fMin + fMax + 1.0f) * 0.5f, new radius (fMax + 1.0f - fMid) * fDist, and interpolates *pCenter = (vMeshCenter - *pCenter) * fMid + *pCenter.
 * 
 * Edge Cases & Modding Notes:
 * - Assumes m_pNodeData passes the 0x21 mesh-node flag check (dereferences the cast pointer unconditionally).
 * - Modders editing mesh geometry extents or procedural meshes should keep CAuroraMeshData+0x60/+0x64 synchronized to prevent frustum culling artifacts.
 * - Codegen: keeping fMeshRadius < *pRadius keeps fMeshRadius live on x87 st(0) across all three comparisons, and computing fMin = -(*pRadius)/fDist preserves the (-1.0f / fDist) * (*pRadius) folding and x87 stack-resident fMid across the inline Vector3 arithmetic.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    Vector3 operator-(const Vector3& rhs) const {
        return Vector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    Vector3 operator+(const Vector3& rhs) const {
        return Vector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    Vector3 operator*(float s) const {
        return Vector3(x * s, y * s, z * s);
    }
};

extern "C" float __cdecl Vector3_Length(const Vector3& v);

struct CAuroraMeshData {
    unsigned char m_nNodeFlags;
    unsigned char m_pad01[0x5f];
    float m_fBoundingRadius;
    Vector3 m_vBoundingCenter;

    CAuroraMeshData* AsMeshNode() {
        return ((m_nNodeFlags & 0x21) == 0x21) ? this : 0;
    }
};

class CAuroraModelNodeBase {
public:
    void ComputeBoundingSphere(Vector3* pCenter, float* pRadius);
};

class CAuroraMeshNodeInstance : public CAuroraModelNodeBase {
public:
    unsigned char m_pad00[0x04];
    CAuroraMeshData* m_pNodeData;

    void ComputeMeshBoundingSphere(Vector3* pCenter, float* pRadius);
};

void CAuroraMeshNodeInstance::ComputeMeshBoundingSphere(Vector3* pCenter, float* pRadius) {
    CAuroraModelNodeBase::ComputeBoundingSphere(pCenter, pRadius);

    CAuroraMeshData* pMesh = m_pNodeData->AsMeshNode();
    float fMeshRadius = pMesh->m_fBoundingRadius;
    Vector3 vMeshCenter = pMesh->m_vBoundingCenter;

    float fMaxRadius = (fMeshRadius < *pRadius) ? *pRadius : fMeshRadius;
    float fMinRadius = (fMeshRadius < *pRadius) ? fMeshRadius : *pRadius;
    Vector3* pMaxCenter = (fMeshRadius < *pRadius) ? pCenter : &vMeshCenter;

    float fDist = Vector3_Length(vMeshCenter - *pCenter);

    if (fDist + fMinRadius <= fMaxRadius || fDist == 0.0f) {
        *pRadius = fMaxRadius;
        *pCenter = *pMaxCenter;
    } else {
        float fMin = -(*pRadius) / fDist;
        float fMax = fMeshRadius / fDist;
        float fMid = (fMin + fMax + 1.0f) * 0.5f;
        *pRadius = (fMax + 1.0f - fMid) * fDist;
        *pCenter = (vMeshCenter - *pCenter) * fMid + *pCenter;
    }
}
